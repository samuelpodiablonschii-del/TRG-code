package com.trg.remote;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.Service;
import android.content.Intent;
import android.content.pm.ServiceInfo;
import android.graphics.Bitmap;
import android.graphics.PixelFormat;
import android.hardware.display.DisplayManager;
import android.hardware.display.VirtualDisplay;
import android.media.Image;
import android.media.ImageReader;
import android.media.projection.MediaProjection;
import android.media.projection.MediaProjectionManager;
import android.os.Build;
import android.os.IBinder;
import android.os.SystemClock;
import android.os.Handler;
import android.os.HandlerThread;
import android.util.DisplayMetrics;
import android.view.WindowManager;

import java.io.ByteArrayOutputStream;
import java.net.ServerSocket;
import java.net.Socket;
import java.nio.ByteBuffer;
import java.util.concurrent.atomic.AtomicBoolean;

public final class RemoteHostService extends Service {
    private static final int PORT = 47821;
    private static final String CHANNEL = "trg_remote_host";
    private final AtomicBoolean running = new AtomicBoolean(false);
    private volatile RemoteLink link;
    private volatile ServerSocket server;
    private MediaProjection projection;
    private VirtualDisplay virtualDisplay;
    private ImageReader imageReader;
    private HandlerThread captureThread;
    private Handler captureHandler;
    private String password;
    private volatile long lastFrameMs;

    @Override public int onStartCommand(Intent intent, int flags, int startId) {
        if (intent == null || intent.getParcelableExtra("projectionData") == null) {
            stopSelf(); return START_NOT_STICKY;
        }
        password = intent.getStringExtra("password");
        createNotificationChannel();
        Notification notification = new Notification.Builder(this, CHANNEL)
            .setContentTitle("TRG Remote is sharing this device")
            .setContentText("Screen sharing is active. Open TRG Remote to stop it.")
            .setSmallIcon(android.R.drawable.ic_menu_view)
            .setOngoing(true).build();
        if (Build.VERSION.SDK_INT >= 29)
            startForeground(41, notification, ServiceInfo.FOREGROUND_SERVICE_TYPE_MEDIA_PROJECTION);
        else startForeground(41, notification);

        MediaProjectionManager manager = (MediaProjectionManager) getSystemService(MEDIA_PROJECTION_SERVICE);
        projection = manager.getMediaProjection(
            intent.getIntExtra("resultCode", -1), intent.getParcelableExtra("projectionData"));
        if (projection == null) { stopSelf(); return START_NOT_STICKY; }

        DisplayMetrics metrics = new DisplayMetrics();
        ((WindowManager)getSystemService(WINDOW_SERVICE)).getDefaultDisplay().getRealMetrics(metrics);
        int width = metrics.widthPixels, height = metrics.heightPixels;
        captureThread = new HandlerThread("trg-remote-capture");
        captureThread.start();
        captureHandler = new Handler(captureThread.getLooper());
        imageReader = ImageReader.newInstance(width, height, PixelFormat.RGBA_8888, 3);
        imageReader.setOnImageAvailableListener(this::sendLatestFrame, captureHandler);
        projection.registerCallback(new MediaProjection.Callback() {
            @Override public void onStop() { stopSelf(); }
        }, null);
        virtualDisplay = projection.createVirtualDisplay("TRG Remote", width, height,
            metrics.densityDpi, DisplayManager.VIRTUAL_DISPLAY_FLAG_AUTO_MIRROR,
            imageReader.getSurface(), null, null);

        running.set(true);
        new Thread(this::serverLoop, "trg-remote-listener").start();
        return START_NOT_STICKY;
    }

    private void serverLoop() {
        try (ServerSocket listener = new ServerSocket(PORT)) {
            server = listener;
            if (running.get()) {
                try (Socket client = listener.accept()) {
                    RemoteLink current = RemoteLink.accept(client, password);
                    link = current;
                    while (running.get()) {
                        byte[] packet = current.readPacket();
                        if (packet == null) break;
                        if ((packet.length == 5 || packet.length == 6) && packet[0] == 2) {
                            int x = ((packet[1] & 255) << 8) | (packet[2] & 255);
                            int y = ((packet[3] & 255) << 8) | (packet[4] & 255);
                            RemoteAccessService.tapNormalized(x, y);
                        }
                    }
                    link = null;
                    current.close();
                } catch (Exception ignored) { link = null; }
            }
            // A host start permits only one peer. Re-starting requires the owner to approve screen capture again.
            stopSelf();
        } catch (Exception ignored) { stopSelf(); }
    }

    private void sendLatestFrame(ImageReader reader) {
        Image image = null;
        try {
            image = reader.acquireLatestImage();
            RemoteLink current = link;
            if (image == null || current == null) return;
            long now = SystemClock.elapsedRealtime();
            if (now - lastFrameMs < 120) return;
            lastFrameMs = now;
            Image.Plane plane = image.getPlanes()[0];
            ByteBuffer buffer = plane.getBuffer();
            int pixelStride = plane.getPixelStride();
            int rowPadding = plane.getPlanes()[0].getRowStride() - pixelStride * image.getWidth();
            int width = image.getWidth(), height = image.getHeight();
            Bitmap padded = Bitmap.createBitmap(width + rowPadding / pixelStride, height, Bitmap.Config.ARGB_8888);
            padded.copyPixelsFromBuffer(buffer);
            Bitmap frame = Bitmap.createBitmap(padded, 0, 0, width, height);
            ByteArrayOutputStream bytes = new ByteArrayOutputStream();
            frame.compress(Bitmap.CompressFormat.JPEG, 48, bytes);
            current.sendFrame(bytes.toByteArray());
            frame.recycle(); padded.recycle();
        } catch (Exception ignored) {
        } finally {
            if (image != null) image.close();
        }
    }

    private void createNotificationChannel() {
        if (Build.VERSION.SDK_INT >= 26) {
            NotificationChannel channel = new NotificationChannel(CHANNEL, "TRG Remote sharing", NotificationManager.IMPORTANCE_LOW);
            ((NotificationManager)getSystemService(NOTIFICATION_SERVICE)).createNotificationChannel(channel);
        }
    }

    @Override public void onDestroy() {
        running.set(false);
        try { if (server != null) server.close(); } catch (Exception ignored) { }
        RemoteLink current = link;
        if (current != null) current.close();
        if (virtualDisplay != null) virtualDisplay.release();
        if (imageReader != null) imageReader.close();
        if (captureThread != null) captureThread.quitSafely();
        if (projection != null) projection.stop();
        stopForeground(true);
        super.onDestroy();
    }

    @Override public IBinder onBind(Intent intent) { return null; }
}
