package com.trg.remote;

import android.accessibilityservice.AccessibilityService;
import android.accessibilityservice.GestureDescription;
import android.graphics.Path;
import android.util.DisplayMetrics;
import android.view.WindowManager;

public final class RemoteAccessService extends AccessibilityService {
    private static volatile RemoteAccessService instance;

    @Override public void onServiceConnected() {
        super.onServiceConnected();
        instance = this;
    }

    @Override public void onDestroy() {
        if (instance == this) instance = null;
        super.onDestroy();
    }

    @Override public void onAccessibilityEvent(android.view.accessibility.AccessibilityEvent event) { }
    @Override public void onInterrupt() { }
    static boolean isEnabled() { return instance != null; }

    static boolean tapNormalized(int x, int y) {
        RemoteAccessService service = instance;
        if (service == null) return false;
        DisplayMetrics metrics = new DisplayMetrics();
        WindowManager manager = (WindowManager) service.getSystemService(WINDOW_SERVICE);
        if (manager == null) return false;
        manager.getDefaultDisplay().getRealMetrics(metrics);
        float px = Math.max(0, Math.min(1, x / 65535.0f)) * Math.max(1, metrics.widthPixels - 1);
        float py = Math.max(0, Math.min(1, y / 65535.0f)) * Math.max(1, metrics.heightPixels - 1);
        Path path = new Path();
        path.moveTo(px, py);
        GestureDescription.StrokeDescription stroke = new GestureDescription.StrokeDescription(path, 0, 80);
        GestureDescription gesture = new GestureDescription.Builder().addStroke(stroke).build();
        return service.dispatchGesture(gesture, null, null);
    }
}
