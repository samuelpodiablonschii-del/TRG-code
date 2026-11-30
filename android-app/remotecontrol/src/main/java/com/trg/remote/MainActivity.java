package com.trg.remote;

import android.app.Activity;
import android.content.Intent;
import android.media.projection.MediaProjectionManager;
import android.os.Build;
import android.os.Bundle;
import android.provider.Settings;
import android.view.Gravity;
import android.view.MotionEvent;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.graphics.BitmapFactory;

import java.net.Socket;
import java.net.InetSocketAddress;

public final class MainActivity extends Activity {
    private static final int REQUEST_CAPTURE = 410;
    private EditText address, password;
    private TextView status;
    private ImageView remoteImage;
    private volatile RemoteLink link;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        buildUi();
    }

    private void buildUi() {
        ScrollView scroll = new ScrollView(this);
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(24, 28, 24, 24);
        root.setBackgroundColor(0xff11131a);
        scroll.addView(root);

        TextView title = new TextView(this);
        title.setText("TRG REMOTE"); title.setTextSize(26); title.setTextColor(0xfff1f3f8);
        root.addView(title);

        TextView note = new TextView(this);
        note.setText("Share this phone, or connect to a computer on the same network.");
        note.setTextColor(0xffb5bdcc); note.setPadding(0, 8, 0, 18);
        root.addView(note);

        address = new EditText(this);
        address.setSingleLine(true); address.setHint("Computer IP address");
        address.setTextColor(0xfff1f3f8); address.setHintTextColor(0xff8892a6);
        root.addView(address);

        password = new EditText(this);
        password.setSingleLine(true); password.setInputType(129);
        password.setHint("Shared secret (16+ characters)");
        password.setTextColor(0xfff1f3f8); password.setHintTextColor(0xff8892a6);
        root.addView(password);

        Button connect = button("Connect to computer");
        root.addView(connect); connect.setOnClickListener(v -> connectToComputer());

        Button host = button("Share this phone");
        root.addView(host); host.setOnClickListener(v -> startScreenShare());

        Button accessibility = button("Enable remote touch permission");
        root.addView(accessibility);
        accessibility.setOnClickListener(v -> startActivity(new Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS)));

        Button stop = button("Disconnect / stop sharing");
        root.addView(stop); stop.setOnClickListener(v -> stopEverything());

        status = new TextView(this);
        status.setText("Not connected"); status.setTextColor(0xffaeb9ca);
        status.setPadding(0, 14, 0, 14); root.addView(status);

        remoteImage = new ImageView(this);
        remoteImage.setAdjustViewBounds(true);
        remoteImage.setScaleType(ImageView.ScaleType.FIT_CENTER);
        remoteImage.setBackgroundColor(0xff050608);
        root.addView(remoteImage, new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT, 620));
        remoteImage.setOnTouchListener((view, event) -> {
            if (event.getAction() == MotionEvent.ACTION_UP) {
                RemoteLink current = link;
                if (current != null) {
                    int x = (int)(Math.max(0, Math.min(1, event.getX() / Math.max(1, view.getWidth()))) * 65535);
                    int y = (int)(Math.max(0, Math.min(1, event.getY() / Math.max(1, view.getHeight()))) * 65535);
                    try { current.sendTap(x, y); } catch (Exception e) { showStatus("Touch send failed: " + e.getMessage()); }
                }
            }
            return true;
        });
        setContentView(scroll);
    }

    private Button button(String text) {
        Button b = new Button(this); b.setText(text); b.setAllCaps(false); return b;
    }

    private String readPassword() {
        String value = password.getText().toString();
        if (value.length() < 16) {
            showStatus("Use a unique secret with at least 16 characters.");
            return null;
        }
        return value;
    }

    private void startScreenShare() {
        if (readPassword() == null) return;
        MediaProjectionManager manager = (MediaProjectionManager)getSystemService(MEDIA_PROJECTION_SERVICE);
        showStatus("Approve Android's screen-sharing prompt for this session.");
        startActivityForResult(manager.createScreenCaptureIntent(), REQUEST_CAPTURE);
    }

    @Override protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != REQUEST_CAPTURE) return;
        if (resultCode != RESULT_OK || data == null) {
            showStatus("Screen sharing was not approved."); return;
        }
        String secret = readPassword();
        if (secret == null) return;
        Intent service = new Intent(this, RemoteHostService.class);
        service.putExtra("resultCode", resultCode);
        service.putExtra("projectionData", data);
        service.putExtra("password", secret);
        if (Build.VERSION.SDK_INT >= 26) startForegroundService(service); else startService(service);
        showStatus("Sharing on port 47821. Keep this app open; use Stop to end the session.");
    }

    private void connectToComputer() {
        String host = address.getText().toString().trim();
        String secret = readPassword();
        if (secret == null) return;
        if (host.isEmpty()) { showStatus("Enter the computer's private LAN IP address."); return; }
        showStatus("Connecting...");
        new Thread(() -> {
            try {
                Socket socket = new Socket();
                socket.connect(new InetSocketAddress(host, 47821), 5000);
                RemoteLink current = RemoteLink.connect(socket, secret);
                link = current;
                runOnUiThread(() -> showStatus("Connected. Tap the remote screen to control the computer."));
                while (true) {
                    byte[] packet = current.readPacket();
                    if (packet == null) break;
                    if (packet.length > 1 && packet[0] == 1) {
                        android.graphics.Bitmap bitmap = BitmapFactory.decodeByteArray(packet, 1, packet.length - 1);
                        if (bitmap != null) runOnUiThread(() -> remoteImage.setImageBitmap(bitmap));
                    }
                }
            } catch (Exception e) {
                runOnUiThread(() -> showStatus("Connection ended: " + e.getMessage()));
            } finally {
                RemoteLink current = link; link = null;
                if (current != null) current.close();
            }
        }, "trg-remote-client").start();
    }

    private void stopEverything() {
        RemoteLink current = link; link = null;
        if (current != null) current.close();
        stopService(new Intent(this, RemoteHostService.class));
        remoteImage.setImageDrawable(null);
        showStatus("Disconnected. Screen sharing stopped.");
    }

    private void showStatus(String text) { runOnUiThread(() -> status.setText(text)); }

    @Override protected void onDestroy() {
        stopEverything();
        super.onDestroy();
    }
}
