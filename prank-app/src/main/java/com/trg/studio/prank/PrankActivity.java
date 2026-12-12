package com.trg.studio.prank;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.Typeface;
import android.os.Bundle;
import android.os.Handler;
import android.os.SystemClock;
import android.view.Gravity;
import android.view.View;
import android.view.animation.Animation;
import android.view.animation.AnimationSet;
import android.view.animation.RotateAnimation;
import android.view.animation.TranslateAnimation;
import android.widget.Button;
import android.widget.HorizontalScrollView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

import java.util.Locale;
import java.util.Random;

public final class PrankActivity extends Activity {
    private static final int BG = Color.rgb(17, 18, 27);
    private static final int PANEL = Color.rgb(25, 27, 39);
    private static final int PURPLE = Color.rgb(143, 104, 255);
    private static final int TEXT = Color.rgb(235, 236, 245);
    private static final int MUTED = Color.rgb(130, 135, 157);

    private final Handler handler = new Handler();
    private final Random random = new Random();
    private final String[] originalLines = {
        "num score 42",
        "word title \"TRG Studio\"",
        "add (ui)",
        "block name \"panel\" x 10 y 20 w 80 h 30",
        "button label \"Run\" x 20 y 40",
        "text title \"Hello\" size 18",
        "background #5B34AA",
        "say \"Ready\""
    };

    private TextView editorText;
    private TextView lineNumbers;
    private TextView preview;
    private TextView fileTitle;
    private TextView status;
    private LinearLayout root;
    private long startedAt;
    private long lastSpawnSecond = -1;
    private boolean characterChanged;
    private boolean numbersChanged;
    private boolean lineAnimationPlayed;
    private boolean prankRevealed;
    private int spawnCount;
    private String currentTheme = "Violet";

    private final Runnable clock = new Runnable() {
        @Override public void run() {
            if (isFinishing()) return;
            long seconds = (SystemClock.elapsedRealtime() - startedAt) / 1000L;
            updatePrankTimeline(seconds);
            handler.postDelayed(this, 1000L);
        }
    };

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        startedAt = SystemClock.elapsedRealtime();
        buildScreen();
        renderEditor(0);
        handler.post(clock);
    }

    private int dp(float value) {
        return (int) (value * getResources().getDisplayMetrics().density + 0.5f);
    }

    private TextView label(String value, int size, int color) {
        TextView view = new TextView(this);
        view.setText(value);
        view.setTextSize(size);
        view.setTextColor(color);
        return view;
    }

    private void buildScreen() {
        root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(dp(14), dp(12), dp(14), dp(12));
        root.setBackgroundColor(BG);

        LinearLayout top = new LinearLayout(this);
        top.setGravity(Gravity.CENTER_VERTICAL);
        TextView logo = label("T", 27, Color.WHITE);
        logo.setTypeface(Typeface.DEFAULT_BOLD);
        logo.setGravity(Gravity.CENTER);
        logo.setBackgroundColor(PURPLE);
        top.addView(logo, new LinearLayout.LayoutParams(dp(42), dp(42)));
        TextView heading = label("  TRG Studio", 20, TEXT);
        heading.setTypeface(Typeface.DEFAULT_BOLD);
        top.addView(heading, new LinearLayout.LayoutParams(0, -2, 1));
        Button menu = button("Projects");
        menu.setOnClickListener(v -> showFakeProjectMenu());
        top.addView(menu);
        root.addView(top);

        fileTitle = label("  ▸  main.trg", 13, MUTED);
        fileTitle.setPadding(0, dp(18), 0, dp(10));
        root.addView(fileTitle);

        LinearLayout editorPanel = new LinearLayout(this);
        editorPanel.setOrientation(LinearLayout.HORIZONTAL);
        editorPanel.setPadding(dp(8), dp(10), dp(8), dp(10));
        editorPanel.setBackgroundColor(PANEL);

        lineNumbers = label("1\n2\n3\n4\n5\n6\n7\n8", 13, MUTED);
        lineNumbers.setTypeface(Typeface.MONOSPACE);
        lineNumbers.setGravity(Gravity.TOP | Gravity.RIGHT);
        editorPanel.addView(lineNumbers, new LinearLayout.LayoutParams(dp(27), -1));

        HorizontalScrollView horizontal = new HorizontalScrollView(this);
        horizontal.setFillViewport(false);
        editorText = label("", 13, TEXT);
        editorText.setTypeface(Typeface.MONOSPACE);
        editorText.setLineSpacing(dp(5), 1f);
        horizontal.addView(editorText);
        editorPanel.addView(horizontal, new LinearLayout.LayoutParams(0, -1, 1));
        ScrollView scroll = new ScrollView(this);
        scroll.addView(editorPanel);
        root.addView(scroll, new LinearLayout.LayoutParams(-1, 0, 1));

        LinearLayout actions = new LinearLayout(this);
        actions.setGravity(Gravity.CENTER_VERTICAL);
        actions.setPadding(0, dp(12), 0, dp(12));
        Button run = button("▶  Run");
        run.setOnClickListener(v -> runPreview());
        actions.addView(run, new LinearLayout.LayoutParams(0, dp(46), 1));
        Button build = button("Build");
        build.setOnClickListener(v -> {
            status.setText("Build finished successfully");
            Toast.makeText(this, "Build successful", Toast.LENGTH_SHORT).show();
        });
        LinearLayout.LayoutParams buildParams = new LinearLayout.LayoutParams(0, dp(46), 1);
        buildParams.leftMargin = dp(8);
        actions.addView(build, buildParams);
        root.addView(actions);

        TextView previewHeading = label("PREVIEW", 11, MUTED);
        root.addView(previewHeading);
        preview = label("Your app preview will appear here.", 14, TEXT);
        preview.setGravity(Gravity.CENTER);
        preview.setBackgroundColor(PANEL);
        root.addView(preview, new LinearLayout.LayoutParams(-1, dp(100)));

        status = label("Ready  •  TRG project", 11, MUTED);
        status.setPadding(0, dp(10), 0, 0);
        root.addView(status);
        setContentView(root);
    }

    private Button button(String text) {
        Button b = new Button(this);
        b.setText(text);
        b.setTextColor(Color.WHITE);
        b.setTextSize(12);
        b.setAllCaps(false);
        b.setBackgroundTintList(android.content.res.ColorStateList.valueOf(PURPLE));
        return b;
    }

    private void showFakeProjectMenu() {
        String[] options = {"Demo Project", "Open sample project", "About"};
        new android.app.AlertDialog.Builder(this)
            .setTitle("Projects")
            .setItems(options, (dialog, which) -> {
                if (which == 0 || which == 1) {
                    fileTitle.setText("  ▸  DemoProject / main.trg");
                    status.setText("Demo project opened (sample only)");
                    renderEditor((SystemClock.elapsedRealtime() - startedAt) / 1000L);
                } else {
                    new android.app.AlertDialog.Builder(this)
                        .setTitle("TRG Studio test build")
                        .setMessage("A self-contained visual prank demo. It contains only a built-in sample project and does not open, edit, or save your real projects.")
                        .setPositiveButton("OK", null).show();
                }
            }).show();
    }

    private void updatePrankTimeline(long seconds) {
        if (seconds >= 120 && !characterChanged) {
            characterChanged = true;
            status.setText("Notice: editor rendering refreshed");
            renderEditor(seconds);
        }
        if (seconds >= 180 && !numbersChanged) {
            numbersChanged = true;
            status.setText("Notice: layout values recalculated");
            renderEditor(seconds);
        }
        if (seconds >= 240 && !lineAnimationPlayed) {
            lineAnimationPlayed = true;
            animateLineNumbers();
        }
        if (seconds >= 360) {
            long interval = (seconds - 360) / 30;
            if (interval > lastSpawnSecond) {
                lastSpawnSecond = interval;
                spawnCount++;
                renderEditor(seconds);
                if (spawnCount % 2 == 0) status.setText("Background editor task completed");
            }
        }
        if (seconds >= 600 && !prankRevealed) {
            prankRevealed = true;
            status.setText("Prank demo: all editor glitches are visual only.");
            Toast.makeText(this, "Prank demo — no project files were changed.", Toast.LENGTH_LONG).show();
        }
    }

    private void renderEditor(long seconds) {
        StringBuilder code = new StringBuilder();
        for (int i = 0; i < originalLines.length; i++) {
            String line = originalLines[i];
            if (seconds >= 120 && characterChanged && i == 1) {
                line = line.replace("Studio", "Stud10");
            }
            if (seconds >= 180 && numbersChanged) {
                line = incrementNumbers(line);
            }
            code.append(line);
            if (seconds >= 360 && spawnCount > 0 && i == (spawnCount % originalLines.length)) {
                if (spawnCount % 2 == 0) code.append("  ").append(randomLetter());
                else code.append("\n").append("    ").append(randomCommand());
            }
            if (i < originalLines.length - 1) code.append('\n');
        }
        editorText.setText(code.toString());
        StringBuilder nums = new StringBuilder();
        for (int i = 1; i <= originalLines.length; i++) {
            if (i > 1) nums.append('\n');
            nums.append(i);
        }
        lineNumbers.setText(nums.toString());
        if (seconds >= 120 && seconds < 180) fileTitle.setText("  ▸  main.trg");
        if (seconds >= 300 && random.nextInt(8) == 0) {
            currentTheme = random.nextBoolean() ? "Violet" : "Midnight";
        }
    }

    private String incrementNumbers(String line) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < line.length();) {
            if (Character.isDigit(line.charAt(i))) {
                int j = i;
                while (j < line.length() && Character.isDigit(line.charAt(j))) j++;
                try { out.append(Integer.parseInt(line.substring(i, j)) + 1); }
                catch (NumberFormatException ex) { out.append(line, i, j); }
                i = j;
            } else {
                out.append(line.charAt(i++));
            }
        }
        return out.toString();
    }

    private String randomLetter() {
        return String.valueOf((char) ('a' + random.nextInt(26)));
    }

    private String randomCommand() {
        String[] commands = {"particle sparkle", "say \"huh?\"", "animate panel x +7 time 2s",
            "background #7A31EF", "word debug \"enabled\""};
        return commands[random.nextInt(commands.length)];
    }

    private void animateLineNumbers() {
        AnimationSet set = new AnimationSet(true);
        RotateAnimation spin = new RotateAnimation(-12f, 18f,
            Animation.RELATIVE_TO_SELF, 0.5f, Animation.RELATIVE_TO_SELF, 0.5f);
        spin.setRepeatCount(8);
        spin.setDuration(180);
        TranslateAnimation shake = new TranslateAnimation(-dp(10), dp(10), -dp(3), dp(3));
        shake.setRepeatMode(Animation.REVERSE);
        shake.setRepeatCount(8);
        shake.setDuration(180);
        set.addAnimation(spin);
        set.addAnimation(shake);
        set.setDuration(3000);
        set.setAnimationListener(new Animation.AnimationListener() {
            @Override public void onAnimationStart(Animation animation) {
                status.setText("Re-indexing line numbers…");
            }
            @Override public void onAnimationEnd(Animation animation) {
                lineNumbers.clearAnimation();
                lineNumbers.setRotation(0f);
                lineNumbers.setTranslationX(0f);
                lineNumbers.setTranslationY(0f);
                status.setText("Line index restored");
            }
            @Override public void onAnimationRepeat(Animation animation) { }
        });
        lineNumbers.startAnimation(set);
    }

    private void runPreview() {
        long seconds = (SystemClock.elapsedRealtime() - startedAt) / 1000L;
        if (seconds < 360 || prankRevealed) {
            preview.setBackgroundColor(PANEL);
            preview.setTextColor(TEXT);
            preview.setText("TRG preview\nHello from your sample app");
            return;
        }
        int defect = random.nextInt(3);
        if (defect == 0) {
            preview.setBackgroundColor(Color.rgb(65, 35, 115));
            preview.setTextColor(Color.WHITE);
            preview.setText("TRG preview\nHello from your sample app");
        } else if (defect == 1) {
            preview.setBackgroundColor(PANEL);
            preview.setTextColor(TEXT);
            preview.setTranslationX(dp(18));
            preview.setText("TRG preview\nHelo from your sample app");
        } else {
            preview.setBackgroundColor(PANEL);
            preview.setTextColor(TEXT);
            preview.setText("TRG previev\nHello from your sample app");
        }
        handler.postDelayed(() -> {
            preview.setTranslationX(0f);
            preview.setBackgroundColor(PANEL);
            preview.setTextColor(TEXT);
            preview.setText("TRG preview\nHello from your sample app");
        }, 1800L);
    }

    @Override protected void onDestroy() {
        handler.removeCallbacksAndMessages(null);
        super.onDestroy();
    }
}
