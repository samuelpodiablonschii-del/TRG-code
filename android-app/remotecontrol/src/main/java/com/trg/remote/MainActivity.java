package com.trg.remote;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.drawable.Drawable;
import android.media.projection.MediaProjectionManager;
import android.os.Build;
import android.os.Bundle;
import android.provider.Settings;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputMethodManager;
import android.content.Context;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.text.Editable;
import android.text.TextWatcher;
import android.graphics.Color;

import java.net.InetSocketAddress;
import java.net.Socket;

public final class MainActivity extends Activity {
    private static final int REQUEST_CAPTURE = 410;
    private static final int KEY_BACKSPACE = 1;
    private static final int KEY_ENTER = 2;

    private EditText address;
    private EditText password;
    private EditText keyboardInput;
    private TextView status;
    private ImageView remoteImage;
    private LinearLayout keyboardRow;
    private Button keyboardButton;
    private volatile RemoteLink link;
    private String previousKeyboardText = "";
    private boolean ignoreKeyboardChanges = false;
    private final float touchSlop = 18.0f;

    private int gestureFingerCount = 0;
    private long gestureStartTime = 0;
    private float gestureOriginX = 0;
    private float gestureOriginY = 0;
    private float previousTwoFingerY = 0;
    private float scrollRemainder = 0;
    private boolean gestureMoved = false;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        buildUi();
    }

    private int dp(float value) {
        return (int) (value * getResources().getDisplayMetrics().density + 0.5f);
    }

    private void buildUi() {
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(dp(10), dp(8), dp(10), dp(6));
        root.setBackgroundColor(0xff11131a);

        LinearLayout titleRow = new LinearLayout(this);
        titleRow.setGravity(Gravity.CENTER_VERTICAL);
        TextView title = new TextView(this);
        title.setText("TRG REMOTE");
        title.setTextSize(20);
        title.setTextColor(0xfff1f3f8);
        titleRow.addView(title, new LinearLayout.LayoutParams(0, dp(36), 1));

        keyboardButton = button("Keyboard");
        keyboardButton.setEnabled(false);
        titleRow.addView(keyboardButton);
        keyboardButton.setOnClickListener(v -> toggleKeyboard());
        root.addView(titleRow);

        LinearLayout connectionRow = new LinearLayout(this);
        address = new EditText(this);
        address.setSingleLine(true);
        address.setText("192.168.1.1");
        address.setHint("Desktop IP address");
        address.setTextSize(13);
        address.setTextColor(0xfff1f3f8);
        address.setHintTextColor(0xff8892a6);
        connectionRow.addView(address, new LinearLayout.LayoutParams(0, dp(48), 1));

        password = new EditText(this);
        password.setSingleLine(true);
        password.setInputType(129);
        password.setHint("Shared secret (16+ characters)");
        password.setTextSize(13);
        password.setTextColor(0xfff1f3f8);
        password.setHintTextColor(0xff8892a6);
        connectionRow.addView(password, new LinearLayout.LayoutParams(0, dp(48), 1));
        root.addView(connectionRow);

        LinearLayout actionRow = new LinearLayout(this);
        Button connect = button("Connect to PC");
        Button share = button("Share phone");
        Button accessibility = button("Touch permission");
        Button stop = button("Stop");
        actionRow.addView(connect, new LinearLayout.LayoutParams(0, dp(44), 1));
        actionRow.addView(share, new LinearLayout.LayoutParams(0, dp(44), 1));
        actionRow.addView(accessibility, new LinearLayout.LayoutParams(0, dp(44), 1));
        actionRow.addView(stop, new LinearLayout.LayoutParams(0, dp(44), 1));
        root.addView(actionRow);

        connect.setOnClickListener(v -> connectToComputer());
        share.setOnClickListener(v -> startScreenShare());
        accessibility.setOnClickListener(v -> startActivity(new Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS)));
        stop.setOnClickListener(v -> stopEverything());

        status = new TextView(this);
        status.setText("Not connected");
        status.setTextColor(0xffaeb9ca);
        status.setTextSize(12);
        status.setPadding(dp(4), dp(4), dp(4), dp(4));
        root.addView(status);

        remoteImage = new ImageView(this);
        remoteImage.setBackgroundColor(0xff050608);
        remoteImage.setScaleType(ImageView.ScaleType.FIT_CENTER);
        remoteImage.setAdjustViewBounds(false);
        root.addView(remoteImage, new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, 0, 1));

        keyboardRow = new LinearLayout(this);
        keyboardRow.setGravity(Gravity.CENTER_VERTICAL);
        keyboardRow.setVisibility(View.GONE);
        keyboardInput = new EditText(this);
        keyboardInput.setSingleLine(true);
        keyboardInput.setTextSize(14);
        keyboardInput.setTextColor(0xff10131a);
        keyboardInput.setHint("Type on the connected computer");
        keyboardInput.setInputType(android.text.InputType.TYPE_CLASS_TEXT
                | android.text.InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
        keyboardInput.setImeOptions(EditorInfo.IME_ACTION_SEND);
        keyboardRow.addView(keyboardInput, new LinearLayout.LayoutParams(0, dp(48), 1));

        Button enter = button("Enter");
        Button hide = button("Hide");
        keyboardRow.addView(enter, new LinearLayout.LayoutParams(dp(72), dp(44)));
        keyboardRow.addView(hide, new LinearLayout.LayoutParams(dp(72), dp(44)));
        root.addView(keyboardRow);

        enter.setOnClickListener(v -> sendKeyboardKey(KEY_ENTER));
        hide.setOnClickListener(v -> hideKeyboard());

        keyboardInput.addTextChangedListener(new TextWatcher() {
            @Override public void beforeTextChanged(CharSequence s, int start, int count, int after) { }
            @Override public void onTextChanged(CharSequence s, int start, int before, int count) { }
            @Override public void afterTextChanged(Editable editable) {
                String current = editable.toString();
                if (ignoreKeyboardChanges) {
                    previousKeyboardText = current;
                    return;
                }
                RemoteLink currentLink = link;
                if (currentLink == null) {
                    previousKeyboardText = current;
                    return;
                }
                try {
                    if (current.startsWith(previousKeyboardText)) {
                        sendKeyboardText(current.substring(previousKeyboardText.length()));
                    } else if (previousKeyboardText.startsWith(current)) {
                        int deleteCount = previousKeyboardText.length() - current.length();
                        for (int i = 0; i < deleteCount; i++) currentLink.sendKey(KEY_BACKSPACE);
                    } else {
                        showStatus("Remote typing supports appending and backspace at the end of the line.");
                    }
                } catch (Exception e) {
                    showStatus("Keyboard send failed: " + e.getMessage());
                }
                previousKeyboardText = current;
            }
        });

        keyboardInput.setOnEditorActionListener((view, actionId, event) -> {
            if (actionId == EditorInfo.IME_ACTION_SEND) {
                sendKeyboardKey(KEY_ENTER);
                return true;
            }
            return false;
        });

        remoteImage.setOnTouchListener(this::handleRemoteTouch);
        setContentView(root);
    }

    private Button button(String text) {
        Button b = new Button(this);
        b.setText(text);
        b.setTextSize(12);
        b.setAllCaps(false);
        return b;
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
        MediaProjectionManager manager =
                (MediaProjectionManager) getSystemService(MEDIA_PROJECTION_SERVICE);
        showStatus("Approve Android's screen-sharing prompt for this session.");
        startActivityForResult(manager.createScreenCaptureIntent(), REQUEST_CAPTURE);
    }

    @Override protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != REQUEST_CAPTURE) return;
        if (resultCode != RESULT_OK || data == null) {
            showStatus("Screen sharing was not approved.");
            return;
        }
        String secret = readPassword();
        if (secret == null) return;
        Intent service = new Intent(this, RemoteHostService.class);
        service.putExtra("resultCode", resultCode);
        service.putExtra("projectionData", data);
        service.putExtra("password", secret);
        if (Build.VERSION.SDK_INT >= 26) startForegroundService(service);
        else startService(service);
        showStatus("Sharing on port 47821. Keep the app open; use Stop to end the session.");
    }

    private void connectToComputer() {
        String host = address.getText().toString().trim();
        String secret = readPassword();
        if (secret == null) return;
        if (host.isEmpty()) {
            showStatus("Enter the computer's private LAN IP address.");
            return;
        }
        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE);
        keyboardButton.setEnabled(false);
        showStatus("Connecting...");
        new Thread(() -> {
            try {
                Socket socket = new Socket();
                socket.connect(new InetSocketAddress(host, 47821), 5000);
                RemoteLink current = RemoteLink.connect(socket, secret);
                link = current;
                runOnUiThread(() -> {
                    keyboardButton.setEnabled(true);
                    showStatus("Connected. One-finger tap = right click; two-finger tap = left click; three-finger tap = middle click; two-finger swipe = scroll.");
                });
                while (true) {
                    byte[] packet = current.readPacket();
                    if (packet == null) break;
                    if (packet.length > 1 && packet[0] == 1) {
                        Bitmap bitmap = BitmapFactory.decodeByteArray(packet, 1, packet.length - 1);
                        if (bitmap != null) runOnUiThread(() -> remoteImage.setImageBitmap(bitmap));
                    }
                }
            } catch (Exception e) {
                runOnUiThread(() -> {
                    showStatus("Connection ended: " + e.getMessage());
                    keyboardButton.setEnabled(false);
                    setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_UNSPECIFIED);
                });
            } finally {
                RemoteLink current = link;
                link = null;
                if (current != null) current.close();
                runOnUiThread(() -> {
                    hideKeyboard();
                    keyboardButton.setEnabled(false);
                    setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_UNSPECIFIED);
                    if (status != null && !status.getText().toString().startsWith("Connection ended:")) {
                        showStatus("Disconnected.");
                    }
                });
            }
        }, "trg-remote-client").start();
    }

    private boolean handleRemoteTouch(View view, MotionEvent event) {
        if (link == null) return false;
        switch (event.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
                gestureFingerCount = 1;
                gestureStartTime = System.currentTimeMillis();
                gestureOriginX = event.getX();
                gestureOriginY = event.getY();
                previousTwoFingerY = event.getY();
                scrollRemainder = 0;
                gestureMoved = false;
                return true;

            case MotionEvent.ACTION_POINTER_DOWN:
                gestureFingerCount = Math.max(gestureFingerCount, event.getPointerCount());
                if (gestureFingerCount == 2) {
                    previousTwoFingerY = centroidY(event);
                    gestureOriginX = centroidX(event);
                    gestureOriginY = centroidY(event);
                } else {
                    gestureOriginX = centroidX(event);
                    gestureOriginY = centroidY(event);
                }
                return true;

            case MotionEvent.ACTION_MOVE:
                if (gestureFingerCount == 2 && event.getPointerCount() >= 2) {
                    float cy = centroidY(event);
                    float delta = cy - previousTwoFingerY;
                    previousTwoFingerY = cy;
                    if (Math.abs(cy - gestureOriginY) > touchSlop) gestureMoved = true;
                    if (gestureMoved && Math.abs(delta) >= 1.5f) {
                        scrollRemainder += delta * 3.0f;
                        int wheel = (int) scrollRemainder;
                        if (wheel != 0) {
                            scrollRemainder -= wheel;
                            int[] point = normalizedPoint(centroidX(event), cy);
                            try { link.sendScroll(point[0], point[1], wheel); }
                            catch (Exception e) { showStatus("Scroll send failed: " + e.getMessage()); }
                        }
                    }
                } else if (event.getPointerCount() >= 1) {
                    float dx = centroidX(event) - gestureOriginX;
                    float dy = centroidY(event) - gestureOriginY;
                    if (Math.hypot(dx, dy) > touchSlop * 1.5f) gestureMoved = true;
                }
                return true;

            case MotionEvent.ACTION_POINTER_UP:
                gestureFingerCount = Math.max(gestureFingerCount, event.getPointerCount());
                return true;

            case MotionEvent.ACTION_UP:
                if (!gestureMoved && System.currentTimeMillis() - gestureStartTime < 650) {
                    int buttonCode;
                    if (gestureFingerCount <= 1) buttonCode = 2;      // right
                    else if (gestureFingerCount == 2) buttonCode = 1; // left
                    else buttonCode = 3;                              // middle
                    int[] point = normalizedPoint(event.getX(), event.getY());
                    try {
                        RemoteLink current = link;
                        if (current != null) current.sendPointer(point[0], point[1], buttonCode);
                    } catch (Exception e) {
                        showStatus("Click send failed: " + e.getMessage());
                    }
                }
                resetGesture();
                return true;

            case MotionEvent.ACTION_CANCEL:
                resetGesture();
                return true;
        }
        return true;
    }

    private float centroidX(MotionEvent event) {
        float total = 0;
        int count = Math.max(1, event.getPointerCount());
        for (int i = 0; i < count; i++) total += event.getX(i);
        return total / count;
    }

    private float centroidY(MotionEvent event) {
        float total = 0;
        int count = Math.max(1, event.getPointerCount());
        for (int i = 0; i < count; i++) total += event.getY(i);
        return total / count;
    }

    private int[] normalizedPoint(float x, float y) {
        float viewWidth = Math.max(1, remoteImage.getWidth());
        float viewHeight = Math.max(1, remoteImage.getHeight());
        Drawable drawable = remoteImage.getDrawable();
        float imageWidth = drawable == null ? viewWidth : Math.max(1, drawable.getIntrinsicWidth());
        float imageHeight = drawable == null ? viewHeight : Math.max(1, drawable.getIntrinsicHeight());
        float scale = Math.min(viewWidth / imageWidth, viewHeight / imageHeight);
        float drawnWidth = imageWidth * scale;
        float drawnHeight = imageHeight * scale;
        float left = (viewWidth - drawnWidth) / 2.0f;
        float top = (viewHeight - drawnHeight) / 2.0f;
        float nx = (x - left) / Math.max(1, drawnWidth);
        float ny = (y - top) / Math.max(1, drawnHeight);
        nx = Math.max(0, Math.min(1, nx));
        ny = Math.max(0, Math.min(1, ny));
        return new int[] { (int)(nx * 65535), (int)(ny * 65535) };
    }

    private void resetGesture() {
        gestureFingerCount = 0;
        gestureMoved = false;
        scrollRemainder = 0;
    }

    private void toggleKeyboard() {
        if (keyboardRow.getVisibility() == View.VISIBLE) {
            hideKeyboard();
            return;
        }
        keyboardRow.setVisibility(View.VISIBLE);
        keyboardInput.requestFocus();
        InputMethodManager manager = (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
        manager.showSoftInput(keyboardInput, InputMethodManager.SHOW_IMPLICIT);
    }

    private void hideKeyboard() {
        InputMethodManager manager = (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
        manager.hideSoftInputFromWindow(keyboardInput.getWindowToken(), 0);
        keyboardRow.setVisibility(View.GONE);
        remoteImage.requestFocus();
    }

    private void sendKeyboardText(String text) throws Exception {
        RemoteLink current = link;
        if (current == null || text.isEmpty()) return;
        int start = 0;
        for (int i = 0; i < text.length(); i++) {
            if (text.charAt(i) == '\n' || text.charAt(i) == '\r') {
                if (i > start) current.sendText(text.substring(start, i));
                current.sendKey(KEY_ENTER);
                start = i + 1;
            }
        }
        if (start < text.length()) current.sendText(text.substring(start));
    }

    private void sendKeyboardKey(int key) {
        RemoteLink current = link;
        if (current == null) {
            showStatus("Connect to the PC before using the keyboard.");
            return;
        }
        try { current.sendKey(key); }
        catch (Exception e) { showStatus("Keyboard send failed: " + e.getMessage()); }
    }

    private void stopEverything() {
        hideKeyboard();
        RemoteLink current = link;
        link = null;
        if (current != null) current.close();
        stopService(new Intent(this, RemoteHostService.class));
        remoteImage.setImageDrawable(null);
        keyboardButton.setEnabled(false);
        ignoreKeyboardChanges = true;
        keyboardInput.setText("");
        previousKeyboardText = "";
        ignoreKeyboardChanges = false;
        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_UNSPECIFIED);
        showStatus("Disconnected. Screen sharing stopped.");
    }

    private void showStatus(String text) {
        if (status == null) return;
        runOnUiThread(() -> status.setText(text));
    }

    @Override protected void onDestroy() {
        RemoteLink current = link;
        link = null;
        if (current != null) current.close();
        stopService(new Intent(this, RemoteHostService.class));
        super.onDestroy();
    }
}
