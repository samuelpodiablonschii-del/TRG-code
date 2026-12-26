package com.trg.studio;

import android.app.Activity;
import android.app.AlertDialog;
import android.app.Dialog;
import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.content.pm.ResolveInfo;
import android.provider.Settings;
import android.os.BatteryManager;
import android.os.Build;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.database.Cursor;
import android.graphics.Canvas;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Movie;
import android.graphics.Path;
import android.graphics.Shader;
import android.graphics.LinearGradient;
import android.graphics.RectF;
import android.media.MediaPlayer;
import android.media.AudioTrack;
import android.media.AudioFormat;
import android.media.AudioManager;
import android.net.Uri;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.text.InputType;
import android.text.Editable;
import android.text.InputFilter;
import android.text.Spannable;
import android.text.Spanned;
import android.text.TextWatcher;
import android.text.style.ForegroundColorSpan;
import android.text.style.UnderlineSpan;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.view.inputmethod.InputMethodManager;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.PopupMenu;
import android.widget.HorizontalScrollView;
import android.widget.SeekBar;
import android.widget.ScrollView;
import android.widget.Spinner;
import android.widget.ArrayAdapter;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.MediaController;
import android.widget.TextView;
import android.widget.Toast;
import android.widget.Switch;
import android.widget.VideoView;
import android.webkit.WebSettings;
import android.webkit.WebView;

import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

import java.io.BufferedReader;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.HashMap;
import android.util.Base64;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Locale;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;
import java.net.URL;
import java.net.URLConnection;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import java.util.zip.ZipOutputStream;

public final class MainActivity extends Activity {
    private static final int REQUEST_IMPORT = 1;
    private static final int REQUEST_EXPORT = 2;
    private static final int REQUEST_PACKAGE = 3;
    private static final int REQUEST_INSTALL_APK = 4;
    private static final int REQUEST_POST_NOTIFICATIONS = 5;
    private static final int REQUEST_BACKGROUND_IMAGE = 6;
    private static final int REQUEST_BACKGROUND_VIDEO = 7;
    private static final int MENU_RUN = 1;
    private static final int MENU_CODE = 2;
    private static final int MENU_EXAMPLE = 3;
    private static final int MENU_IMPORT = 4;
    private static final int MENU_EXPORT = 5;
    private static final int MENU_PACKAGE = 6;
    private static final int MENU_PREVIEW = 7;
    private static final int MENU_DICTIONARY = 8;
    private static final int MENU_SETTINGS = 9;
    private static final int MENU_DEBUG = 10;
    private static final HashSet<String> LIBRARY_COMPLETIONS = new HashSet<>();
    private static final HashSet<String> BASE_COMMANDS = new HashSet<>(Arrays.asList(
            "safety", "strict",
            "square", "cube", "factorial",
            "sqrt_number", "log2", "exp2", "average_of", "add_numbers", "subtract_numbers", "multiply_numbers", "divide_numbers", "larger_number", "smaller_number", "difference", "sum_to", "product_to", "percentage_change", "ratio", "fraction_to_percent", "percent_to_fraction", "is_between", "is_multiple", "is_divisible", "is_close", "is_integer", "is_not_zero", "is_nonnegative", "is_nonpositive", "is_power_of_two", "next_even", "next_odd", "previous_even", "previous_odd", "hypotenuse", "distance_2d", "circle_area", "circle_circumference", "sphere_volume", "rectangle_area", "rectangle_perimeter", "triangle_area", "fahrenheit_to_celsius", "celsius_to_fahrenheit", "km_to_miles", "miles_to_km", "hours_to_minutes", "minutes_to_seconds", "seconds_to_minutes", "lowercase", "uppercase", "swap_case", "count_letters", "count_digits", "count_spaces", "count_punctuation", "contains_text", "contains_word", "replace_all", "remove_first", "remove_last", "take_left", "take_right", "drop_left", "drop_right", "substring", "insert_text", "remove_at", "trim_start", "trim_end", "first_char", "last_char", "remove_first_char", "remove_last_char", "pad_center", "remove_newlines", "add_line_break", "remove_duplicate_spaces", "clean_text", "mask_text", "remove_vowels", "keep_vowels", "reverse_lines", "sort_words", "unique_words", "is_email", "is_url", "is_alpha", "is_digits", "is_alphanumeric", "count_sentences", "sentence_at", "remove_word", "replace_word", "is_even", "is_odd", "is_prime", "is_whole", "sign", "reciprocal", "radians", "degrees", "logarithm", "log10", "exponential", "sine", "cosine", "tangent", "asin", "acos", "atan", "sinh", "cosh", "tanh", "cube_root", "round_down", "round_up", "round_nearest", "absolute", "percentage", "percent_of", "power", "remainder", "midpoint", "distance_3d", "clamp_number", "round_to", "minimum", "maximum", "is_positive", "is_negative", "is_zero", "is_finite", "to_binary", "to_octal", "to_hex", "capitalize", "title_case", "reverse_text", "trim_text", "starts_with", "ends_with", "count_words", "count_lines", "first_word", "last_word", "remove_spaces", "count_chars", "is_empty", "is_number", "is_uppercase", "is_lowercase", "repeat_text", "pad_left", "pad_right", "char_at", "word_at", "find_text", "before_text", "after_text", "remove_text", "replace_first", "reverse_words", "normalize_spaces", "add_prefix", "add_suffix", "strip_quotes", "remove_digits", "remove_letters", "keep_digits", "keep_letters", "remove_punctuation", "slugify", "snake_case", "camel_case", "kebab_case", "initials", "count_vowels", "count_consonants", "is_palindrome", "duplicate_text", "say", "ask", "word", "var", "encrypt", "decrypt", "num", "toggle", "color", "code", "record", "if", "else", "loop", "while", "group",
            "try", "catch", "throw", "switch", "case", "default", "choose", "otherwise", "enum", "lambda", "and", "or", "not",
            "wait", "every", "random", "into", "collides", "touching", "watch_collision", "move_ui",
            "record", "class", "struct", "new", "alloc", "resize", "free", "pointer", "offset", "read", "write", "memory_size", "memory_address", "variant_write", "variant_read", "variant_type", "image", "sprite", "gif", "json", "create", "run", "pixel_buffer",
            "define", "stop", "exit", "break", "continue", "repeat", "add", "use", "global", "connect",
            "register_add", "row", "text", "button", "block", "background", "art", "joystick", "animate",
            "ui", "3d", "studio", "set_text", "set_color", "dupe", "center",
            "register", "registry", "move", "subtract", "multiply", "divide", "increase", "decrease",
            "z-index", "layer", "rotation", "line_width", "stroke-width", "visible", "noclip",
            "gradient", "gradient_angle", "shadow", "shadow_blur", "shadow_x", "shadow_y",
            "glow", "grid", "grid_color", "radius", "background-color", "text-color",
            "font-family", "font-size", "font-weight", "border-radius", "font-color", "text-align", "text-bold",
            "list", "push", "get", "remove", "pop", "insert", "take", "peek", "has", "into", "index_of", "split", "join", "trim", "substring",
            "upper", "lower", "length", "contains", "replace", "set", "style", "particle", "particles",
            "curve", "aim", "noclip", "input", "manual", "pixel", "pixel_buffer", "clear", "fill", "line", "circle",
            "rectangle", "rounded_rectangle", "while", "repeat", "for", "each", "return", "assert", "test",
            "map", "filter", "sort", "unique", "reverse", "count", "database", "table", "crypto", "open", "save", "load",
            "query", "where", "select", "update", "copy", "move_file", "file_size", "list_files", "mkdir",
            "rmdir", "is_directory", "exists", "format", "sqrt", "abs", "min", "max", "clamp", "distance",
            "sin", "cos", "tan", "floor", "ceil", "round", "random_int", "random_float",
            "read_file", "write_file", "append_file", "delete_file", "file_exists",
            "play_audio", "show_image", "play_video", "run_wasm", "web_page", "web_heading", "web_text",
            "audio", "sound", "bpm", "tempo", "wave", "volume", "tone", "note", "chord", "drum", "kick", "snare", "hat", "rest", "step", "render", "export", "play", "save", "list",
            "web_color", "web_button", "web_image", "web_show", "web_theme", "web_card", "web_badge", "video", "camera", "speech", "midi", "microphone", "bluetooth", "gps", "sensors", "maps", "pdf", "email", "websocket", "server", "image", "spreadsheet", "markdown", "fonts", "clipboard", "notifications", "archive", "datetime", "geometry", "color", "validation", "encoding", "hashing", "randomx", "collections", "vector3", "formatting", "datetime_is_leap_year", "datetime_days_in_month", "geometry_distance", "color_hex_valid", "color_hex_to_rgb", "validation_ipv4", "encoding_hex_encode", "hashing_fnv1a", "randomx_int", "collections_chunk_count", "vector3_dot", "formatting_bytes", "video_exists", "video_size", "camera_photo_exists", "camera_photo_size", "speech_word_count", "speech_character_count", "midi_note_number", "midi_note_name", "microphone_file_exists", "microphone_file_size", "bluetooth_address_valid", "bluetooth_name_valid", "gps_valid_coordinate", "gps_distance", "sensor_clamp", "sensor_in_range", "map_distance", "map_url", "pdf_exists", "pdf_size", "email_valid", "email_domain", "websocket_valid_url", "websocket_message_size", "server_safe_path", "server_join_path", "image_exists", "image_size", "spreadsheet_rows", "spreadsheet_columns", "markdown_heading", "markdown_escape", "font_exists", "font_size", "clipboard_copy", "clipboard_paste", "notification_show", "notification_show_title", "archive_exists", "archive_size", "web_link", "web_input", "web_divider", "web_spacer", "web_style", "web_grid", "web_grid_end", "page", "title", "heading", "text", "paragraph", "theme", "row", "columns", "endrow", "card", "badge", "link", "input", "button", "image", "divider", "spacer", "style", "background", "hero", "section", "footer", "note", "quote", "bullet", "progress", "description", "accent", "video", "navbar", "webview",
            "android_open", "android_apps", "android_installed", "android_notification", "android_popup",
            "android_text", "android_install", "android_uninstall", "android_settings", "android_monitor",
            "android_foreground", "android_events", "android_device", "android_battery", "android_manage", "android_close", "android_terminate",
            "ads", "purchase", "joystick", "controls", "squishy", "squish", "squish-speed",
            "squish-bounce", "physics", "ai", "tensor", "hbl", "llm", "neuro", "configure", "order", "temperature", "top_k", "predict", "generate", "tokenize", "vocab", "stats", "step", "propagate", "decay", "threshold", "bias", "stimulate", "activate", "state", "disconnect", "sleep", "evaluate", "clear", "teach", "train", "preset", "bind", "learning", "balanced", "focus", "calm", "alert"));
    static {
        String[] extensionLibraries = {"video", "camera", "speech", "midi", "microphone", "bluetooth", "gps", "sensors", "maps", "pdf", "email", "websocket", "server", "image", "spreadsheet", "markdown", "fonts", "clipboard", "notifications", "archive", "datetime", "geometry", "color", "uuid", "xml", "yaml", "checksum", "csv", "validation", "encoding", "hashing", "randomx", "collections", "vector3", "formatting", "matrix", "signal", "textsearch", "datecalc", "unitsx", "graph", "statisticsx", "sortx", "simulation", "algebra", "semver", "toml", "ini", "unicode", "permutation", "markup", "jsonschema", "protocol", "csvtools", "tree"};
        String[] extensionOperations = {
            "text_length","text_words","text_upper","text_lower","text_trim","text_reverse",
            "text_contains","text_starts_with","text_ends_with","text_replace","path_safe",
            "path_name","path_extension","text_empty","text_is_number","text_is_integer",
            "text_is_alpha","text_is_alphanumeric","text_is_digits","text_is_lowercase",
            "text_is_uppercase","text_has_whitespace","text_first","text_last","text_before",
            "text_after","text_slice","text_pad_left","text_pad_right","text_repeat","text_count",
            "text_remove","text_replace_first","text_trim_left","text_trim_right",
            "text_collapse_spaces","text_line_count","text_get_line","text_split_count",
            "text_first_word","text_last_word","text_remove_prefix","text_remove_suffix",
            "number_abs","number_round","number_floor","number_ceil","number_sqrt","number_log",
            "number_log10","number_sin","number_cos","number_tan","number_min","number_max",
            "number_clamp","number_lerp","number_map","number_percent","number_sign","number_even",
            "number_odd","number_is_finite","path_normalize","path_stem","path_parent",
            "path_is_absolute","path_is_file","path_is_directory","path_exists","path_size",
            "path_depth","path_with_extension","path_join","path_relative","path_extension_is",
            "path_filename_no_ext","path_is_within_project","list_count","list_first","list_last",
            "list_contains","list_index","list_item","list_reverse","list_sort","list_unique",
            "list_join","list_split","list_append","list_prepend","list_remove","list_sum",
            "hex_encode","hex_decode","url_encode","url_decode","html_escape","html_unescape",
            "json_escape","csv_escape","slugify","uri_valid","list_take","list_drop","list_slice",
            "list_insert","list_remove_at","list_count_unique","list_contains_all","list_intersection",
            "list_difference","list_sort_numeric","text_capitalize","text_title_case",
            "text_reverse_words","text_keep_digits","text_remove_digits","number_clamp01",
            "number_approach","number_distance","number_in_range","list_frequency","text_normalize",
            "text_initials","text_truncate","text_is_email","text_extract_numbers","number_smoothstep",
            "number_wrap","number_gcd","number_factorial","list_rotate"
        , "text_between", "text_mask", "text_word_at", "text_reverse_lines", "text_pad_center", "number_lcm", "number_round_to", "number_is_prime", "number_modulo", "number_power"};
        for (String library : extensionLibraries)
            for (String operation : extensionOperations)
                BASE_COMMANDS.add(library + "_" + operation);
    }
    private static final HashSet<String> CONTROL_IDENTIFIERS = new HashSet<>();
    private static final java.util.regex.Pattern NUMBER_PATTERN =
            java.util.regex.Pattern.compile("(?<![A-Za-z_])\\d+(?:\\.\\d+)?");
    private static final String[] MOBILE_SWIPES = {
            "mobile_swipe_left", "mobile_swipe_right", "mobile_swipe_up", "mobile_swipe_down"
    };
    static {
        BASE_COMMANDS.addAll(Arrays.asList(
            "video_text_length",
            "video_text_words",
            "video_text_upper",
            "video_text_lower",
            "video_text_trim",
            "video_text_reverse",
            "video_text_contains",
            "video_text_starts_with",
            "video_text_ends_with",
            "video_text_replace",
            "video_path_safe",
            "video_path_name",
            "video_path_extension",
            "camera_text_length",
            "camera_text_words",
            "camera_text_upper",
            "camera_text_lower",
            "camera_text_trim",
            "camera_text_reverse",
            "camera_text_contains",
            "camera_text_starts_with",
            "camera_text_ends_with",
            "camera_text_replace",
            "camera_path_safe",
            "camera_path_name",
            "camera_path_extension",
            "speech_text_length",
            "speech_text_words",
            "speech_text_upper",
            "speech_text_lower",
            "speech_text_trim",
            "speech_text_reverse",
            "speech_text_contains",
            "speech_text_starts_with",
            "speech_text_ends_with",
            "speech_text_replace",
            "speech_path_safe",
            "speech_path_name",
            "speech_path_extension",
            "midi_text_length",
            "midi_text_words",
            "midi_text_upper",
            "midi_text_lower",
            "midi_text_trim",
            "midi_text_reverse",
            "midi_text_contains",
            "midi_text_starts_with",
            "midi_text_ends_with",
            "midi_text_replace",
            "midi_path_safe",
            "midi_path_name",
            "midi_path_extension",
            "microphone_text_length",
            "microphone_text_words",
            "microphone_text_upper",
            "microphone_text_lower",
            "microphone_text_trim",
            "microphone_text_reverse",
            "microphone_text_contains",
            "microphone_text_starts_with",
            "microphone_text_ends_with",
            "microphone_text_replace",
            "microphone_path_safe",
            "microphone_path_name",
            "microphone_path_extension",
            "bluetooth_text_length",
            "bluetooth_text_words",
            "bluetooth_text_upper",
            "bluetooth_text_lower",
            "bluetooth_text_trim",
            "bluetooth_text_reverse",
            "bluetooth_text_contains",
            "bluetooth_text_starts_with",
            "bluetooth_text_ends_with",
            "bluetooth_text_replace",
            "bluetooth_path_safe",
            "bluetooth_path_name",
            "bluetooth_path_extension",
            "gps_text_length",
            "gps_text_words",
            "gps_text_upper",
            "gps_text_lower",
            "gps_text_trim",
            "gps_text_reverse",
            "gps_text_contains",
            "gps_text_starts_with",
            "gps_text_ends_with",
            "gps_text_replace",
            "gps_path_safe",
            "gps_path_name",
            "gps_path_extension",
            "sensors_text_length",
            "sensors_text_words",
            "sensors_text_upper",
            "sensors_text_lower",
            "sensors_text_trim",
            "sensors_text_reverse",
            "sensors_text_contains",
            "sensors_text_starts_with",
            "sensors_text_ends_with",
            "sensors_text_replace",
            "sensors_path_safe",
            "sensors_path_name",
            "sensors_path_extension",
            "maps_text_length",
            "maps_text_words",
            "maps_text_upper",
            "maps_text_lower",
            "maps_text_trim",
            "maps_text_reverse",
            "maps_text_contains",
            "maps_text_starts_with",
            "maps_text_ends_with",
            "maps_text_replace",
            "maps_path_safe",
            "maps_path_name",
            "maps_path_extension",
            "pdf_text_length",
            "pdf_text_words",
            "pdf_text_upper",
            "pdf_text_lower",
            "pdf_text_trim",
            "pdf_text_reverse",
            "pdf_text_contains",
            "pdf_text_starts_with",
            "pdf_text_ends_with",
            "pdf_text_replace",
            "pdf_path_safe",
            "pdf_path_name",
            "pdf_path_extension",
            "email_text_length",
            "email_text_words",
            "email_text_upper",
            "email_text_lower",
            "email_text_trim",
            "email_text_reverse",
            "email_text_contains",
            "email_text_starts_with",
            "email_text_ends_with",
            "email_text_replace",
            "email_path_safe",
            "email_path_name",
            "email_path_extension",
            "websocket_text_length",
            "websocket_text_words",
            "websocket_text_upper",
            "websocket_text_lower",
            "websocket_text_trim",
            "websocket_text_reverse",
            "websocket_text_contains",
            "websocket_text_starts_with",
            "websocket_text_ends_with",
            "websocket_text_replace",
            "websocket_path_safe",
            "websocket_path_name",
            "websocket_path_extension",
            "server_text_length",
            "server_text_words",
            "server_text_upper",
            "server_text_lower",
            "server_text_trim",
            "server_text_reverse",
            "server_text_contains",
            "server_text_starts_with",
            "server_text_ends_with",
            "server_text_replace",
            "server_path_safe",
            "server_path_name",
            "server_path_extension",
            "image_text_length",
            "image_text_words",
            "image_text_upper",
            "image_text_lower",
            "image_text_trim",
            "image_text_reverse",
            "image_text_contains",
            "image_text_starts_with",
            "image_text_ends_with",
            "image_text_replace",
            "image_path_safe",
            "image_path_name",
            "image_path_extension",
            "spreadsheet_text_length",
            "spreadsheet_text_words",
            "spreadsheet_text_upper",
            "spreadsheet_text_lower",
            "spreadsheet_text_trim",
            "spreadsheet_text_reverse",
            "spreadsheet_text_contains",
            "spreadsheet_text_starts_with",
            "spreadsheet_text_ends_with",
            "spreadsheet_text_replace",
            "spreadsheet_path_safe",
            "spreadsheet_path_name",
            "spreadsheet_path_extension",
            "markdown_text_length",
            "markdown_text_words",
            "markdown_text_upper",
            "markdown_text_lower",
            "markdown_text_trim",
            "markdown_text_reverse",
            "markdown_text_contains",
            "markdown_text_starts_with",
            "markdown_text_ends_with",
            "markdown_text_replace",
            "markdown_path_safe",
            "markdown_path_name",
            "markdown_path_extension",
            "fonts_text_length",
            "fonts_text_words",
            "fonts_text_upper",
            "fonts_text_lower",
            "fonts_text_trim",
            "fonts_text_reverse",
            "fonts_text_contains",
            "fonts_text_starts_with",
            "fonts_text_ends_with",
            "fonts_text_replace",
            "fonts_path_safe",
            "fonts_path_name",
            "fonts_path_extension",
            "clipboard_text_length",
            "clipboard_text_words",
            "clipboard_text_upper",
            "clipboard_text_lower",
            "clipboard_text_trim",
            "clipboard_text_reverse",
            "clipboard_text_contains",
            "clipboard_text_starts_with",
            "clipboard_text_ends_with",
            "clipboard_text_replace",
            "clipboard_path_safe",
            "clipboard_path_name",
            "clipboard_path_extension",
            "notifications_text_length",
            "notifications_text_words",
            "notifications_text_upper",
            "notifications_text_lower",
            "notifications_text_trim",
            "notifications_text_reverse",
            "notifications_text_contains",
            "notifications_text_starts_with",
            "notifications_text_ends_with",
            "notifications_text_replace",
            "notifications_path_safe",
            "notifications_path_name",
            "notifications_path_extension",
            "archive_text_length",
            "archive_text_words",
            "archive_text_upper",
            "archive_text_lower",
            "archive_text_trim",
            "archive_text_reverse",
            "archive_text_contains",
            "archive_text_starts_with",
            "archive_text_ends_with",
            "archive_text_replace",
            "archive_path_safe",
            "archive_path_name",
            "archive_path_extension"
        ));

        String[] extensionLibraries = {"video", "camera", "speech", "midi", "microphone", "bluetooth", "gps", "sensors", "maps", "pdf", "email", "websocket", "server", "image", "spreadsheet", "markdown", "fonts", "clipboard", "notifications", "archive"};
        String[] extensionOperations = {"text_empty", "text_is_number", "text_is_integer", "text_is_alpha", "text_is_alphanumeric", "text_is_digits", "text_is_lowercase", "text_is_uppercase", "text_has_whitespace", "text_first", "text_last", "text_before", "text_after", "text_slice", "text_pad_left", "text_pad_right", "text_repeat", "text_count", "text_remove", "text_replace_first", "text_trim_left", "text_trim_right", "text_collapse_spaces", "text_line_count", "text_get_line", "text_split_count", "text_first_word", "text_last_word", "text_remove_prefix", "text_remove_suffix", "number_abs", "number_round", "number_floor", "number_ceil", "number_sqrt", "number_log", "number_log10", "number_sin", "number_cos", "number_tan", "number_min", "number_max", "number_clamp", "number_lerp", "number_map", "number_percent", "number_sign", "number_even", "number_odd", "number_is_finite", "path_normalize", "path_stem", "path_parent", "path_is_absolute", "path_is_file", "path_is_directory", "path_exists", "path_size", "path_depth", "path_with_extension", "path_join", "path_relative", "path_extension_is", "path_filename_no_ext", "path_is_within_project", "list_count", "list_first", "list_last", "list_contains", "list_index", "list_item", "list_reverse", "list_sort", "list_unique", "list_join", "list_split", "list_append", "list_prepend", "list_remove", "list_sum", "hex_encode", "hex_decode", "url_encode", "url_decode", "html_escape", "html_unescape", "json_escape", "csv_escape", "slugify", "uri_valid"};
        for (String library : extensionLibraries) {
            for (String operation : extensionOperations) {
                BASE_COMMANDS.add(library + "_" + operation);
            }
        }

        for (char key = 'a'; key <= 'z'; key++) CONTROL_IDENTIFIERS.add("key_" + key);
        for (char key = '0'; key <= '9'; key++) CONTROL_IDENTIFIERS.add("key_" + key);
        for (int key = 1; key <= 24; key++) CONTROL_IDENTIFIERS.add("key_f" + key);
        for (int key = 0; key <= 9; key++) CONTROL_IDENTIFIERS.add("key_numpad" + key);
        CONTROL_IDENTIFIERS.addAll(Arrays.asList(
                "key_space", "key_enter", "key_escape", "key_tab", "key_shift", "key_control", "key_alt",
                "key_left", "key_right", "key_up", "key_down", "key_backspace", "key_delete",
                "key_insert", "key_home", "key_end", "key_page_up", "key_page_down", "key_caps_lock",
                "key_num_lock", "key_scroll_lock", "key_print_screen", "key_pause", "key_left_windows",
                "key_right_windows", "key_apps", "key_numpad_add", "key_numpad_subtract",
                "key_numpad_multiply", "key_numpad_divide", "key_numpad_decimal", "key_semicolon",
                "key_equals", "key_comma", "key_minus", "key_period", "key_slash", "key_backtick",
                "key_left_bracket", "key_backslash", "key_right_bracket", "key_apostrophe",
                "controller_connected", "controller_a", "controller_b", "controller_x", "controller_y",
                "controller_lb", "controller_rb", "controller_lt", "controller_rt",
                "controller_left_stick", "controller_right_stick", "controller_start", "controller_back",
                "controller_dpad_up", "controller_dpad_down", "controller_dpad_left", "controller_dpad_right",
                "controller_left_stick_x", "controller_left_stick_y", "controller_right_stick_x",
                "controller_right_stick_y", "controller_left_stick_magnitude", "controller_right_stick_magnitude",
                "controller_left_trigger", "controller_right_trigger",
                "mobile_touch_count", "mobile_tap", "mobile_hold", "mobile_swipe_left",
                "mobile_swipe_right", "mobile_swipe_up", "mobile_swipe_down",
                "mobile_button_1", "mobile_button_2", "mobile_button_3", "mobile_button_4",
                "mobile_button_5", "mobile_button_6", "mobile_button_7", "mobile_button_8",
                "pointer_x", "pointer_y", "pointer_down", "pointer_delta_x", "pointer_delta_y", "pointer_moved", "mouse_left", "mouse_right", "mouse_middle"));
        System.loadLibrary("trg");
    }

    private static native void nativeInitialize(MainActivity activity);
    private static native String nativeRun(String source);
    private static native void nativeDebugConfigure(String breakpoints);
    private static native boolean nativeDebugPaused();
    private static native int nativeDebugCurrentLine();
    private static native String nativeDebugSnapshot();
    private static native void nativeDebugResume(int mode);
    public static native String nativeCompileBytecode(String sourcePath, String bytecodePath);
    public static native String nativeRunBytecode(String bytecodePath);
    private static native String nativeRunEvery(int index);
    private static native String nativeClickButton(int index);
    private static native String nativeSetInputValue(String name, String value);
    private static native String nativeSetFocusedWidget(String name);
    private static native void nativeSetMobileInput(String name, String state);
    private static native void nativeSetMobileAxis(String name, float value);
    private static native void nativeResetMobileControls();
    private static native void nativeSetPointer(int pointerId, float x, float y, boolean down);
    private static native void nativeSetScreenSize(int width, int height);
    private static native void nativeStop();
    private static native String nativeSetEditorSelection(String name);
    private static native String nativeTransformEditorObject(String kind, String name, float dx, float dy, float dz);
    private static native String nativeScaleEditorObject(String kind, String name, float factor);

    private android.hardware.input.InputManager trgInputManager;
    private final android.hardware.input.InputManager.InputDeviceListener trgInputDeviceListener =
            new android.hardware.input.InputManager.InputDeviceListener() {
        @Override public void onInputDeviceAdded(int deviceId) { refreshTrgControllerPresence(); }
        @Override public void onInputDeviceRemoved(int deviceId) { refreshTrgControllerPresence(); }
        @Override public void onInputDeviceChanged(int deviceId) { refreshTrgControllerPresence(); }
    };

    private void refreshTrgControllerPresence() {
        boolean connected = false;
        for (int id : android.view.InputDevice.getDeviceIds()) {
            android.view.InputDevice device = android.view.InputDevice.getDevice(id);
            if (device == null) continue;
            int sources = device.getSources();
            if ((sources & android.view.InputDevice.SOURCE_GAMEPAD) == android.view.InputDevice.SOURCE_GAMEPAD ||
                    (sources & android.view.InputDevice.SOURCE_JOYSTICK) == android.view.InputDevice.SOURCE_JOYSTICK) {
                connected = true;
                break;
            }
        }
        nativeSetMobileInput("controller_connected", connected ? "press" : "released");
    }

    private final ExecutorService executor = Executors.newSingleThreadExecutor();
    private interface GitTask { String run() throws Exception; }
    private final ExecutorService gifExecutor = Executors.newSingleThreadExecutor();
    private EditText editor;
    private android.widget.PopupWindow completionPopup;
    private boolean autocompleteLayoutWatcherInstalled;
    private int editorThemeIndex = 0;
    private final HashSet<Integer> editorBreakpoints = new HashSet<>();
    private boolean debugDialogShown = false;
    private final Handler debuggerUiHandler = new Handler(Looper.getMainLooper());
    private final Runnable debuggerPoll = new Runnable() {
        @Override public void run() {
            if (showingOutput && nativeDebugPaused() && !debugDialogShown && !isFinishing()) {
                debugDialogShown = true;
                int line = nativeDebugCurrentLine();
                AlertDialog dialog = new AlertDialog.Builder(MainActivity.this)
                        .setTitle("Debugger paused — line " + line)
                        .setMessage(nativeDebugSnapshot())
                        .setItems(new String[]{"Continue", "Step over", "Step into", "Step out"},
                                (popup, which) -> nativeDebugResume(which == 0 ? 0 : which == 1 ? 1 : which == 2 ? 2 : 3))
                        .create();
                dialog.setCancelable(true);
                dialog.setOnCancelListener(popup -> {
                    if (nativeDebugPaused()) nativeDebugResume(0);
                });
                dialog.setOnDismissListener(popup -> {
                    debugDialogShown = false;
                    // Dismissing with Back/outside tap must never leave the
                    // interpreter blocked on its debugger condition variable.
                    if (nativeDebugPaused()) nativeDebugResume(0);
                });
                dialog.show();
            }
            if (showingOutput) debuggerUiHandler.postDelayed(this, 120);
        }
    };
    private TextView lineNumbers;
    private TextView output;
    private TextView status;
    private PreviewView preview;
    private final android.graphics.Typeface fixedUiFont = android.graphics.Typeface.create("monospace", android.graphics.Typeface.NORMAL);
    private final android.graphics.Typeface fixedUiFontBold = android.graphics.Typeface.create("monospace", android.graphics.Typeface.BOLD);
    private LinearLayout editorScreen;
    private LinearLayout settingsScreen;
    private HorizontalScrollView studioChromeTopScroller;
    private HorizontalScrollView studioChromeBottomScroller;
    private LinearLayout studioChromeTopView;
    private LinearLayout studioChromeRows;
    private HorizontalScrollView studioChromeActionScroller;
    private LinearLayout studioChromeActionView;
    private PreviewView studioChromeBottomView;
    private String studioChromeSource;
    private LinearLayout outputScreen;
    private String sourceText = "";
    private Uri externalDocumentUri = null;
    private String exampleSource;
    private String studioSource;
    private String studioMenuSource;
    private JSONObject lastRunState = new JSONObject();
    private boolean toolbarInitialized;
    private boolean studioChromeLoaded;
    private boolean studioChromeLoadPending;
    private int studioChromeLoadAttempts;
    private boolean showingOutput;
    private View editorRoot;
    private FrameLayout editorSurface;
    private ImageView editorBackgroundImage;
    private VideoView editorBackgroundVideo;
    private View editorBackgroundShade;
    private int editorBackgroundColor = Color.rgb(16, 12, 27);
    private float editorBackgroundBlur = 0f, editorBackgroundDarkness = 35f, editorBackgroundOpacity = 100f;
    private String editorBackgroundUri = "", editorBackgroundType = "color";
    private ScrollView editorScrollView;
    private String lastRunError = "";
    private float editorFontSize = 14;
    private boolean formattingEditor;
    private final LinkedHashMap<String, String> openDocuments = new LinkedHashMap<>();
    private String currentDocumentName = "src/program.trg";
    private PreviewView studioTabsView;
    private HorizontalScrollView studioTabsScroller;
    private int studioTabsRevision;
    private MediaPlayer activeAudio;
    private AudioTrack trgSynthAudioTrack;
    private long trgSynthFramesWritten;
    private MediaPlayer demoAudioPlayer;
    private Dialog programPreviewDialog;
    private PreviewView activeProgramPreview;
    private String activePreviewSource = "";
    private Dialog studioMenuDialog;
    private PreviewView studioMenuPreview;
    private boolean studioMenuOpening;
    private String pendingAndroidNotificationTitle = "";
    private String pendingAndroidNotificationMessage = "";
    private TrgMonetization trgMonetization;
    private PreviewView runtimeOutputPreview;
    private ScrollView runtimeOutputScroll;
    private LinearLayout trgInputRow;
    private EditText trgInputField;
    private TextView trgInputPrompt;
    private TextView trgInputSubmit;
    private boolean menuReturnShowingOutput;
    private final Handler everyHandler = new Handler(Looper.getMainLooper());
    private final Handler workspaceSaveHandler = new Handler(Looper.getMainLooper());
    private final Handler demoHandler = new Handler(Looper.getMainLooper());
    private String demoOriginalSource = "";
    private long demoStartedAt;
    private boolean demoTypoApplied, demoNumbersApplied, demoShakeApplied, demoThemeApplied, demoRevealShown;
    private int demoGlitchCount;
    private final Runnable workspaceSaveRunnable = this::saveWorkspace;
    private final HashMap<Integer, Runnable> scheduledEveryTasks = new HashMap<>();
    private String everyScheduleSignature = "";

    private final ArrayList<EditorHistoryEntry> undoHistory = new ArrayList<>();
    private final ArrayList<EditorHistoryEntry> redoHistory = new ArrayList<>();
    private final Handler historyHandler = new Handler(Looper.getMainLooper());
    private String pendingUndoText = null;
    private String pendingUndoDocument = "";
    private Runnable pendingUndoCommit;
    private String textBeforeChange = "";
    private boolean applyingHistory;
    private static final int MAX_HISTORY_ENTRIES = 300;

    private interface EditorHistoryEntry { void undo(); void redo(); }

    private final class TextHistoryEntry implements EditorHistoryEntry {
        final String document, before, after;
        TextHistoryEntry(String document, String before, String after) {
            this.document = document; this.before = before; this.after = after;
        }
        private void apply(String value) {
            applyingHistory = true;
            currentDocumentName = document;
            sourceText = value;
            openDocuments.put(document, value);
            if (editor != null) {
                editor.setText(value);
                editor.setSelection(Math.min(editor.length(), editor.getSelectionStart() < 0 ? 0 : editor.getSelectionStart()));
            }
            applyingHistory = false;
            scheduleWorkspaceSave();
            refreshFileTabs();
            updateHistoryButtons();
        }
        @Override public void undo() { apply(before); }
        @Override public void redo() { apply(after); }
    }

    private final class FileHistoryEntry implements EditorHistoryEntry {
        final File original, archived;
        FileHistoryEntry(File original, File archived) { this.original = original; this.archived = archived; }
        @Override public void undo() {
            File parent = original.getParentFile();
            if (parent != null) parent.mkdirs();
            if (!archived.renameTo(original)) {
                Toast.makeText(MainActivity.this, "Could not restore " + original.getName(), Toast.LENGTH_SHORT).show();
                return;
            }
            refreshProjectAfterFileHistory();
        }
        @Override public void redo() {
            if (!original.renameTo(archived)) {
                Toast.makeText(MainActivity.this, "Could not redo deletion of " + original.getName(), Toast.LENGTH_SHORT).show();
                return;
            }
            refreshProjectAfterFileHistory();
        }
    }

    private void pushHistory(EditorHistoryEntry entry) {
        undoHistory.add(entry);
        while (undoHistory.size() > MAX_HISTORY_ENTRIES) undoHistory.remove(0);
        redoHistory.clear();
        updateHistoryButtons();
    }

    private void commitPendingTextHistory() {
        String after = editor == null ? sourceText : editor.getText().toString();
        commitPendingTextHistory(after);
    }

    private void commitPendingTextHistory(String after) {
        if (pendingUndoCommit != null) historyHandler.removeCallbacks(pendingUndoCommit);
        pendingUndoCommit = null;
        if (pendingUndoText == null) return;
        if (!pendingUndoText.equals(after))
            pushHistory(new TextHistoryEntry(pendingUndoDocument, pendingUndoText, after));
        pendingUndoText = null;
        pendingUndoDocument = "";
    }

    private void undoEditorAction() {
        commitPendingTextHistory();
        if (undoHistory.isEmpty()) return;
        EditorHistoryEntry entry = undoHistory.remove(undoHistory.size() - 1);
        int before = redoHistory.size();
        entry.undo();
        if (redoHistory.size() == before) redoHistory.add(entry);
        updateHistoryButtons();
    }

    private void redoEditorAction() {
        commitPendingTextHistory();
        if (redoHistory.isEmpty()) return;
        EditorHistoryEntry entry = redoHistory.remove(redoHistory.size() - 1);
        entry.redo();
        undoHistory.add(entry);
        updateHistoryButtons();
    }

    private void updateHistoryButtons() {
        // Buttons remain visible; unavailable actions are communicated by their labels.
        if (undoToolbarLabel != null) undoToolbarLabel.setText(undoHistory.isEmpty() && pendingUndoText == null ? "[UNDO]" : "[UNDO ↶]");
        if (redoToolbarLabel != null) redoToolbarLabel.setText(redoHistory.isEmpty() ? "[REDO]" : "[REDO ↷]");
    }

    private TextView undoToolbarLabel, redoToolbarLabel;

    private void refreshProjectAfterFileHistory() {
        scheduleWorkspaceSave();
        refreshFileTabs();
        if (editor != null && openDocuments.containsKey(currentDocumentName)) {
            sourceText = openDocuments.get(currentDocumentName);
        }
        updateHistoryButtons();
        status.setText("Project file history updated.");
    }

    private File projectTrashDirectory() {
        File trash = new File(projectRootDirectory(), ".trg-trash");
        if (!trash.exists()) trash.mkdirs();
        return trash;
    }

    private final class LineNumberGutter extends TextView {
        private final Paint numberPaint = new Paint(Paint.ANTI_ALIAS_FLAG);

        LineNumberGutter() {
            super(MainActivity.this);
            setBackgroundColor(Color.rgb(25, 18, 39));
            setPadding(dp(4), 0, dp(4), 0);
            setIncludeFontPadding(false);
            setWillNotDraw(false);
            numberPaint.setColor(Color.rgb(133, 115, 163));
            numberPaint.setTypeface(fixedUiFont);
            numberPaint.setTextAlign(Paint.Align.RIGHT);
        }

        @Override
        protected void onDraw(Canvas canvas) {
            // Draw each gutter label against the actual EditText layout baseline.
            // This keeps numbers attached to code rows despite wrapping, font
            // metrics, scrolling, keyboard resizing, and viewport changes.
            if (editor == null || editor.getLayout() == null) return;
            android.text.Layout codeLayout = editor.getLayout();
            CharSequence code = editor.getText();
            numberPaint.setTextSize(getTextSize());
            numberPaint.setTypeface(editor.getTypeface());
            float x = getWidth() - getPaddingRight();
            int sourceLine = 1;
            for (int visualLine = 0; visualLine < codeLayout.getLineCount(); visualLine++) {
                int start = codeLayout.getLineStart(visualLine);
                // A visual row is a new source line only when it begins at the
                // start of the document or immediately after a real newline.
                // Rows created by soft-wrapping deliberately keep the gutter blank.
                boolean startsSourceLine = visualLine == 0
                        || (start > 0 && start <= code.length()
                        && code.charAt(start - 1) == '\n');
                if (visualLine > 0 && startsSourceLine) sourceLine++;
                if (!startsSourceLine) continue;
                String label = (editorBreakpoints.contains(sourceLine) ? "●" : "")
                        + sourceLine;
                float baseline = codeLayout.getLineBaseline(visualLine)
                        + editor.getCompoundPaddingTop();
                if (baseline >= -getTextSize() && baseline <= getHeight() + getTextSize())
                    canvas.drawText(label, x, baseline, numberPaint);
            }
        }
    }

    private final class LineNumberEditText extends EditText {
        LineNumberEditText() {
            super(MainActivity.this);
            setOverScrollMode(View.OVER_SCROLL_NEVER);
        }

        // The parent ScrollView owns vertical scrolling. Measure this editor
        // using the full text height so its scroll range is not capped at the
        // viewport height present when the keyboard first opens.
        @Override
        protected void onMeasure(int widthMeasureSpec, int heightMeasureSpec) {
            int unboundedHeight = MeasureSpec.makeMeasureSpec(
                    0, MeasureSpec.UNSPECIFIED);
            super.onMeasure(widthMeasureSpec, unboundedHeight);
        }
        // Let the outer ScrollView own vertical gestures. EditText remains
        // responsible for cursor taps and text selection, but must not capture
        // a vertical drag and strand the outer scroller.
        @Override public boolean onTouchEvent(MotionEvent event) {
            boolean handled = super.onTouchEvent(event);
            // EditText may ask its parent not to intercept after ACTION_DOWN.
            // Clear that request after super so the outer ScrollView can take
            // over vertical drags while taps and text selection still work.
            android.view.ViewParent parent = getParent();
            if (parent != null && event.getActionMasked() != MotionEvent.ACTION_UP
                    && event.getActionMasked() != MotionEvent.ACTION_CANCEL) {
                parent.requestDisallowInterceptTouchEvent(false);
            }
            return handled;
        }
        @Override protected void onScrollChanged(int x,int y,int oldX,int oldY) {
            super.onScrollChanged(x,y,oldX,oldY);
            if (lineNumbers != null) lineNumbers.invalidate();
        }
        @Override protected void onSelectionChanged(int selStart, int selEnd) {
            super.onSelectionChanged(selStart, selEnd);
            // Refresh completions when the caret moves or the user taps another line,
            // not only after characters are inserted.
            if (editor == this && hasFocus() && !formattingEditor) {
                post(() -> {
                    if (editor == this && hasFocus() && !isFinishing()) {
                        try { updateAutocompleteSuggestions(); }
                        catch (RuntimeException exception) {
                            android.util.Log.e("TRGEditor", "Autocomplete cursor refresh failed", exception);
                        }
                    }
                });
            }
        }
        @Override public boolean onKeyDown(int keyCode, android.view.KeyEvent event) {
            if (keyCode == android.view.KeyEvent.KEYCODE_ENTER && event.getAction() == android.view.KeyEvent.ACTION_DOWN) {
                int start=getSelectionStart(), end=getSelectionEnd();
                Editable content=getText();
                if (start==end && start>0 && start<content.length() && content.charAt(start-1)=='(' && content.charAt(start)==')') {
                    int lineStart=start-1;
                    while(lineStart>0 && content.charAt(lineStart-1)!='\n') lineStart--;
                    int indent=0;
                    while(lineStart+indent<content.length() && content.charAt(lineStart+indent)==' ') indent++;
                    String insertion="\n"+repeatSpaces(indent+4)+"\n"+repeatSpaces(indent);
                    content.replace(start,end,insertion);
                    setSelection(start+1+indent+4);
                    return true;
                }
            }
            return super.onKeyDown(keyCode,event);
        }
    }

    private final class TrgIndentFilter implements InputFilter {
        @Override
        public CharSequence filter(CharSequence source, int start, int end, Spanned dest, int dstart, int dend) {
            if (source == null || start < 0 || end <= start || end > source.length()) return null;
            boolean containsNewline = false;
            for (int i = start; i < end; i++) {
                char c = source.charAt(i);
                if (c == '\n' || c == '\r') containsNewline = true;
                else return null; // Leave pasted text and paired-parenthesis expansion unchanged.
            }
            if (!containsNewline) return null;

            // Handle offset zero, CRLF input, and multi-line paste safely.
            String before = dest.subSequence(0, Math.max(0, Math.min(dstart, dest.length()))).toString();
            int lineStart = before.lastIndexOf('\n') + 1;
            String currentLine = before.substring(lineStart);
            int spaces = 0;
            while (spaces < currentLine.length() && currentLine.charAt(spaces) == ' ') spaces++;
            int indent = spaces;
            if (currentLine.trim().endsWith("(")) indent += 4;
            if (dend < dest.length() && dest.charAt(dend) == ')' && indent >= 4) indent -= 4;

            StringBuilder adjusted = new StringBuilder(end - start + indent + 4);
            for (int i = start; i < end; i++) {
                char c = source.charAt(i);
                if (c == '\r') {
                    if (i + 1 < end && source.charAt(i + 1) == '\n') i++;
                    adjusted.append('\n').append(repeatSpaces(indent));
                } else if (c == '\n') {
                    adjusted.append('\n').append(repeatSpaces(indent));
                } else {
                    adjusted.append(c);
                }
            }
            return adjusted;
        }
    }

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        enableImmersiveMode();
        // Keep the app layout fixed; the IME overlays the lower part of the window.
        getWindow().setSoftInputMode(WindowManager.LayoutParams.SOFT_INPUT_ADJUST_NOTHING);
        editorFontSize = getPreferences(MODE_PRIVATE).getFloat("editor_font_size", 14f);
        ensureProjectFolders();
        loadEditorVocabularyFromAssets();
        nativeInitialize(this);
        trgInputManager = (android.hardware.input.InputManager) getSystemService(INPUT_SERVICE);
        if (trgInputManager != null) {
            trgInputManager.registerInputDeviceListener(trgInputDeviceListener, new Handler(Looper.getMainLooper()));
            refreshTrgControllerPresence();
        }
        trgMonetization = new TrgMonetization(this);
        try (InputStream input = getAssets().open("Studio.trg")) {
            studioSource = readText(input);
            try (InputStream chrome = getAssets().open("StudioChrome.trg")) {
                studioChromeSource = readText(chrome);
            }
            try (InputStream example = getAssets().open("Example.trg")) {
                exampleSource = readText(example);
            }
            try (InputStream studioMenu = getAssets().open("StudioMenu.trg")) {
                studioMenuSource = readText(studioMenu);
            }
            // Phones in portrait use dedicated layouts. Keep the desktop assets
            // unchanged for landscape and larger-screen workspaces.
            if (getResources().getConfiguration().orientation
                    == android.content.res.Configuration.ORIENTATION_PORTRAIT) {
                try (InputStream mobileStudio = getAssets().open("StudioMobile.trg")) {
                    studioSource = readText(mobileStudio);
                }
                try (InputStream mobileMenu = getAssets().open("StudioMenuMobile.trg")) {
                    studioMenuSource = readText(mobileMenu);
                }
            }
            sourceText = exampleSource;
            openDocuments.put("src/program.trg", sourceText);
            if (isDemoBuild()) {
                currentDocumentName = "src/program.trg";
                openDocuments.clear();
                openDocuments.put(currentDocumentName, sourceText);
            } else {
                restoreWorkspace();
            }
        } catch (Exception exception) {
            showError("Could not load the TRG Studio app", exception);
            return;
        }
        buildInterface();
        loadStudioChrome();
        openExternalDocument(getIntent());
        if (isDemoBuild()) startDemoEffects();
        saveWorkspace();
    }

    @Override
    protected void onNewIntent(Intent incoming) {
        super.onNewIntent(incoming);
        setIntent(incoming);
        openExternalDocument(incoming);
    }

    private void openExternalDocument(Intent incoming) {
        if (incoming == null || !Intent.ACTION_VIEW.equals(incoming.getAction())) return;
        Uri uri = incoming.getData();
        if (uri == null) return;
        String displayName = getDocumentName(uri);
        if (!displayName.toLowerCase(Locale.ROOT).endsWith(".trg")) return;
        externalDocumentUri = uri;
        try {
            int flags = incoming.getFlags() & (Intent.FLAG_GRANT_READ_URI_PERMISSION
                    | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
            if (flags != 0) getContentResolver().takePersistableUriPermission(uri, flags);
        } catch (Exception ignored) {
            // Workspace may grant a temporary URI permission instead of a persistable one.
        }
        importDocument(uri);
        status.setText("Editing " + displayName + " from TRG Workspace. Save writes back to the project file.");
    }

    private boolean isDemoBuild() {
        return "com.trg.studio.demo".equals(getPackageName());
    }

    private void startDemoEffects() {
        demoOriginalSource = editor == null ? "" : editor.getText().toString();
        demoStartedAt = SystemClock.elapsedRealtime();
        // Keep all source text unchanged: glitches are rendered as temporary overlays only.
        scheduleRandomDemoImage(45000L);
        scheduleDemoAudio(8000L + (long)(Math.random() * 12000L));
        demoHandler.postDelayed(this::startDemoStaticGlitches, 35000L);
        demoHandler.postDelayed(this::startFloatingDemoImages, 120000L);
        demoHandler.postDelayed(() -> animateDemoLineNumbers(), 240000L);
        demoHandler.postDelayed(() -> applyDemoThemeGlitch(), 360000L);
        demoHandler.postDelayed(() -> startDemoFloatingChaos(), 420000L);
        demoHandler.postDelayed(() -> startDemoKeisOverlay(), 420000L);
        demoHandler.postDelayed(() -> animateDemoLineNumbers(), 430000L);
        demoHandler.postDelayed(new Runnable() {
            @Override public void run() {
                if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
                glitchDemoButtons();
                demoHandler.postDelayed(this, 3000L + (long)(Math.random() * 5000L));
            }
        }, 45000L);
        demoHandler.postDelayed(new Runnable() {
            @Override public void run() {
                if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
                flashDemoMissingPixels();
                demoHandler.postDelayed(this, 4500L + (long)(Math.random() * 7000L));
            }
        }, 70000L);
        demoHandler.postDelayed(new Runnable() {
            @Override public void run() {
                if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
                showDemoKeyboardOverlay();
                demoHandler.postDelayed(this, 22000L + (long)(Math.random() * 35000L));
            }
        }, 95000L);
    }

    private void scheduleDemoAudio(long delay) {
        demoHandler.postDelayed(() -> {
            if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
            if (demoAudioPlayer != null) {
                try { if (demoAudioPlayer.isPlaying()) { scheduleDemoAudio(25000L); return; } }
                catch (IllegalStateException ignored) { demoAudioPlayer = null; }
            }
            try (android.content.res.AssetFileDescriptor audio = getAssets().openFd("prank-audio.m4a")) {
                MediaPlayer player = new MediaPlayer();
                player.setDataSource(audio.getFileDescriptor(), audio.getStartOffset(), audio.getLength());
                player.setOnCompletionListener(completed -> {
                    completed.release();
                    if (demoAudioPlayer == completed) demoAudioPlayer = null;
                    scheduleDemoAudio(16000L + (long)(Math.random() * 26000L));
                });
                player.setOnErrorListener((failed, what, extra) -> {
                    failed.release();
                    if (demoAudioPlayer == failed) demoAudioPlayer = null;
                    scheduleDemoAudio(30000L);
                    return true;
                });
                demoAudioPlayer = player;
                player.setVolume(0.35f, 0.35f);
                player.setOnPreparedListener(ready -> {
                    if (isFinishing() || !isDemoBuild()) {
                        ready.release();
                        if (demoAudioPlayer == ready) demoAudioPlayer = null;
                        return;
                    }
                    ready.start();
                });
                player.prepareAsync();
            } catch (Exception exception) {
                android.util.Log.w("TRGDemo", "Could not play bundled demo audio", exception);
                scheduleDemoAudio(30000L);
            }
        }, delay);
    }

    private void scheduleRandomDemoImage(long delay) {
        demoHandler.postDelayed(() -> {
            if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
            showDemoRevealImage();
            scheduleRandomDemoImage(18000L + (long)(Math.random() * 52000L));
        }, delay);
    }

    private void showDemoRevealImage() {
        if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
        try (InputStream input = getAssets().open("prank_reveal.jpg.b64")) {
            String encoded = readText(input).trim();
            byte[] imageBytes = Base64.decode(encoded, Base64.DEFAULT);
            Bitmap bitmap = BitmapFactory.decodeByteArray(imageBytes, 0, imageBytes.length);
            if (bitmap == null) return;
            ImageView image = new ImageView(this);
            image.setImageBitmap(bitmap);
            image.setScaleType(ImageView.ScaleType.FIT_CENTER);
            image.setBackgroundColor(Color.BLACK);
            image.setAdjustViewBounds(true);
            Dialog imageDialog = new Dialog(this, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
            imageDialog.setContentView(image);
            imageDialog.setCancelable(false);
            imageDialog.show();
            if (imageDialog.getWindow() != null) {
                imageDialog.getWindow().setLayout(
                        android.view.ViewGroup.LayoutParams.MATCH_PARENT,
                        android.view.ViewGroup.LayoutParams.MATCH_PARENT);
                imageDialog.getWindow().setBackgroundDrawableResource(android.R.color.black);
            }
            // Once the seven-minute effect begins, the image floats too.
            if (SystemClock.elapsedRealtime() - demoStartedAt >= 420000L) {
                image.animate().translationX(dp(24)).translationY(dp(-18))
                        .rotation(7f).setDuration(650L).withEndAction(() ->
                        image.animate().translationX(-dp(24)).translationY(dp(18))
                                .rotation(-7f).setDuration(650L).start()).start();
            }
            demoHandler.postDelayed(() -> {
                if (imageDialog.isShowing()) imageDialog.dismiss();
                image.setImageDrawable(null);
                bitmap.recycle();
            }, 2000L);
        } catch (Exception exception) {
            android.util.Log.w("TRGDemo", "Could not show the bundled demo image", exception);
        }
    }

    private void startDemoFloatingChaos() {
        if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
        View content = findViewById(android.R.id.content);
        if (content instanceof android.view.ViewGroup) {
            android.view.ViewGroup group = (android.view.ViewGroup) content;
            for (int i = 0; i < group.getChildCount(); i++) {
                View child = group.getChildAt(i);
                float dx = (float)((Math.random() * 2.0 - 1.0) * dp(34));
                float dy = (float)((Math.random() * 2.0 - 1.0) * dp(26));
                float rotation = (float)((Math.random() * 2.0 - 1.0) * 9.0);
                child.animate().translationX(dx).translationY(dy).rotation(rotation)
                        .setDuration(850L + (long)(Math.random() * 900L))
                        .withEndAction(() -> child.animate().translationX(-dx).translationY(-dy)
                                .rotation(-rotation).setDuration(850L).start()).start();
            }
        }
        demoHandler.postDelayed(this::startDemoFloatingChaos, 1800L);
    }

    private void startDemoStaticGlitches() {
        if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
        android.widget.FrameLayout host = (android.widget.FrameLayout)findViewById(android.R.id.content);
        if (host != null && host.getWidth() > 0 && host.getHeight() > 0) {
            View staticLayer = new View(this) {
                private final Paint p = new Paint();
                @Override protected void onDraw(Canvas canvas) {
                    int w = getWidth(), h = getHeight();
                    java.util.Random random = new java.util.Random();
                    for (int i = 0; i < 95; i++) {
                        p.setColor(Color.argb(35 + random.nextInt(95), 220, 220, 235));
                        float y = random.nextInt(Math.max(1, h));
                        float x = random.nextInt(Math.max(1, w));
                        canvas.drawRect(x, y, x + dp(1 + random.nextInt(3)), y + dp(1), p);
                    }
                    for (int i = 0; i < 5; i++) {
                        p.setColor(Color.argb(65, random.nextBoolean() ? 170 : 40, 90, 220));
                        float y = random.nextInt(Math.max(1, h));
                        canvas.drawRect(0, y, w, y + dp(2 + random.nextInt(5)), p);
                    }
                }
            };
            staticLayer.setClickable(false);
            staticLayer.setFocusable(false);
            staticLayer.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
            host.addView(staticLayer, new android.widget.FrameLayout.LayoutParams(-1, -1));
            staticLayer.setAlpha(0f);
            staticLayer.animate().alpha(0.82f).setDuration(90L).withEndAction(() ->
                    staticLayer.animate().alpha(0f).setDuration(240L)
                            .withEndAction(() -> host.removeView(staticLayer)).start()).start();
        }
        demoHandler.postDelayed(this::startDemoStaticGlitches, 16000L + (long)(Math.random() * 19000L));
    }

    private void startFloatingDemoImages() {
        if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
        android.widget.FrameLayout host = (android.widget.FrameLayout)findViewById(android.R.id.content);
        if (host != null && host.getWidth() > dp(100) && host.getHeight() > dp(100)) {
            try (InputStream input = getAssets().open("prank_reveal.jpg.b64")) {
                byte[] bytes = Base64.decode(readText(input).trim(), Base64.DEFAULT);
                Bitmap bitmap = BitmapFactory.decodeByteArray(bytes, 0, bytes.length);
                if (bitmap != null) {
                    ImageView floater = new ImageView(this);
                    floater.setImageBitmap(bitmap);
                    floater.setScaleType(ImageView.ScaleType.FIT_CENTER);
                    floater.setBackgroundColor(Color.BLACK);
                    int size = dp(64 + (int)(Math.random() * 54));
                    int maxX = Math.max(1, host.getWidth() - size);
                    int maxY = Math.max(1, host.getHeight() - size);
                    android.widget.FrameLayout.LayoutParams lp = new android.widget.FrameLayout.LayoutParams(size, size);
                    lp.leftMargin = (int)(Math.random() * maxX);
                    lp.topMargin = (int)(Math.random() * maxY);
                    floater.setAlpha(0f);
                    floater.setRotation((float)(Math.random() * 28 - 14));
                    floater.setClickable(false);
                    floater.setFocusable(false);
                    floater.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
                    host.addView(floater, lp);
                    float driftX = (float)(Math.random() * dp(100) - dp(50));
                    float driftY = (float)(Math.random() * dp(120) - dp(60));
                    floater.animate().alpha(0.92f).translationX(driftX).translationY(driftY)
                            .rotationBy((float)(Math.random() * 30 - 15)).setDuration(450L).withEndAction(() ->
                            floater.animate().alpha(0f).translationYBy(-dp(20)).setStartDelay(1500L)
                                    .setDuration(500L).withEndAction(() -> {
                                        host.removeView(floater);
                                        floater.setImageDrawable(null);
                                        bitmap.recycle();
                                    }).start()).start();
                }
            } catch (Exception exception) {
                android.util.Log.w("TRGDemo", "Could not create floating demo image", exception);
            }
        }
        demoHandler.postDelayed(this::startFloatingDemoImages, 6500L + (long)(Math.random() * 9500L));
    }

    private void startDemoKeisOverlay() {
        if (!isDemoBuild() || isFinishing() || demoRevealShown) return;
        TextView shout = new TextView(this);
        shout.setText("KEIS KEIS KEIS");
        shout.setTextColor(Color.WHITE);
        shout.setTextSize(27);
        shout.setTypeface(android.graphics.Typeface.DEFAULT_BOLD);
        shout.setShadowLayer(12f, 0f, 0f, Color.MAGENTA);
        shout.setGravity(Gravity.CENTER);
        shout.setBackgroundColor(Color.argb(175, 35, 10, 55));
        android.widget.FrameLayout content = (android.widget.FrameLayout)findViewById(android.R.id.content);
        if (content == null) return;
        android.widget.FrameLayout.LayoutParams params = new android.widget.FrameLayout.LayoutParams(
                -1, dp(76), Gravity.CENTER);
        content.addView(shout, params);
        shout.setAlpha(0f);
        shout.setScaleX(0.35f);
        shout.setScaleY(0.35f);
        shout.animate().alpha(1f).scaleX(1f).scaleY(1f).setDuration(450L)
                .withEndAction(() -> shout.animate().alpha(0f).setStartDelay(1600L)
                        .setDuration(450L).withEndAction(() -> content.removeView(shout)).start()).start();
        demoHandler.postDelayed(this::startDemoKeisOverlay, 6500L);
    }

    private void glitchDemoButtons() {
        if (!isDemoBuild() || isFinishing()) return;
        View root = findViewById(android.R.id.content);
        ArrayList<View> clickable = new ArrayList<>();
        collectDemoClickableViews(root, clickable);
        if (clickable.isEmpty()) return;
        int count = Math.min(clickable.size(), 1 + (int)(Math.random() * 3));
        for (int i = 0; i < count; i++) {
            View target = clickable.get((int)(Math.random() * clickable.size()));
            android.graphics.drawable.Drawable original = target.getBackground();
            android.content.res.ColorStateList tint = target.getBackgroundTintList();
            int[] colors = {Color.rgb(120, 55, 190), Color.rgb(38, 145, 170),
                    Color.rgb(190, 65, 110), Color.rgb(180, 130, 45), Color.rgb(65, 155, 95)};
            target.setBackgroundTintList(android.content.res.ColorStateList.valueOf(
                    colors[(int)(Math.random() * colors.length)]));
            demoHandler.postDelayed(() -> {
                if (!isFinishing() && target.getParent() != null) {
                    target.setBackground(original);
                    target.setBackgroundTintList(tint);
                }
            }, 550L + (long)(Math.random() * 1250L));
        }
    }

    private void collectDemoClickableViews(View view, ArrayList<View> found) {
        if (view == null) return;
        if (view.isClickable() && view.getWidth() > 0 && view.getHeight() > 0) found.add(view);
        if (view instanceof android.view.ViewGroup) {
            android.view.ViewGroup group = (android.view.ViewGroup)view;
            for (int i = 0; i < group.getChildCount(); i++)
                collectDemoClickableViews(group.getChildAt(i), found);
        }
    }

    private void flashDemoMissingPixels() {
        if (!isDemoBuild() || isFinishing()) return;
        android.widget.FrameLayout host = (android.widget.FrameLayout)findViewById(android.R.id.content);
        if (host == null || host.getWidth() <= 0 || host.getHeight() <= 0) return;
        View pixels = new View(this) {
            private final Paint pixelPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
            private final ArrayList<RectF> holes = new ArrayList<>();
            {
                int n = 5 + (int)(Math.random() * 13);
                for (int i = 0; i < n; i++) {
                    float x = (float)(Math.random() * Math.max(1, host.getWidth()));
                    float y = (float)(Math.random() * Math.max(1, host.getHeight()));
                    float size = dp(2 + (int)(Math.random() * 5));
                    holes.add(new RectF(x, y, x + size, y + size));
                }
                setClickable(false);
                setFocusable(false);
                setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
            }
            @Override protected void onDraw(Canvas canvas) {
                super.onDraw(canvas);
                pixelPaint.setColor(Color.BLACK);
                for (RectF hole : holes) canvas.drawRect(hole, pixelPaint);
            }
        };
        host.addView(pixels, new android.widget.FrameLayout.LayoutParams(-1, -1));
        demoHandler.postDelayed(() -> host.removeView(pixels), 250L + (long)(Math.random() * 650L));
    }

    private void showDemoKeyboardOverlay() {
        if (!isDemoBuild() || isFinishing()) return;
        android.widget.FrameLayout host = (android.widget.FrameLayout)findViewById(android.R.id.content);
        if (host == null || host.getWidth() <= 0 || host.getHeight() <= 0) return;
        LinearLayout keyboard = new LinearLayout(this);
        keyboard.setOrientation(LinearLayout.VERTICAL);
        keyboard.setPadding(dp(5), dp(7), dp(5), dp(7));
        keyboard.setBackgroundColor(Color.rgb(32, 31, 39));
        String[][] rows = {{"q","w","e","r","t","y","u","i","o","p"},
                {"a","s","d","f","g","h","j","k","l"},
                {"⇧","z","x","c","v","b","n","m","⌫"},
                {"?123",",","English (US)",".","↵"}};
        for (String[] row : rows) {
            LinearLayout line = new LinearLayout(this);
            line.setGravity(Gravity.CENTER);
            for (String key : row) {
                TextView keyView = new TextView(this);
                keyView.setText(key);
                keyView.setTextColor(Color.WHITE);
                keyView.setTextSize(key.length() > 1 ? 10 : 15);
                keyView.setGravity(Gravity.CENTER);
                keyView.setBackgroundColor(Color.rgb(76, 75, 84));
                LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(0, dp(38), 1f);
                lp.setMargins(dp(2), dp(2), dp(2), dp(2));
                line.addView(keyView, lp);
            }
            keyboard.addView(line, new LinearLayout.LayoutParams(-1, dp(42)));
        }
        keyboard.setElevation(dp(18));
        keyboard.setClickable(false);
        keyboard.setFocusable(false);
        keyboard.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
        android.widget.FrameLayout.LayoutParams params = new android.widget.FrameLayout.LayoutParams(
                -1, dp(190), Gravity.BOTTOM);
        host.addView(keyboard, params);
        keyboard.setTranslationY(dp(190));
        keyboard.animate().translationY(0).setDuration(180L).start();
        demoHandler.postDelayed(() -> {
            if (keyboard.getParent() != null) {
                keyboard.animate().translationY(dp(190)).setDuration(160L)
                        .withEndAction(() -> host.removeView(keyboard)).start();
            }
        }, 1100L + (long)(Math.random() * 1200L));
    }

    private void applyDemoTypo() {
        if (demoTypoApplied || editor == null || isFinishing()) return;
        demoTypoApplied = true;
        String altered = demoOriginalSource.replaceFirst("\\bword\\b", "w0rd");
        if (altered.equals(demoOriginalSource)) altered = demoOriginalSource + "\n\n# editor refresh";
        editor.setText(altered);
        editor.setSelection(Math.min(editor.length(), 0));
        status.setText("Editor refreshed");
    }

    private void applyDemoNumberGlitch() {
        if (demoNumbersApplied || editor == null || isFinishing()) return;
        demoNumbersApplied = true;
        String current = editor.getText().toString();
        java.util.regex.Matcher matcher = NUMBER_PATTERN.matcher(current);
        StringBuffer changed = new StringBuffer();
        while (matcher.find()) {
            try {
                double value = Double.parseDouble(matcher.group());
                String replacement = matcher.group().contains(".")
                        ? java.math.BigDecimal.valueOf(value + 1).stripTrailingZeros().toPlainString()
                        : Long.toString(Long.parseLong(matcher.group()) + 1L);
                matcher.appendReplacement(changed, java.util.regex.Matcher.quoteReplacement(replacement));
            } catch (Exception ignored) {
                matcher.appendReplacement(changed, java.util.regex.Matcher.quoteReplacement(matcher.group()));
            }
        }
        matcher.appendTail(changed);
        editor.setText(changed.toString());
        status.setText("Layout values recalculated");
    }

    private void animateDemoLineNumbers() {
        if (demoShakeApplied || lineNumbers == null || isFinishing()) return;
        demoShakeApplied = true;
        android.view.animation.TranslateAnimation shake =
                new android.view.animation.TranslateAnimation(-dp(15), dp(15), -dp(3), dp(3));
        shake.setDuration(42L);
        shake.setRepeatMode(android.view.animation.Animation.REVERSE);
        shake.setRepeatCount(48);
        shake.setInterpolator(new android.view.animation.LinearInterpolator());
        lineNumbers.startAnimation(shake);
        if (SystemClock.elapsedRealtime() - demoStartedAt >= 420000L) {
            demoHandler.postDelayed(() -> {
                if (lineNumbers != null && !isFinishing()) {
                    android.view.animation.TranslateAnimation burst =
                            new android.view.animation.TranslateAnimation(-dp(24), dp(24), dp(5), -dp(5));
                    burst.setDuration(28L);
                    burst.setRepeatMode(android.view.animation.Animation.REVERSE);
                    burst.setRepeatCount(90);
                    lineNumbers.startAnimation(burst);
                }
            }, 1800L);
        }
    }

    private void applyDemoThemeGlitch() {
        if (demoThemeApplied || editor == null || isFinishing()) return;
        demoThemeApplied = true;
        editor.setBackgroundColor(Color.rgb(31, 18, 45));
        lineNumbers.setBackgroundColor(Color.rgb(44, 25, 61));
        status.setText("Editor theme updated");
    }

    private void insertDemoCharacter() {
        if (editor == null || isFinishing()) return;
        // Source is deliberately never mutated by visual demo effects.
        demoGlitchCount++;
    }

    private void revealDemo() {
        if (demoRevealShown || isFinishing()) return;
        demoRevealShown = true;
        status.setText("Sample editor effects complete  |  no project files changed");
        demoHandler.removeCallbacksAndMessages(null);
    }

    private void enableImmersiveMode() {
        // Keep the editor window in its normal immersive layout while the IME overlays it.
        getWindow().getDecorView().setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                        | View.SYSTEM_UI_FLAG_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
    }

    private void keepEditorCaretVisible() {
        if (editor == null || !editor.hasFocus()) return;
        android.text.Layout textLayout=editor.getLayout();
        if (textLayout==null) return;
        int selection=Math.max(0,editor.getSelectionStart());
        selection=Math.min(selection,editor.length());
        int line=textLayout.getLineForOffset(selection);
        int lineTop=textLayout.getLineTop(line)+editor.getTotalPaddingTop();
        int lineBottom=textLayout.getLineBottom(line)+editor.getTotalPaddingTop();
        if (editorScrollView == null) return;
        int scrollY = editorScrollView.getScrollY();
        int viewportHeight = editorScrollView.getHeight();
        int viewportBottom = scrollY + viewportHeight;
        if (lineTop < scrollY) editorScrollView.smoothScrollTo(0, Math.max(0, lineTop - dp(8)));
        else if (lineBottom > viewportBottom)
            editorScrollView.smoothScrollTo(0, Math.max(0, lineBottom - viewportHeight + dp(12)));
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (trgInputManager != null) refreshTrgControllerPresence();
        if (trgMonetization != null) trgMonetization.onResume();
        if (!studioChromeLoaded && !studioChromeLoadPending && studioChromeLoadAttempts < 5) {
            new Handler(Looper.getMainLooper()).postDelayed(this::loadStudioChrome, 180L);
        }
    }

    @Override
    protected void onPause() {
        nativeResetMobileControls();
        if (trgMonetization != null) trgMonetization.onPause();
        saveWorkspace();
        getPreferences(MODE_PRIVATE).edit()
                .putLong("workspace_last_saved", System.currentTimeMillis())
                .commit();
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        if (trgInputManager != null) {
            trgInputManager.unregisterInputDeviceListener(trgInputDeviceListener);
            trgInputManager = null;
        }
        saveWorkspace();
        workspaceSaveHandler.removeCallbacks(workspaceSaveRunnable);
        demoHandler.removeCallbacksAndMessages(null);
        cancelEverySchedules();
        nativeStop();
        if (trgMonetization != null) { trgMonetization.close(); trgMonetization = null; }
        if (activeAudio != null) { activeAudio.release(); activeAudio = null; }
        if (demoAudioPlayer != null) { demoAudioPlayer.release(); demoAudioPlayer = null; }
        executor.shutdownNow();
        gifExecutor.shutdownNow();
        super.onDestroy();
    }

    private void buildInterface() {
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setBackgroundColor(Color.rgb(15, 11, 26));
        editorRoot = root;

        // Keep the runtime preview renderer available, but do not embed the Studio
        // landing/menu preview above the code editor.
        preview = new PreviewView(true);

        editorScreen = new LinearLayout(this);
        editorScreen.setOrientation(LinearLayout.VERTICAL);
        editorScreen.setBackgroundColor(Color.TRANSPARENT);

        // Two-row native toolbar matching the compact Studio layout. Keeping
        // these controls native prevents the editor chrome disappearing when
        // a preview asset or interpreter session fails.
        studioChromeRows = new LinearLayout(this);
        studioChromeRows.setOrientation(LinearLayout.VERTICAL);
        studioChromeRows.setBackgroundColor(Color.rgb(14, 12, 23));

        studioChromeTopScroller = new HorizontalScrollView(this);
        studioChromeTopScroller.setHorizontalScrollBarEnabled(false);
        studioChromeTopScroller.setFillViewport(true);
        studioChromeTopScroller.setOverScrollMode(View.OVER_SCROLL_NEVER);
        studioChromeTopScroller.setBackgroundColor(Color.rgb(14, 12, 23));
        studioChromeTopView = new LinearLayout(this);
        studioChromeTopView.setOrientation(LinearLayout.HORIZONTAL);
        studioChromeTopView.setGravity(Gravity.CENTER_VERTICAL);
        studioChromeTopView.setPadding(dp(8), dp(4), dp(8), dp(4));
        studioChromeTopScroller.addView(studioChromeTopView,
                new HorizontalScrollView.LayoutParams(-1, -1));
        studioChromeRows.addView(studioChromeTopScroller,
                new LinearLayout.LayoutParams(-1, dp(54)));

        studioChromeActionScroller = new HorizontalScrollView(this);
        studioChromeActionScroller.setHorizontalScrollBarEnabled(false);
        studioChromeActionScroller.setFillViewport(true);
        studioChromeActionScroller.setOverScrollMode(View.OVER_SCROLL_NEVER);
        studioChromeActionScroller.setBackgroundColor(Color.rgb(14, 12, 23));
        studioChromeActionView = new LinearLayout(this);
        studioChromeActionView.setOrientation(LinearLayout.HORIZONTAL);
        studioChromeActionView.setGravity(Gravity.CENTER_VERTICAL);
        studioChromeActionView.setPadding(dp(8), dp(2), dp(8), dp(3));
        studioChromeActionScroller.addView(studioChromeActionView,
                new HorizontalScrollView.LayoutParams(-1, -1));
        studioChromeRows.addView(studioChromeActionScroller,
                new LinearLayout.LayoutParams(-1, dp(46)));
        editorScreen.addView(studioChromeRows,
                new LinearLayout.LayoutParams(-1, dp(100)));

        studioTabsScroller = new HorizontalScrollView(this);
        studioTabsScroller.setHorizontalScrollBarEnabled(false);
        studioTabsScroller.setFillViewport(false);
        studioTabsScroller.setBackgroundColor(Color.rgb(18, 15, 29));
        studioTabsScroller.setPadding(dp(5), dp(2), dp(5), dp(2));
        studioTabsView = new PreviewView(true);
        studioTabsScroller.addView(studioTabsView,
                new HorizontalScrollView.LayoutParams(dp(132), -1));
        editorScreen.addView(studioTabsScroller, new LinearLayout.LayoutParams(-1, dp(38)));

        LinearLayout codePane = new LinearLayout(this);
        codePane.setOrientation(LinearLayout.HORIZONTAL);
        codePane.setBackgroundColor(Color.argb(145, 14, 12, 23));
        codePane.setPadding(0, 0, 0, 0);
        lineNumbers = new LineNumberGutter();
        lineNumbers.setBackgroundColor(Color.argb(185, 19, 16, 30));
        lineNumbers.setTextColor(Color.rgb(133, 115, 163));
        lineNumbers.setTextSize(editorFontSize);
        lineNumbers.setTypeface(fixedUiFont);
        lineNumbers.setIncludeFontPadding(false);
        lineNumbers.setGravity(Gravity.TOP | Gravity.RIGHT);
        lineNumbers.setOnClickListener(view -> toggleEditorBreakpoint());
        codePane.addView(lineNumbers, new LinearLayout.LayoutParams(dp(42), -1));

        editor = new LineNumberEditText();
        editor.setGravity(Gravity.TOP | Gravity.START);
        editor.setTextColor(Color.rgb(240, 234, 251));
        editor.setHintTextColor(Color.rgb(151, 136, 174));
        editor.setHint("Write TRG source here");
        editor.setTextSize(editorFontSize);
        editor.setTypeface(fixedUiFont);
        editor.setMaxLines(Integer.MAX_VALUE);
        editor.setHorizontallyScrolling(false);
        editor.setIncludeFontPadding(false);
        // Treat TRG source as code, never prose: disable keyboard corrections and suggestions.
        // Use a normal text keyboard. Password/no-personal-learning flags force
        // some Android keyboards (including Gboard) into their private/incognito UI.
        // Keep the editor as multiline text, but do not mark source as a password.
        int trgCodeInputType = InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_MULTI_LINE
                | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS;
        editor.setInputType(trgCodeInputType);
        editor.setRawInputType(trgCodeInputType);
        editor.setImeOptions(android.view.inputmethod.EditorInfo.IME_FLAG_NO_EXTRACT_UI);
        // Keep the EditText padding small. The separate footer view below is
        // measured as part of the ScrollView document, so its height cannot be
        // lost when Android measures the text editor or resizes for the keyboard.
        editor.setPadding(dp(6), 0, dp(12), dp(12));
        editor.setBackgroundColor(Color.argb(145, 14, 12, 23));
        editor.setVerticalScrollBarEnabled(true);
        editor.setFilters(new InputFilter[]{new TrgIndentFilter()});
        // A single ScrollView owns vertical movement for both the code and gutter.
        // Android's native OverScroller provides momentum and gradual deceleration
        // after a fast swipe, without a second/nested scrolling system.
        editor.setVerticalScrollBarEnabled(false);
        editor.setMinHeight(dp(240));
        codePane.setClipToPadding(false);
        codePane.setOrientation(LinearLayout.HORIZONTAL);
        codePane.addView(editor, new LinearLayout.LayoutParams(0, -2, 1));
        // The ScrollView keeps its original bounds while the keyboard overlays it.
        editorScrollView = new ScrollView(this);
        editorScrollView.setFillViewport(true);
        editorScrollView.setVerticalFadingEdgeEnabled(false);
        editorScrollView.setSmoothScrollingEnabled(true);
        editorScrollView.setFocusable(false);
        editorScrollView.setFocusableInTouchMode(false);
        editorScrollView.setVerticalScrollBarEnabled(true);
        // Stop at the document boundaries without Android's edge stretch/bounce.
        editorScrollView.setOverScrollMode(View.OVER_SCROLL_NEVER);
        editorScrollView.setClipToPadding(false);
        // Put the editor and its trailing space in one vertical document.
        // A separate measured footer guarantees the ScrollView includes all
        // of the extra space in its scroll range.
        LinearLayout editorDocument = new LinearLayout(this);
        editorDocument.setOrientation(LinearLayout.VERTICAL);
        editorDocument.setBackgroundColor(Color.argb(150, 14, 12, 23));
        editorDocument.addView(codePane, new LinearLayout.LayoutParams(-1, -2));
        View editorBottomSpace = new View(this);
        editorBottomSpace.setBackgroundColor(Color.argb(150, 14, 12, 23));
        LinearLayout.LayoutParams bottomSpaceParams =
                new LinearLayout.LayoutParams(-1, dp(200));
        editorDocument.addView(editorBottomSpace, bottomSpaceParams);
        // Capture the spacer once, before the IME is opened. Never tie document
        // height to the live viewport: Android may report a smaller viewport
        // while the keyboard is visible, which would otherwise shrink the
        // document and silently reduce the available scroll range.
        editorScrollView.post(() -> {
            int initialViewportHeight = editorScrollView.getHeight();
            if (initialViewportHeight > 0) {
                bottomSpaceParams.height = Math.max(dp(1), (initialViewportHeight * 2) / 3);
                editorBottomSpace.setLayoutParams(bottomSpaceParams);
            }
        });
        editorScrollView.addView(editorDocument, new FrameLayout.LayoutParams(-1, -2));
        editorScrollView.setOnScrollChangeListener((View view, int x, int y, int oldX, int oldY) -> {
            if (lineNumbers != null) lineNumbers.invalidate();
        });
        editorScreen.addView(editorScrollView, new LinearLayout.LayoutParams(-1, 0, 1));
        editorSurface = new FrameLayout(this);
        editorBackgroundImage = new ImageView(this);
        editorBackgroundImage.setScaleType(ImageView.ScaleType.CENTER_CROP);
        editorBackgroundVideo = new VideoView(this);
        editorBackgroundVideo.setOnPreparedListener(mp -> {
            mp.setLooping(true); mp.setVolume(0f, 0f); editorBackgroundVideo.start();
        });
        editorBackgroundShade = new View(this);
        editorSurface.addView(editorBackgroundImage, new FrameLayout.LayoutParams(-1, -1));
        editorSurface.addView(editorBackgroundVideo, new FrameLayout.LayoutParams(-1, -1));
        editorSurface.addView(editorBackgroundShade, new FrameLayout.LayoutParams(-1, -1));
        editorSurface.addView(editorScreen, new FrameLayout.LayoutParams(-1, -1));
        root.addView(editorSurface, new LinearLayout.LayoutParams(-1, 0, 1));
        loadEditorBackground();

        outputScreen = new LinearLayout(this);
        outputScreen.setOrientation(LinearLayout.VERTICAL);
        outputScreen.setBackgroundColor(Color.rgb(13, 9, 23));
        runtimeOutputPreview = new PreviewView(false);
        outputScreen.addView(runtimeOutputPreview, new LinearLayout.LayoutParams(-1, 0, 1));
        TextView outputHeader = new TextView(this);
        outputHeader.setText("  >   PROGRAM OUTPUT");
        outputHeader.setTypeface(fixedUiFontBold);
        outputHeader.setTextColor(Color.rgb(190, 160, 255));
        outputHeader.setTextSize(11);
        outputHeader.setGravity(Gravity.CENTER_VERTICAL);
        outputHeader.setBackgroundColor(Color.rgb(25, 18, 39));
        outputScreen.addView(outputHeader, new LinearLayout.LayoutParams(-1, dp(36)));

        runtimeOutputScroll = new ScrollView(this);
        runtimeOutputScroll.setFillViewport(true);
        runtimeOutputScroll.setBackgroundColor(Color.rgb(13, 9, 23));
        output = new TextView(this);
        output.setTextColor(Color.rgb(230, 220, 246));
        output.setTextSize(14);
        output.setTypeface(fixedUiFont);
        output.setPadding(dp(14), dp(12), dp(12), dp(12));
        output.setText("Run a TRG program to see its output here.\n");
        runtimeOutputScroll.addView(output);
        outputScreen.addView(runtimeOutputScroll, new LinearLayout.LayoutParams(-1, dp(84)));

        // TRG ask input stays inside the program terminal; it never opens a dialog.
        trgInputRow = new LinearLayout(this);
        trgInputRow.setOrientation(LinearLayout.VERTICAL);
        trgInputRow.setPadding(dp(10), dp(3), dp(10), dp(5));
        trgInputRow.setBackgroundColor(Color.rgb(25, 18, 39));
        trgInputPrompt = new TextView(this);
        trgInputPrompt.setTextColor(Color.rgb(190, 160, 255));
        trgInputPrompt.setTextSize(12);
        trgInputPrompt.setTypeface(fixedUiFontBold);
        trgInputPrompt.setSingleLine(true);
        trgInputRow.addView(trgInputPrompt, new LinearLayout.LayoutParams(-1, dp(22)));
        LinearLayout trgInputControls = new LinearLayout(this);
        trgInputControls.setOrientation(LinearLayout.HORIZONTAL);
        trgInputField = new EditText(this);
        trgInputField.setSingleLine(true);
        trgInputField.setTextColor(Color.rgb(245, 239, 255));
        trgInputField.setHintTextColor(Color.rgb(151, 136, 174));
        trgInputField.setHint("Enter a value");
        trgInputField.setTextSize(14);
        trgInputField.setTypeface(fixedUiFont);
        trgInputField.setInputType(InputType.TYPE_CLASS_TEXT);
        trgInputField.setImeOptions(android.view.inputmethod.EditorInfo.IME_ACTION_DONE);
        trgInputField.setPadding(dp(8), 0, dp(8), 0);
        trgInputField.setBackgroundColor(Color.rgb(39, 29, 57));
        trgInputControls.addView(trgInputField, new LinearLayout.LayoutParams(0, dp(42), 1f));
        trgInputSubmit = new TextView(this);
        trgInputSubmit.setText(" SEND ");
        trgInputSubmit.setGravity(Gravity.CENTER);
        trgInputSubmit.setTextColor(Color.WHITE);
        trgInputSubmit.setTextSize(13);
        trgInputSubmit.setTypeface(fixedUiFontBold);
        trgInputSubmit.setBackgroundColor(Color.rgb(103, 65, 165));
        trgInputSubmit.setPadding(dp(10), 0, dp(10), 0);
        trgInputControls.addView(trgInputSubmit, new LinearLayout.LayoutParams(dp(72), dp(42)));
        trgInputRow.addView(trgInputControls, new LinearLayout.LayoutParams(-1, dp(42)));
        trgInputSubmit.setOnClickListener(view -> {
            // The active request installs its own submit listener.
        });
        trgInputRow.setVisibility(View.GONE);
        outputScreen.addView(trgInputRow, new LinearLayout.LayoutParams(-1, dp(70)));
        root.addView(outputScreen, new LinearLayout.LayoutParams(-1, 0, 1));
        outputScreen.setVisibility(View.GONE);

        status = new TextView(this);
        status.setTypeface(fixedUiFontBold);
        status.setTextColor(Color.rgb(170, 154, 194));
        status.setTextSize(11);
        status.setPadding(dp(12), dp(4), dp(10), dp(4));
        status.setBackgroundColor(Color.rgb(27, 20, 41));
        status.setText("Ready  |  TRG C++ interpreter");
        root.addView(status, new LinearLayout.LayoutParams(-1, dp(24)));

        editor.setText(sourceText);
        editor.addTextChangedListener(new TextWatcher() {
            @Override
            public void beforeTextChanged(CharSequence value, int start, int count, int after) {
                textBeforeChange = value.toString();
            }

            @Override
            public void onTextChanged(CharSequence value, int start, int before, int count) {
                if (!applyingHistory && !formattingEditor && !textBeforeChange.equals(value.toString())) {
                    boolean wordEdit = false;
                    if (before == 0 && count > 0) {
                        String inserted = value.subSequence(start, start + count).toString();
                        wordEdit = !inserted.trim().isEmpty() && inserted.indexOf(' ') < 0
                                && inserted.indexOf('\n') < 0 && inserted.indexOf('\t') < 0;
                    } else if (count == 0 && before > 0) {
                        String removed = textBeforeChange.substring(start, Math.min(textBeforeChange.length(), start + before));
                        wordEdit = !removed.trim().isEmpty() && removed.indexOf(' ') < 0
                                && removed.indexOf('\n') < 0 && removed.indexOf('\t') < 0;
                    }
                    if (pendingUndoText != null && !wordEdit) commitPendingTextHistory(textBeforeChange);
                    if (wordEdit) {
                        if (pendingUndoText == null) {
                            pendingUndoText = textBeforeChange;
                            pendingUndoDocument = currentDocumentName;
                        }
                        if (pendingUndoCommit != null) historyHandler.removeCallbacks(pendingUndoCommit);
                        pendingUndoCommit = MainActivity.this::commitPendingTextHistory;
                        historyHandler.postDelayed(pendingUndoCommit, 650);
                    } else {
                        pushHistory(new TextHistoryEntry(currentDocumentName, textBeforeChange, value.toString()));
                    }
                }
                if (!formattingEditor && count == 1 && before == 0 &&
                        start < value.length() && value.charAt(start) == '(') {
                    Editable editable = editor.getText();
                    if (start + 1 >= editable.length() || editable.charAt(start + 1) != ')') {
                        formattingEditor = true;
                        editable.insert(start + 1, ")");
                        editor.setSelection(start + 1);
                        formattingEditor = false;
                    }
                    value = editor.getText();
                }
                sourceText = value.toString();
                openDocuments.put(currentDocumentName, sourceText);
                scheduleWorkspaceSave();
                editor.postOnAnimation(() -> {
                    try {
                        if (editor != null && !isFinishing()) updateLineNumbers(editor.getText());
                    } catch (RuntimeException exception) {
                        android.util.Log.e("TRGEditor", "Line-number refresh failed", exception);
                    }
                });
                if (value instanceof Editable) {
                    try {
                        applyEditorHighlighting((Editable) value);
                    } catch (RuntimeException exception) {
                        android.util.Log.e("TRGEditor", "Syntax highlighting failed", exception);
                    }
                }
                if (!formattingEditor) {
                    editor.post(() -> {
                        if (editor == null || isFinishing()) return;
                        try { updateAutocompleteSuggestions(); }
                        catch (RuntimeException exception) {
                            android.util.Log.e("TRGEditor", "Autocomplete refresh failed", exception);
                        }
                    });
                    editor.post(() -> {
                        if (editor == null || isFinishing()) return;
                        try { updateLiveDiagnostics(); }
                        catch (RuntimeException exception) {
                            android.util.Log.e("TRGEditor", "Live diagnostics failed", exception);
                        }
                    });
                }
            }

            @Override
            public void afterTextChanged(Editable value) {}
        });
        setContentView(root);
        status.setText("TRG Studio toolbar ready - 12 actions");
        editor.post(() -> updateLineNumbers(editor.getText()));
        applyEditorHighlighting(editor.getText());
        refreshFileTabs();
    }

    private void runSource() {
        cancelEverySchedules();
        if (editor != null) {
            sourceText = editor.getText().toString();
            openDocuments.put(currentDocumentName, sourceText);
        }
        String source = sourceText;
        // Keep every execution path synchronized with the exact current editor buffer.
        activePreviewSource = source;
        String immediateSyntaxError = findImmediateSyntaxError(source);
        if (!immediateSyntaxError.isEmpty()) {
            lastRunError = immediateSyntaxError;
            showingOutput = true;
            editorScreen.setVisibility(View.GONE);
            outputScreen.setVisibility(View.VISIBLE);
            output.setText(immediateSyntaxError + "\n");
            status.setText("Error detected before execution");
            return;
        }
        InputMethodManager keyboard = (InputMethodManager) getSystemService(INPUT_METHOD_SERVICE);
        if (keyboard != null && editor != null) {
            keyboard.hideSoftInputFromWindow(editor.getWindowToken(), 0);
        }
        showingOutput = true;
        editorScreen.setVisibility(View.GONE);
        outputScreen.setVisibility(View.VISIBLE);
        output.setText("Running...\n");
        status.setText("Running  |  " + currentDocumentName);
        // Breakpoints are stored by source-line number. Editing the file can
        // leave a breakpoint pointing at a now-empty line (for example line 37),
        // which otherwise pauses every run on a line with no executable code.
        String[] sourceLines = source.split("\n", -1);
        editorBreakpoints.removeIf(line ->
                line == null || line < 1 || line > sourceLines.length
                        || sourceLines[line - 1].trim().isEmpty()
                        || sourceLines[line - 1].trim().startsWith("//"));
        updateLineNumbers(source);
        StringBuilder configuredBreakpoints = new StringBuilder();
        for (Integer line : editorBreakpoints) {
            if (configuredBreakpoints.length() > 0) configuredBreakpoints.append(',');
            configuredBreakpoints.append(line);
        }
        nativeDebugConfigure(configuredBreakpoints.toString());
        debugDialogShown = false;
        debuggerUiHandler.removeCallbacks(debuggerPoll);
        debuggerUiHandler.post(debuggerPoll);
        executor.execute(() -> {
            String result = nativeRun(source);
            runOnUiThread(() -> {
                debuggerUiHandler.removeCallbacks(debuggerPoll);
                applyState(result);
                // Programs that import the UI library should open their rendered
                // canvas after execution, rather than leaving the user on the
                // console-only output screen. Keep ordinary console programs
                // on the existing output screen.
                if (sourceDeclaresUi(source)) {
                    showProgramPreviewDialog();
                }
            });
        });
    }

    private String findImmediateSyntaxError(String source) {
        int parentheses = 0;
        int line = 1;
        boolean inString = false;
        boolean escaped = false;
        for (int i = 0; i < source.length(); i++) {
            char ch = source.charAt(i);
            if (ch == '\n') line++;
            if (inString) {
                if (escaped) escaped = false;
                else if (ch == '\\') escaped = true;
                else if (ch == '"') inString = false;
                continue;
            }
            if (ch == '"') inString = true;
            else if (ch == '(') parentheses++;
            else if (ch == ')') {
                if (parentheses == 0) return "ERROR line " + line + ": unexpected closing parenthesis.";
                parentheses--;
            }
        }
        if (inString) return "ERROR: unclosed text string.";
        if (parentheses > 0) return "ERROR: " + parentheses + " opening parenthesis(es) are not closed.";
        return "";
    }

    private void cycleEditorTheme() {
        editorThemeIndex = (editorThemeIndex + 1) % 3;
        applyEditorTheme();
        status.setText("Editor theme: " + (editorThemeIndex == 0 ? "Dark" : editorThemeIndex == 1 ? "Light" : "Ocean"));
    }

    private void applyEditorTheme() {
        if (editor == null || lineNumbers == null) return;
        int editorBg = editorThemeIndex == 1 ? Color.rgb(250,248,253) : editorThemeIndex == 2 ? Color.rgb(7,22,30) : Color.rgb(16,12,27);
        int gutterBg = editorThemeIndex == 1 ? Color.rgb(235,230,243) : editorThemeIndex == 2 ? Color.rgb(13,35,45) : Color.rgb(25,18,39);
        int foreground = editorThemeIndex == 1 ? Color.rgb(45,37,57) : Color.rgb(240,234,251);
        editor.setBackgroundColor(Color.argb(150, Color.red(editorBg), Color.green(editorBg), Color.blue(editorBg)));
        editor.setTextColor(foreground);
        lineNumbers.setBackgroundColor(Color.argb(185, Color.red(gutterBg), Color.green(gutterBg), Color.blue(gutterBg)));
        lineNumbers.setTextColor(editorThemeIndex == 1 ? Color.rgb(94,76,119) : Color.rgb(150,132,180));
        if (editorScreen != null) editorScreen.setBackgroundColor(Color.TRANSPARENT);
    }

    private void toggleEditorBreakpoint() {
        if (editor == null) return;
        int cursor = Math.max(0, editor.getSelectionStart());
        int line = editor.getText().toString().substring(0, Math.min(cursor, editor.length())).split("\n", -1).length;
        if (!editorBreakpoints.add(line)) editorBreakpoints.remove(line);
        status.setText((editorBreakpoints.contains(line) ? "Breakpoint added" : "Breakpoint removed") + "  |  line " + line);
        updateLineNumbers(editor.getText());
    }

    private void updateLiveDiagnostics() {
        if (editor == null || status == null || showingOutput) return;
        String source = editor.getText().toString();
        ArrayList<String> warnings = new ArrayList<>();
        java.util.regex.Matcher declarations = java.util.regex.Pattern.compile(
                "(?im)^\\s*(?:var|word|num|toggle|color)\\s+([A-Za-z_][A-Za-z0-9_]*)").matcher(source);
        while (declarations.find()) {
            String name = declarations.group(1);
            java.util.regex.Matcher uses = java.util.regex.Pattern.compile(
                    "(?<![A-Za-z0-9_])" + java.util.regex.Pattern.quote(name)
                            + "(?![A-Za-z0-9_])").matcher(source);
            int count = 0;
            while (uses.find()) count++;
            if (count <= 1) warnings.add("Unused variable: " + name);
            if (warnings.size() >= 4) break;
        }
        int open = 0;
        boolean inString = false, escaped = false;
        for (int i = 0; i < source.length(); i++) {
            char ch = source.charAt(i);
            if (ch == '\n') {
                int lineStart = source.lastIndexOf('\n', Math.max(0, i - 1)) + 1;
                String line = source.substring(lineStart, i).trim();
                if (line.startsWith("//")) continue;
            }
            if (inString) {
                if (escaped) escaped = false;
                else if (ch == '\\') escaped = true;
                else if (ch == '"') inString = false;
                continue;
            }
            if (ch == '"') { inString = true; continue; }
            if (ch == '(') open++;
            else if (ch == ')' && open > 0) open--;
        }
        if (open > 0) warnings.add("Unfinished expression: " + open + " opening parenthesis(es) not closed");
        if (inString) warnings.add("Unclosed text string");
        if (warnings.isEmpty()) status.setText("Ready  |  " + currentDocumentName);
        else status.setText("⚠ " + warnings.size() + " warning(s)  |  " + warnings.get(0));
    }

    private boolean isAutocompleteEnabled() {
        return getPreferences(MODE_PRIVATE).getBoolean("editor_autocomplete_enabled", true);
    }

    private ArrayList<String> tokenizeAutocompleteLine(String line) {
        ArrayList<String> tokens = new ArrayList<>();
        StringBuilder token = new StringBuilder();
        char quote = 0;
        boolean escaping = false;
        for (int i = 0; i < line.length(); i++) {
            char ch = line.charAt(i);
            if (escaping) {
                token.append(ch);
                escaping = false;
            } else if (ch == '\\' && quote != 0) {
                token.append(ch);
                escaping = true;
            } else if (quote != 0) {
                token.append(ch);
                if (ch == quote) quote = 0;
            } else if (ch == '"' || ch == '\'') {
                token.append(ch);
                quote = ch;
            } else if (Character.isWhitespace(ch)) {
                if (token.length() > 0) {
                    tokens.add(token.toString());
                    token.setLength(0);
                }
            } else {
                token.append(ch);
            }
        }
        if (token.length() > 0) tokens.add(token.toString());
        return tokens;
    }

    private String readLanguageDictionary() {
        return loadDictionaryAsset();
    }

    private void loadEditorVocabularyFromAssets() {
        String guide = readLanguageDictionary();
        java.util.regex.Matcher vocabulary = java.util.regex.Pattern.compile(
                "(?s)## Current editor vocabulary\\s*(.*?)\\s*## Accuracy notes")
                .matcher(guide);
        if (vocabulary.find()) {
            // Only parse the dedicated backtick-wrapped token list. Do not
            // turn explanatory prose into autocomplete keywords.
            java.util.regex.Matcher tokenLine = java.util.regex.Pattern.compile(
                    "(?m)^`([^`\\r\\n]+)`\\s*$").matcher(vocabulary.group(1));
            while (tokenLine.find()) {
                for (String token : tokenLine.group(1).split("\\s*,\\s*")) {
                    String value = token.trim();
                    if (value.matches("[A-Za-z_][A-Za-z0-9_]*")) {
                        BASE_COMMANDS.add(value.toLowerCase(Locale.ROOT));
                    }
                }
            }
        }
        // Do not suggest deprecated spellings in new programs.
        BASE_COMMANDS.removeAll(Arrays.asList("var", "let", "set", "loop", "were"));
        LIBRARY_COMPLETIONS.clear();
        java.util.regex.Matcher libraries = java.util.regex.Pattern.compile(
                "(?m)^- add \\(([a-z0-9_-]+)\\)$").matcher(guide);
        while (libraries.find()) LIBRARY_COMPLETIONS.add("(" + libraries.group(1) + ")");
        LIBRARY_COMPLETIONS.add("(all)");
    }
    private boolean addEasyGrammarSuggestions(String command, ArrayList<String> tokens,
            boolean trailingSpace, String current, ArrayList<String> candidates) {
        String[] grammar = null;
        if (command.equals("play")) {
            grammar = new String[]{"button", "bottom", "middle", "click", "=", "show", "game"};
        } else if (command.equals("shop")) {
            grammar = new String[]{"button", "middle", "left", "click", "=", "show", "shop"};
        } else if (command.equals("game")) {
            grammar = new String[]{"=", "show", "player", "launch", "where", "player", "drag"};
        } else if (command.equals("player")) {
            grammar = new String[]{"bounce", "off", "wall"};
        } else if (command.equals("wall")) {
            grammar = new String[]{"=", "edges"};
        } else {
            return false;
        }
        if (tokens.size() == 1 && !trailingSpace) return false;
        int expectedIndex = trailingSpace ? tokens.size() - 1 : tokens.size() - 2;
        if (expectedIndex < 0 || expectedIndex >= grammar.length) return true;
        String expected = grammar[expectedIndex];
        String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
        if (expected.toLowerCase(Locale.ROOT).startsWith(prefix)
                && !expected.equalsIgnoreCase(prefix)) candidates.add(expected);
        return true;
    }

    private ArrayList<String> getAutocompleteCandidates(String source, int cursor) {
        ArrayList<String> candidates = new ArrayList<>();
        int safeCursor = Math.max(0, Math.min(cursor, source.length()));
        int lineStart = source.lastIndexOf('\n', Math.max(0, safeCursor - 1)) + 1;
        String line = source.substring(lineStart, safeCursor);
        if (line.trim().isEmpty()) {
            candidates.addAll(BASE_COMMANDS);
            java.util.Collections.sort(candidates);
            return candidates;
        }

        boolean trailingSpace = Character.isWhitespace(line.charAt(line.length() - 1));
        ArrayList<String> tokens = tokenizeAutocompleteLine(line);
        if (tokens.isEmpty()) return candidates;
        String command = tokens.get(0).toLowerCase(Locale.ROOT);
        String current = trailingSpace ? "" : tokens.get(tokens.size() - 1);
        boolean currentIsQuoted = current.startsWith("\"") || current.startsWith("'");

        if (!currentIsQuoted && addEasyGrammarSuggestions(command, tokens, trailingSpace, current, candidates)) return candidates;

        // Assignment expressions can reference any variable declared above.
        // This also supports completion after a comma in a multi-assignment RHS.
        int assignmentEquals = line.indexOf('=');
        if (assignmentEquals >= 0 && !currentIsQuoted) {
            String prefix = current.toLowerCase(Locale.ROOT);
            java.util.regex.Pattern declaration = java.util.regex.Pattern.compile(
                    "^\\s*(?:num|word|toggle|color|list|dictionary|queue|stack|code|art)\\s+([A-Za-z_][A-Za-z0-9_]*)",
                    java.util.regex.Pattern.CASE_INSENSITIVE);
            HashSet<String> declaredVariables = new HashSet<>();
            for (String sourceLine : source.split("\\n")) {
                java.util.regex.Matcher matcher = declaration.matcher(sourceLine);
                if (matcher.find()) declaredVariables.add(matcher.group(1));
            }
            for (String variable : declaredVariables) {
                if (variable.toLowerCase(Locale.ROOT).startsWith(prefix)
                        && !variable.equalsIgnoreCase(current)) candidates.add(variable);
            }
            java.util.Collections.sort(candidates);
            if (!candidates.isEmpty()) return candidates;
        }

        if (tokens.size() == 1 && !trailingSpace) {
            String prefix = current.toLowerCase(Locale.ROOT);
            for (String item : BASE_COMMANDS) {
                if (item.toLowerCase(Locale.ROOT).startsWith(prefix)
                        && !item.equalsIgnoreCase(prefix)) candidates.add(item);
            }
            if (!prefix.isEmpty()) {
                for (String item : CONTROL_IDENTIFIERS) {
                    if (item.toLowerCase(Locale.ROOT).startsWith(prefix)
                            && !item.equalsIgnoreCase(prefix)) candidates.add(item);
                }
            }
            java.util.Collections.sort(candidates);
            return candidates;
        }

        if (command.equals("take") || command.equals("peek")) {
            String expected = command.equals("take") ? "from" : "at";
            if (tokens.size() == 1 || (tokens.size() == 2 && !trailingSpace)) {
                String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                if (expected.startsWith(prefix) && !expected.equals(prefix)) candidates.add(expected);
                return candidates;
            }
            if (tokens.size() == 2 && trailingSpace) {
                java.util.regex.Pattern declaration = java.util.regex.Pattern.compile(
                        "^\\s*(?:list|queue|stack)\\s+([A-Za-z_][A-Za-z0-9_]*)",
                        java.util.regex.Pattern.CASE_INSENSITIVE);
                for (String sourceLine : source.split("\\n")) {
                    java.util.regex.Matcher matcher = declaration.matcher(sourceLine);
                    if (matcher.find()) candidates.add(matcher.group(1));
                }
                java.util.Collections.sort(candidates);
                return candidates;
            }
            if (tokens.size() == 3 && trailingSpace) {
                candidates.add("into");
                return candidates;
            }
            if (tokens.size() == 4 && !trailingSpace) {
                String prefix = current.toLowerCase(Locale.ROOT);
                if ("into".startsWith(prefix) && !"into".equals(prefix)) candidates.add("into");
                return candidates;
            }
        }

        if (command.equals("add")) {
            if (tokens.size() >= 2 && !tokens.get(1).startsWith("(")) {
                if (tokens.size() == 2) {
                    String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                    if ("to".startsWith(prefix) && !"to".equals(prefix)) candidates.add("to");
                } else if (tokens.size() >= 3) {
                    if (tokens.get(2).equalsIgnoreCase("to")) {
                        String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                        java.util.regex.Pattern declaration = java.util.regex.Pattern.compile(
                                "^\\s*(?:list|queue|stack)\\s+([A-Za-z_][A-Za-z0-9_]*)",
                                java.util.regex.Pattern.CASE_INSENSITIVE);
                        for (String sourceLine : source.split("\\n")) {
                            java.util.regex.Matcher matcher = declaration.matcher(sourceLine);
                            if (matcher.find() && matcher.group(1).toLowerCase(Locale.ROOT).startsWith(prefix))
                                candidates.add(matcher.group(1));
                        }
                        java.util.Collections.sort(candidates);
                    } else {
                        String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                        if ("to".startsWith(prefix) && !"to".equals(prefix)) candidates.add("to");
                    }
                }
                return candidates;
            }
            ArrayList<String> libraries = new ArrayList<>(LIBRARY_COMPLETIONS);
            java.util.Collections.sort(libraries);
            if (!trailingSpace && current.startsWith("(")) {
                for (String item : libraries)
                    if (item.startsWith(current.toLowerCase(Locale.ROOT))) candidates.add(item);
            } else if (trailingSpace) {
                candidates.addAll(libraries);
            }
            return candidates;
        }

        if (command.equals("read") || command.equals("write")) {
            if ((tokens.size() == 2 && trailingSpace) || (tokens.size() == 3 && !trailingSpace)) {
                String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                String[] types = {"u8", "u16", "u32", "u64", "i8", "i16", "i32", "i64", "f32", "f64"};
                for (String type : types)
                    if (type.startsWith(prefix) && !type.equals(prefix)) candidates.add(type);
                return candidates;
            }
        }

        if (command.equals("if") || command.equals("while") || command.equals("choose")) {
            String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
            for (String item : CONTROL_IDENTIFIERS) {
                if (item.toLowerCase(Locale.ROOT).startsWith(prefix)
                        && !item.equalsIgnoreCase(prefix)) candidates.add(item);
            }
            if (!candidates.isEmpty()) {
                java.util.Collections.sort(candidates);
                return candidates;
            }
        }

        if (command.equals("squishy") && tokens.size() >= 2 &&
                ((tokens.size() == 2 && trailingSpace) || tokens.size() >= 3)) {
            String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
            for (String value : new String[]{"true", "false"}) {
                if (value.startsWith(prefix) && !value.equals(prefix)) candidates.add(value);
            }
            return candidates;
        }
        if (command.equals("crypto")) {
            String[] operations = {"sha256", "hmac_sha256", "password_hash",
                    "password_verify", "random_bytes"};
            String prefix = tokens.size() <= 2 && !trailingSpace
                    ? current.toLowerCase(Locale.ROOT) : "";
            if (tokens.size() <= 1 || (tokens.size() == 2 && !trailingSpace)) {
                for (String operation : operations)
                    if (operation.startsWith(prefix) && !operation.equals(prefix)) candidates.add(operation);
                return candidates;
            }
        }

        if (command.equals("encrypt") || command.equals("decrypt")) {
            String[] subcommands = command.equals("encrypt")
                    ? new String[]{"key", "file"} : new String[]{"file"};
            if (tokens.size() == 1 || (tokens.size() == 2 && !trailingSpace)) {
                String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                for (String value : subcommands)
                    if (value.startsWith(prefix) && !value.equals(prefix)) candidates.add(value);
                return candidates;
            }
        }
        if (command.equals("aim")) {
            String[] grammar = {"from", "x", "y", "to", "pointer"};
            int position = trailingSpace ? tokens.size() : tokens.size() - 1;
            if (position < grammar.length) {
                String expected = grammar[position];
                String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                if (expected.startsWith(prefix) && !expected.equals(prefix)) candidates.add(expected);
                return candidates;
            }
        }
        if (command.equals("art")) {
            boolean canonicalCreate = tokens.size() >= 3 && tokens.get(2).equals("=");
            boolean typingCreate = canonicalCreate && tokens.size() == 4 && !trailingSpace;
            boolean choosingCreate = canonicalCreate && tokens.size() == 3;
            boolean choosingShape = canonicalCreate && tokens.size() == 4 && trailingSpace;
            boolean expectingShape = canonicalCreate
                    ? (typingCreate || choosingCreate || choosingShape)
                    : (tokens.size() <= 2 || (tokens.size() == 3 && !trailingSpace));
            if (expectingShape) {
                String[] grammar = (typingCreate || choosingCreate)
                        ? new String[]{"create"}
                        : new String[]{"line", "square", "circle", "triangle", "pentagon", "hexagon", "star", "rocket"};
                String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                for (String shape : grammar)
                    if (shape.startsWith(prefix) && !shape.equals(prefix)) candidates.add(shape);
                return candidates;
            }
            String[] artProperties = {"x", "y", "w", "h", "color", "rotation", "opacity",
                    "radius", "z", "grid", "grid_color", "gradient", "gradient_angle",
                    "shadow", "shadow_blur", "shadow_x", "shadow_y", "glow"};
            String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
            for (String property : artProperties)
                if (property.startsWith(prefix) && !property.equals(prefix)) candidates.add(property);
            java.util.Collections.sort(candidates);
            return candidates;
        }

        if (command.equals("physics") && tokens.size() >= 1) {
            String[] subcommands = {"body", "solid", "trigger", "velocity", "gravity", "drag",
                    "bounce", "position", "drag_launch", "joint", "rope", "spring", "constraint_remove",
                    "reset", "freeze", "unfreeze", "remove", "step"};
            if (tokens.size() == 1 || (tokens.size() == 2 && !trailingSpace)) {
                String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                for (String value : subcommands) {
                    if (value.startsWith(prefix) && !value.equals(prefix)) candidates.add(value);
                }
                return candidates;
            }
        }

        String[] allowed = null;
        int firstProperty = 1;
        if (command.equals("button")) {
            allowed = new String[]{"style", "name", "label", "noclip", "color", "text_color",
                    "gradient", "shadow", "gradient_angle", "shadow_blur", "shadow_x",
                    "shadow_y", "font", "bold", "text_size", "opacity", "edges", "radius",
                    "x", "y", "w", "h", "z"};
        } else if (command.equals("block") || command.equals("background")) {
            allowed = new String[]{"name", "label", "noclip", "color", "opacity", "edges",
                    "shape", "glow", "grid", "grid_color", "gradient", "gradient_angle",
                    "shadow", "shadow_blur", "shadow_x", "shadow_y", "radius", "z", "x", "y", "h", "w"};
        } else if (command.equals("text")) {
            allowed = new String[]{"name", "x", "y", "size", "z", "color", "font", "align",
                    "bold", "opacity"};
            // text NAME VALUE [properties], or text name NAME VALUE [properties].
            if (tokens.size() >= 2 && tokens.get(1).equalsIgnoreCase("name")) {
                firstProperty = 4;
            } else if (tokens.size() >= 2 && isAutocompleteTextProperty(tokens.get(1))) {
                firstProperty = 1;
            } else if (tokens.size() >= 3 && !isAutocompleteTextProperty(tokens.get(2))) {
                firstProperty = 3;
            } else {
                firstProperty = 2;
            }
        } else if (command.equals("input")) {
            allowed = new String[]{"name", "label", "placeholder", "value", "text", "background",
                    "w", "h", "noclip", "x", "y", "size", "z", "color", "font", "align",
                    "bold", "opacity"};
        } else if (command.equals("image") || command.equals("sprite")) {
            allowed = new String[]{"x", "y", "w", "h", "opacity", "noclip", "z"};
            // image [NAME] FILE [properties]
            firstProperty = tokens.size() >= 3 && !isAutocompleteImageProperty(tokens.get(2)) ? 3 : 2;
        } else if (command.equals("gif")) {
            allowed = new String[]{"x", "y", "h", "w", "z"};
        } else if (command.equals("joystick")) {
            allowed = new String[]{"x", "y", "size", "radius", "color", "thumb", "z"};
            firstProperty = tokens.size() >= 2 && !isAutocompleteJoystickProperty(tokens.get(1)) ? 2 : 1;
        } else if (command.equals("controls")) {
            allowed = new String[]{"deadzone"};
        }
        if (allowed == null) return candidates;

        int completedEnd = trailingSpace ? tokens.size() : tokens.size() - 1;
        HashSet<String> used = new HashSet<>();
        String activeProperty = "";
        boolean expectingValue = false;
        boolean expectingGlowIntensity = false;
        int index = firstProperty;
        while (index < completedEnd) {
            String key = tokens.get(index).toLowerCase(Locale.ROOT);
            boolean recognized = false;
            for (String item : allowed) {
                if (item.equalsIgnoreCase(key)) { recognized = true; break; }
            }
            if (!recognized) return candidates;
            activeProperty = key;
            if (index + 1 >= completedEnd) {
                expectingValue = true;
                break;
            }
            used.add(key);
            index += 2;
            if (command.equals("block") && key.equals("glow")) {
                if (index >= completedEnd) {
                    expectingGlowIntensity = true;
                    break;
                }
                try {
                    Double.parseDouble(tokens.get(index));
                    index++;
                } catch (NumberFormatException ignored) {
                    expectingGlowIntensity = true;
                    break;
                }
            }
        }

        if (expectingValue || expectingGlowIntensity) {
            if (expectingGlowIntensity || currentIsQuoted) return candidates;
            String[] values = null;
            String key = activeProperty;
            if (key.equals("font")) values = new String[]{"sans", "serif", "mono"};
            else if (key.equals("bold") || key.equals("noclip"))
                values = new String[]{"true", "false"};
            else if (key.equals("align"))
                values = new String[]{"left", "center", "right"};
            else if (key.equals("edges"))
                values = new String[]{"rounded", "round", "square"};
            else if (key.equals("shape"))
                values = new String[]{"square", "circle", "triangle", "pentagon", "hexagon", "star"};
            else if (command.equals("squishy"))
                values = new String[]{"true", "false"};
            if (values != null) {
                String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
                for (String value : values) {
                    if (value.startsWith(prefix) && !value.equals(prefix)) candidates.add(value);
                }
            }
            return candidates;
        }

        String prefix = trailingSpace ? "" : current.toLowerCase(Locale.ROOT);
        HashSet<String> usedNormalized = new HashSet<>();
        for (String key : used) usedNormalized.add(key.toLowerCase(Locale.ROOT));
        for (String property : allowed) {
            if (!usedNormalized.contains(property.toLowerCase(Locale.ROOT))
                    && property.toLowerCase(Locale.ROOT).startsWith(prefix)
                    && !property.equalsIgnoreCase(prefix)) candidates.add(property);
        }
        java.util.Collections.sort(candidates);
        return candidates;
    }

    private boolean isAutocompleteTextProperty(String token) {
        String key = token.toLowerCase(Locale.ROOT);
        return key.equals("name") || key.equals("x") || key.equals("y") || key.equals("size")
                || key.equals("z") || key.equals("color") || key.equals("font")
                || key.equals("align") || key.equals("bold") || key.equals("opacity");
    }

    private boolean isAutocompleteImageProperty(String token) {
        String key = token.toLowerCase(Locale.ROOT);
        return key.equals("x") || key.equals("y") || key.equals("w") || key.equals("h")
                || key.equals("opacity") || key.equals("noclip") || key.equals("z");
    }

    private boolean isAutocompleteJoystickProperty(String token) {
        String key = token.toLowerCase(Locale.ROOT);
        return key.equals("x") || key.equals("y") || key.equals("size")
                || key.equals("radius") || key.equals("color") || key.equals("thumb")
                || key.equals("z");
    }

    private void updateAutocompleteSuggestions() {
        if (editor == null || isFinishing() || !isAutocompleteEnabled()) {
            if (completionPopup != null) completionPopup.dismiss();
            return;
        }
        int cursor = Math.max(0, editor.getSelectionStart());
        if (cursor < 0 || cursor > editor.length()) return;
        String source = editor.getText().toString();
        ArrayList<String> matches = getAutocompleteCandidates(source, cursor);
        if (matches.isEmpty()) {
            if (completionPopup != null) completionPopup.dismiss();
            return;
        }
        android.widget.ListView list = new android.widget.ListView(this);
        list.setDivider(new android.graphics.drawable.ColorDrawable(
                editorThemeIndex == 1 ? Color.rgb(210, 202, 222) : Color.rgb(65, 51, 84)));
        list.setDividerHeight(dp(1));
        list.setBackgroundColor(editorThemeIndex == 1 ? Color.rgb(248,246,252) : Color.rgb(39,30,55));
        list.setAdapter(new ArrayAdapter<String>(this, android.R.layout.simple_list_item_1, matches) {
            @Override
            public View getView(int position, View convertView, android.view.ViewGroup parent) {
                TextView item = (TextView) (convertView instanceof TextView
                        ? convertView : super.getView(position, convertView, parent));
                item.setText(matches.get(position));
                item.setTextColor(editorThemeIndex == 1 ? Color.rgb(35, 28, 48) : Color.WHITE);
                item.setTextSize(12);
                item.setTypeface(fixedUiFontBold);
                item.setPadding(dp(9), dp(4), dp(8), dp(4));
                item.setMinHeight(dp(30));
                item.setGravity(Gravity.CENTER_VERTICAL);
                return item;
            }
        });
        list.setOnItemClickListener((parent, view, position, id) -> {
            int current = Math.max(0, editor.getSelectionStart());
            Editable editable = editor.getText();
            int tokenStart = current;
            // Completion tokens may contain punctuation, e.g. the library form "(u".
            // Replace the whole current whitespace-delimited token, not just letters.
            while (tokenStart > 0 && !Character.isWhitespace(editable.charAt(tokenStart - 1))
                    && editable.charAt(tokenStart - 1) != '\n'
                    && editable.charAt(tokenStart - 1) != '\r') tokenStart--;
            String selected = matches.get(position);
            editable.replace(tokenStart, current, selected);
            int nextCursor = tokenStart + selected.length();
            if (nextCursor >= editable.length()
                    || !Character.isWhitespace(editable.charAt(nextCursor))) {
                editable.insert(nextCursor, " ");
                nextCursor++;
            }
            editor.setSelection(nextCursor);
            if (completionPopup != null) completionPopup.dismiss();
            editor.post(this::updateAutocompleteSuggestions);
        });
        if (completionPopup != null) completionPopup.dismiss();
        android.view.View decor = getWindow().getDecorView();
        android.graphics.Rect visibleFrame = new android.graphics.Rect();
        decor.getWindowVisibleDisplayFrame(visibleFrame);
        // Some Android builds report a stale visible display frame while the
        // IME is animating. Use the actual IME inset as an additional hard limit.
        if (android.os.Build.VERSION.SDK_INT >= 30) {
            android.view.WindowInsets rootInsets = decor.getRootWindowInsets();
            if (rootInsets != null && rootInsets.isVisible(android.view.WindowInsets.Type.ime())) {
                int imeBottom = rootInsets.getInsets(android.view.WindowInsets.Type.ime()).bottom;
                int[] decorScreenLocation = new int[2];
                decor.getLocationOnScreen(decorScreenLocation);
                int imeTop = decorScreenLocation[1] + decor.getHeight() - imeBottom;
                visibleFrame.bottom = Math.min(visibleFrame.bottom, imeTop);
            }
        }
        // Re-check the existing popup whenever Android relays out the window.
        // This catches the keyboard opening after suggestions were already shown.
        if (!autocompleteLayoutWatcherInstalled) {
            decor.getViewTreeObserver().addOnGlobalLayoutListener(() -> {
                android.widget.PopupWindow popup = completionPopup;
                if (popup == null || !popup.isShowing()) return;
                android.graphics.Rect currentVisible = new android.graphics.Rect();
                decor.getWindowVisibleDisplayFrame(currentVisible);
                if (android.os.Build.VERSION.SDK_INT >= 30) {
                    android.view.WindowInsets insets = decor.getRootWindowInsets();
                    if (insets != null && insets.isVisible(android.view.WindowInsets.Type.ime())) {
                        int imeBottom = insets.getInsets(android.view.WindowInsets.Type.ime()).bottom;
                        int[] screenLocation = new int[2];
                        decor.getLocationOnScreen(screenLocation);
                        currentVisible.bottom = Math.min(currentVisible.bottom,
                                screenLocation[1] + decor.getHeight() - imeBottom);
                    }
                }
                View popupContent = popup.getContentView();
                int[] popupLocation = new int[2];
                popupContent.getLocationOnScreen(popupLocation);
                int popupBottom = popupLocation[1] + popup.getHeight();
                if (popupLocation[1] < currentVisible.top
                        || popupBottom > currentVisible.bottom - dp(2)) {
                    popup.dismiss();
                    if (completionPopup == popup) completionPopup = null;
                }
            });
            autocompleteLayoutWatcherInstalled = true;
        }
        // Anchor suggestions to the caret and constrain them strictly to the
        // currently visible window area, including the live soft-keyboard inset.
        android.text.Layout textLayout = editor.getLayout();
        int[] editorLocation = new int[2];
        int[] decorLocation = new int[2];
        editor.getLocationOnScreen(editorLocation);
        decor.getLocationOnScreen(decorLocation);
        int line = textLayout == null ? 0
                : textLayout.getLineForOffset(Math.min(cursor, editor.length()));
        float caretX = textLayout == null ? editor.getCompoundPaddingLeft()
                : textLayout.getPrimaryHorizontal(Math.min(cursor, editor.length()));
        int caretBottom = textLayout == null ? editor.getCompoundPaddingTop() + editor.getLineHeight()
                : textLayout.getLineBottom(line) + editor.getCompoundPaddingTop();
        int caretScreenX = editorLocation[0] + editor.getCompoundPaddingLeft()
                + Math.round(caretX) - editor.getScrollX();
        int caretScreenY = editorLocation[1] + caretBottom - editor.getScrollY();

        // Use the full keyboard-safe visible window for placement. The EditText
        // can measure only its content height, so clipping to editor.getHeight()
        // can leave no room and hide every suggestion.
        int margin = dp(5);
        int rowHeight = dp(30);
        int visibleRows = Math.min(3, matches.size());
        int desiredHeight = Math.min(dp(96), dp(visibleRows * 30));
        int belowY = caretScreenY + dp(3);
        int spaceBelow = Math.max(0, visibleFrame.bottom - margin - belowY);
        int spaceAbove = Math.max(0, caretScreenY - dp(4) - visibleFrame.top - margin);
        boolean placeBelow = spaceBelow >= rowHeight
                && (spaceBelow >= desiredHeight || spaceBelow >= spaceAbove);
        int availableSpace = placeBelow ? spaceBelow : spaceAbove;
        if (availableSpace < rowHeight) {
            // Dismiss any previously displayed popup before clearing the
            // reference. Otherwise an old popup can remain over the keyboard.
            if (completionPopup != null) completionPopup.dismiss();
            completionPopup = null;
            return;
        }
        int popupHeight = Math.min(desiredHeight, availableSpace);
        int popupWidth = Math.max(dp(1), Math.min(dp(190), visibleFrame.width() - dp(10)));
        int popupScreenX = Math.max(visibleFrame.left + margin,
                Math.min(caretScreenX, visibleFrame.right - popupWidth - margin));
        int popupScreenY = placeBelow ? belowY : caretScreenY - dp(4) - popupHeight;

        completionPopup = new android.widget.PopupWindow(list, popupWidth, popupHeight, true);
        completionPopup.setBackgroundDrawable(new android.graphics.drawable.ColorDrawable(
                editorThemeIndex == 1 ? Color.WHITE : Color.rgb(39,30,55)));
        completionPopup.setOutsideTouchable(true);
        completionPopup.setFocusable(false);
        completionPopup.setClippingEnabled(true);
        completionPopup.setInputMethodMode(android.widget.PopupWindow.INPUT_METHOD_NOT_NEEDED);
        completionPopup.showAtLocation(decor, Gravity.TOP | Gravity.LEFT,
                popupScreenX - decorLocation[0], popupScreenY - decorLocation[1]);
    }

    public void onTrgStudioAction(String action) {
        if (action != null && action.regionMatches(true, 0, "android:", 0, 8)) {
            runOnUiThread(() -> handleAndroidAction(action.substring(8)));
            return;
        }
        runOnUiThread(() -> {
            String normalized = action == null ? "" : action.toLowerCase(Locale.ROOT);
            if (studioMenuDialog != null && !normalized.equals("menu")) {
                closeStudioMenu(() -> dispatchStudioAction(normalized));
            } else {
                dispatchStudioAction(normalized);
            }
        });
    }

    private void dispatchStudioAction(String action) {
        switch (action) {
            case "menu":
                showStudioMenu();
                break;
            case "run":
                runSource();
                break;
            case "vm_compile":
                runBytecode(false);
                break;
            case "vm_run":
                runBytecode(true);
                break;
            case "code":
                showCodeScreen();
                break;
            case "example":
                currentDocumentName = "Example.trg";
                sourceText = exampleSource;
                openDocuments.put(currentDocumentName, sourceText);
                if (editor != null) {
                    editor.setText(sourceText);
                    editor.setSelection(0);
                    refreshFileTabs();
                }
                showCodeScreen();
                status.setText("Example loaded  |  Example.trg");
                break;
            case "import":
                openDocument();
                break;
            case "export":
                createDocument(currentDocumentName, REQUEST_EXPORT);
                break;
            case "package":
                createDocument("program.trgpack", REQUEST_PACKAGE);
                break;
            case "preview":
                if (programPreviewDialog == null) showProgramPreview();
                break;
            case "dictionary":
                showCommandDictionary();
                break;
            case "settings":
                showEditorSettings();
                break;
            case "workspace_settings":
                showEditorSettings();
                break;
            case "debug":
                showErrorExplanation();
                break;
            case "new":
                createNewDocument();
                break;
            case "undo":
                undoEditorAction();
                break;
            case "redo":
                redoEditorAction();
                break;
            case "open":
                openDocument();
                break;
            case "save":
                if (externalDocumentUri != null
                        && new File(currentDocumentName).getName().equals(getDocumentName(externalDocumentUri))) {
                    saveSource(externalDocumentUri);
                } else {
                    createDocument(currentDocumentName, REQUEST_EXPORT);
                }
                break;
            case "project":
                showProjectFolders();
                break;
            case "git":
                showGitWorkspace();
                break;
            case "delete":
                showProjectDeletePicker();
                break;
            case "organize":
                autoOrganizeSource();
                break;
            case "theme":
                cycleEditorTheme();
                break;
            case "breakpoint":
                toggleEditorBreakpoint();
                break;
            case "closemenu":
                break;
            default:
                if (action.regionMatches(true, 0, "media:", 0, 6)) displayTrgMedia(action);
                else if (action.regionMatches(true, 0, "wasm:", 0, 5)) displayWebAssembly(action.substring(5));
                else if (action.regionMatches(true, 0, "webpage:", 0, 8)) displayWebPage(action.substring(8));
                else showError("Unknown TRG Studio action", new IllegalArgumentException(action));
                break;
        }
    }

    private void runBytecode(boolean execute) {
        final String source = editor != null ? editor.getText().toString() : sourceText;
        if (editor != null) {
            sourceText = source;
            openDocuments.put(currentDocumentName, source);
        }
        final File sourceFile = new File(getCacheDir(), "trgvm-current.trg");
        final File bytecodeFile = new File(getCacheDir(), "trgvm-current.trgb");
        status.setText(execute ? "Compiling and running bytecode..." : "Compiling bytecode...");
        executor.execute(() -> {
            String result;
            try {
                try (OutputStream stream = new FileOutputStream(sourceFile)) {
                    stream.write(source.getBytes(StandardCharsets.UTF_8));
                }
                result = nativeCompileBytecode(sourceFile.getAbsolutePath(), bytecodeFile.getAbsolutePath());
                if (execute && result.startsWith("Compiled TRG bytecode:")) {
                    result += "\n\n" + nativeRunBytecode(bytecodeFile.getAbsolutePath());
                }
            } catch (Exception error) {
                result = "TRGVM error: " + error.getMessage();
            }
            final String displayed = result;
            runOnUiThread(() -> {
                cancelEverySchedules();
                showingOutput = true;
                editorScreen.setVisibility(View.GONE);
                outputScreen.setVisibility(View.VISIBLE);
                output.setText(displayed);
                status.setText(execute ? "TRGVM bytecode run  |  " + currentDocumentName
                        : "TRGVM bytecode compiled  |  " + currentDocumentName);
            });
        });
    }

    private void loadStudioChrome() {
        if (studioChromeLoaded || studioChromeTopView == null
                || studioChromeActionView == null) return;
        studioChromeTopView.removeAllViews();
        studioChromeActionView.removeAllViews();

        final String[] primaryNames = {"menu", "run"};
        final String[] primaryLabels = {"MENU", "RUN"};
        for (int i = 0; i < primaryNames.length; i++) {
            final String action = primaryNames[i];
            TextView control = settingsButton(primaryLabels[i], "run".equals(action));
            control.setSingleLine(true);
            control.setIncludeFontPadding(false);
            control.setTextSize(22);
            control.setTypeface(android.graphics.Typeface.DEFAULT,
                    android.graphics.Typeface.BOLD);
            control.setGravity(Gravity.CENTER);
            control.setMinWidth(0);
            control.setMinHeight(dp(44));
            control.setPadding(dp(8), dp(5), dp(8), dp(5));
            android.graphics.drawable.GradientDrawable tile =
                    new android.graphics.drawable.GradientDrawable();
            tile.setColor("run".equals(action)
                    ? Color.rgb(105, 69, 174) : Color.rgb(48, 34, 68));
            tile.setCornerRadius(dp(2));
            control.setBackground(tile);
            control.setClickable(true);
            control.setFocusable(true);
            control.setContentDescription(primaryLabels[i]);
            if (Build.VERSION.SDK_INT >= 23) {
                control.setForeground(new android.graphics.drawable.RippleDrawable(
                        android.content.res.ColorStateList.valueOf(
                                Color.argb(42, 220, 195, 255)), null, null));
            }
            control.setOnClickListener(view -> onTrgStudioAction(action));
            LinearLayout.LayoutParams params =
                    new LinearLayout.LayoutParams(0, -1, 1f);
            params.setMargins(dp(4), dp(1), dp(4), dp(1));
            studioChromeTopView.addView(control, params);
        }

        final boolean workspaceEnabled = getPreferences(MODE_PRIVATE).getBoolean("workspace_mode_enabled", false);
        final String[] actionNames = workspaceEnabled
                ? new String[] {"new", "open", "save", "project", "git", "organize"}
                : new String[] {"new", "open", "save", "project", "organize"};
        final String[] actionLabels = workspaceEnabled
                ? new String[] {"NEW", "OPEN", "SAVE", "PROJECT", "GIT", "ORGANIZE"}
                : new String[] {"NEW", "OPEN", "SAVE", "PROJECT", "ORGANIZE"};
        for (int i = 0; i < actionNames.length; i++) {
            final String action = actionNames[i];
            TextView control = settingsButton(actionLabels[i], false);
            control.setSingleLine(false);
            control.setMaxLines(2);
            control.setIncludeFontPadding(false);
            control.setTextSize(13);
            control.setTypeface(android.graphics.Typeface.DEFAULT,
                    android.graphics.Typeface.BOLD);
            control.setGravity(Gravity.CENTER);
            control.setMinWidth(0);
            control.setMinHeight(dp(38));
            control.setPadding(dp(3), dp(4), dp(3), dp(4));
            android.graphics.drawable.GradientDrawable tile =
                    new android.graphics.drawable.GradientDrawable();
            tile.setColor(Color.rgb(34, 25, 49));
            tile.setCornerRadius(dp(2));
            control.setBackground(tile);
            control.setClickable(true);
            control.setFocusable(true);
            control.setContentDescription(actionLabels[i]);
            if (Build.VERSION.SDK_INT >= 23) {
                control.setForeground(new android.graphics.drawable.RippleDrawable(
                        android.content.res.ColorStateList.valueOf(
                                Color.argb(42, 220, 195, 255)), null, null));
            }
            control.setOnClickListener(view -> onTrgStudioAction(action));
            LinearLayout.LayoutParams params =
                    new LinearLayout.LayoutParams(0, -1, 1f);
            params.setMargins(dp(3), dp(1), dp(3), dp(1));
            studioChromeActionView.addView(control, params);
        }

        studioChromeLoaded = true;
        studioChromeLoadPending = false;
        studioChromeTopScroller.setVisibility(View.VISIBLE);
        studioChromeActionScroller.setVisibility(View.VISIBLE);
        status.setText("Ready  |  TRG Studio toolbar loaded");
    }

    private void scheduleStudioChromeRetry() {
        if (studioChromeLoaded || studioChromeLoadPending || studioChromeLoadAttempts >= 5
                || isFinishing() || isDestroyed()) return;
        long delay = Math.min(1500L, 250L * (studioChromeLoadAttempts + 1));
        new Handler(Looper.getMainLooper()).postDelayed(this::loadStudioChrome, delay);
    }

    private JSONObject buildStudioChromeRowState(JSONObject source, boolean primary)
            throws JSONException {
        JSONObject row = new JSONObject(source.toString());
        JSONArray sourceButtons = source.optJSONArray("buttons");
        JSONArray buttons = new JSONArray();
        JSONArray order = new JSONArray();
        java.util.HashSet<String> includedNames = new java.util.HashSet<>();
        if (sourceButtons != null) {
            for (int i = 0; i < sourceButtons.length(); i++) {
                JSONObject sourceButton = sourceButtons.optJSONObject(i);
                if (sourceButton == null) continue;
                String name = sourceButton.optString("name", "");
                if (name.isEmpty() || !includedNames.add(name)) continue;
                boolean isPrimary = "menu".equals(name) || "run".equals(name);
                if (isPrimary != primary) continue;
                JSONObject button = new JSONObject(sourceButton.toString());
                button.put("y", 0);
                button.put("h", 100);
                buttons.put(button);
                order.put(name);
            }
        }
        row.put("buttons", buttons);
        row.put("button_order", order);
        row.put("blocks", new JSONArray());
        row.put("texts", new JSONArray());
        row.put("sprites", new JSONArray());
        row.put("particles", new JSONArray());
        row.put("joysticks", new JSONArray());
        row.put("models", new JSONArray());
        row.put("pixel_buffers", new JSONArray());
        row.put("groups", new JSONArray());
        row.put("animations", new JSONArray());
        row.put("every", new JSONArray());
        return row;
    }

    private void showStudioMenu() {
        showStudioMenu(preview);
    }

    private void showStudioMenu(View anchor) {
        // The menu is core editor navigation. Render it directly with native
        // Android controls instead of executing a TRG asset on the shared
        // interpreter thread. This avoids menu lockups after long editor sessions,
        // scheduled callbacks, or an earlier native execution.
        if (studioMenuDialog != null) {
            if (studioMenuDialog.isShowing()) return;
            studioMenuDialog = null;
            studioMenuPreview = null;
        }
        studioMenuOpening = false;
        menuReturnShowingOutput = showingOutput || programPreviewDialog != null;
        showNativeStudioMenuFallback();
    }

    private void showNativeStudioMenuFallback() {
        final String[] labels = {
                "RUN PROGRAM", "BACK TO CODE", "LOAD EXAMPLE", "IMPORT FILE",
                "EXPORT SOURCE", "CREATE TRGPACK", "FULL-SCREEN PREVIEW",
                "COMMAND DICTIONARY", "EDITOR SETTINGS", "WORKSPACE MODE SETTINGS",
                "PROJECT MANAGER", "GIT WORKSPACE", "DEBUG CODE",
                "COMPILE BYTECODE", "RUN BYTECODE"
        };
        final String[] actions = {
                "run", "code", "example", "import", "export", "package",
                "preview", "dictionary", "settings", "workspace_settings",
                "project", "git", "debug", "vm_compile", "vm_run"
        };
        Dialog dialog = new Dialog(this);
        studioMenuDialog = dialog;
        studioMenuPreview = null;
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(dp(20), dp(28), dp(20), dp(18));
        root.setBackgroundColor(Color.rgb(16, 12, 25));
        TextView heading = new TextView(this);
        heading.setText("TRG STUDIO");
        heading.setTextColor(Color.rgb(244, 236, 255));
        heading.setTextSize(25);
        heading.setTypeface(android.graphics.Typeface.DEFAULT, android.graphics.Typeface.BOLD);
        heading.setGravity(Gravity.CENTER);
        root.addView(heading, new LinearLayout.LayoutParams(-1, dp(52)));
        TextView subtitle = new TextView(this);
        subtitle.setText("DEVELOPMENT WORKSPACE");
        subtitle.setTextColor(Color.rgb(167, 123, 255));
        subtitle.setTextSize(11);
        subtitle.setGravity(Gravity.CENTER);
        root.addView(subtitle, new LinearLayout.LayoutParams(-1, dp(30)));
        ScrollView scroll = new ScrollView(this);
        LinearLayout grid = new LinearLayout(this);
        grid.setOrientation(LinearLayout.VERTICAL);
        for (int i = 0; i < labels.length; i += 2) {
            LinearLayout row = new LinearLayout(this);
            row.setOrientation(LinearLayout.HORIZONTAL);
            for (int j = i; j < Math.min(i + 2, labels.length); j++) {
                final String action = actions[j];
                TextView item = new TextView(this);
                item.setText(labels[j]);
                item.setTextColor(Color.rgb(244, 236, 255));
                item.setTextSize(12);
                item.setGravity(Gravity.CENTER);
                item.setTypeface(android.graphics.Typeface.DEFAULT, android.graphics.Typeface.BOLD);
                item.setPadding(dp(8), dp(8), dp(8), dp(8));
                android.graphics.drawable.GradientDrawable tile = new android.graphics.drawable.GradientDrawable();
                tile.setColor(j == 0 || j == 11 ? Color.rgb(87, 55, 137) : Color.rgb(39, 29, 55));
                tile.setCornerRadius(dp(12));
                tile.setStroke(dp(1), Color.rgb(91, 67, 125));
                item.setBackground(tile);
                LinearLayout.LayoutParams itemParams = new LinearLayout.LayoutParams(0, dp(66), 1f);
                itemParams.setMargins(dp(4), dp(4), dp(4), dp(4));
                row.addView(item, itemParams);
                item.setOnClickListener(v -> {
                    if (studioMenuDialog == dialog) closeStudioMenu(() -> dispatchStudioAction(action));
                });
            }
            grid.addView(row, new LinearLayout.LayoutParams(-1, -2));
        }
        scroll.addView(grid);
        root.addView(scroll, new LinearLayout.LayoutParams(-1, 0, 1f));
        TextView close = new TextView(this);
        close.setText("CLOSE MENU");
        close.setTextColor(Color.rgb(244, 236, 255));
        close.setTextSize(13);
        close.setGravity(Gravity.CENTER);
        close.setPadding(0, dp(12), 0, dp(12));
        close.setOnClickListener(v -> closeStudioMenu(null));
        root.addView(close, new LinearLayout.LayoutParams(-1, dp(52)));
        dialog.setContentView(root);
        dialog.setCancelable(true);
        dialog.setOnDismissListener(ignored -> {
            if (studioMenuDialog == dialog) {
                studioMenuDialog = null;
                studioMenuPreview = null;
                studioMenuOpening = false;
            }
        });
        dialog.show();
        if (dialog.getWindow() != null) {
            dialog.getWindow().setBackgroundDrawable(new android.graphics.drawable.ColorDrawable(Color.rgb(16, 12, 25)));
            dialog.getWindow().setLayout(WindowManager.LayoutParams.MATCH_PARENT, WindowManager.LayoutParams.MATCH_PARENT);
            dialog.getWindow().setGravity(Gravity.CENTER);
        }
        makeImmersive(dialog);
        studioMenuOpening = false;
    }

    private void installStudioMenuHitTargets(FrameLayout surface, JSONObject menuState, Dialog dialog) {
        // Keep the TRG-rendered menu, but give each visible button a native
        // Android hit target. This avoids missed taps caused by preview scaling,
        // canvas coordinate conversion, or stale button-order metadata.
        surface.post(() -> {
            if (studioMenuDialog != dialog || !dialog.isShowing()) return;
            int surfaceWidth = surface.getWidth();
            int surfaceHeight = surface.getHeight();
            if (surfaceWidth <= 0 || surfaceHeight <= 0) return;
            JSONArray buttons = menuState.optJSONArray("buttons");
            if (buttons == null) return;
            for (int i = 0; i < buttons.length(); i++) {
                JSONObject button = buttons.optJSONObject(i);
                if (button == null || !button.optBoolean("visible", true)) continue;
                String action = button.optString("name", "").trim();
                if (action.isEmpty()) continue;
                int left = Math.round((float) (button.optDouble("x") * surfaceWidth / 100.0));
                int top = Math.round((float) ((100.0 - button.optDouble("y")
                        - button.optDouble("h")) * surfaceHeight / 100.0));
                int width = Math.round((float) (button.optDouble("w") * surfaceWidth / 100.0));
                int height = Math.round((float) (button.optDouble("h") * surfaceHeight / 100.0));
                if (width <= 0 || height <= 0) continue;
                View hitTarget = new View(this);
                hitTarget.setBackgroundColor(Color.TRANSPARENT);
                hitTarget.setClickable(true);
                hitTarget.setFocusable(false);
                hitTarget.setContentDescription(button.optString("label", action));
                hitTarget.setOnClickListener(view -> {
                    if (studioMenuDialog == dialog) onTrgStudioAction(action);
                });
                FrameLayout.LayoutParams targetParams =
                        new FrameLayout.LayoutParams(width, height);
                targetParams.leftMargin = left;
                targetParams.topMargin = top;
                surface.addView(hitTarget, targetParams);
            }
        });
    }

    private void closeStudioMenu(Runnable afterClose) {
        Dialog dialog = studioMenuDialog;
        studioMenuDialog = null;
        studioMenuPreview = null;
        if (dialog != null && dialog.isShowing()) dialog.dismiss();
        studioMenuOpening = false;
        final boolean restoreOutput = menuReturnShowingOutput;
        if (restoreOutput) {
            // The program state is already retained in lastRunState. Re-running
            // the editor's source here would execute it twice and can duplicate UI.
            applyState(lastRunState.toString());
        } else {
            status.setText("Editor ready  |  " + currentDocumentName);
        }
        if (afterClose != null) afterClose.run();
    }

    private String loadDictionaryAsset() {
        try (InputStream input = getAssets().open("dictionary.txt")) {
            return readText(input);
        } catch (Exception exception) {
            android.util.Log.e("TRGEditor", "Could not read the bundled TRG dictionary", exception);
            return "TRG LANGUAGE DICTIONARY\\n\\nThe bundled dictionary.txt asset could not be loaded.";
        }
    }

    private void showCommandDictionary() {
        String guide = readLanguageDictionary();
        TextView text = new TextView(this);
        text.setText(guide);
        text.setTextSize(13);
        text.setTypeface(android.graphics.Typeface.create("monospace", android.graphics.Typeface.NORMAL));
        text.setTextColor(Color.WHITE);
        text.setPadding(dp(16), dp(12), dp(16), dp(12));
        text.setTextIsSelectable(true);
        android.graphics.drawable.GradientDrawable dictionaryPanel = new android.graphics.drawable.GradientDrawable();
        dictionaryPanel.setColor(Color.BLACK);
        dictionaryPanel.setCornerRadius(dp(12));
        dictionaryPanel.setStroke(dp(2), Color.rgb(139, 92, 246));
        text.setBackground(dictionaryPanel);
        ScrollView scroll = new ScrollView(this);
        scroll.setBackgroundColor(Color.BLACK);
        scroll.addView(text);
        AlertDialog dictionaryDialog = new AlertDialog.Builder(this).setTitle("TRG language dictionary")
                .setView(scroll).setPositiveButton("Close", null).create();
        dictionaryDialog.setOnShowListener(ignored -> {
            if (dictionaryDialog.getWindow() != null)
                dictionaryDialog.getWindow().setBackgroundDrawable(new android.graphics.drawable.ColorDrawable(Color.BLACK));
            dictionaryDialog.getButton(AlertDialog.BUTTON_POSITIVE).setTextColor(Color.rgb(190, 160, 255));
        });
        dictionaryDialog.show();
    }

    private void showEditorSettings() {
        showSettingsScreen("EDITOR SETTINGS", "Adjust the editor without opening popup dialogs.");
    }

    private void showFontSizePicker() {
        showSettingsScreen("EDITOR FONT SIZE", "Change the source editor and line-number size.");
    }

    private void showColorWheel() {
        showSettingsScreen("COLOR WHEEL", "Choose a color and copy it in your preferred format.");
    }

    private void showSettingsScreen(String page, String description) {
        if (editorRoot == null) return;
        if (editorScreen != null) editorScreen.setVisibility(View.GONE);
        if (outputScreen != null) outputScreen.setVisibility(View.GONE);
        if (settingsScreen != null) {
            ((android.view.ViewGroup) editorRoot).removeView(settingsScreen);
            settingsScreen = null;
        }
        settingsScreen = new LinearLayout(this);
        settingsScreen.setOrientation(LinearLayout.VERTICAL);
        settingsScreen.setBackgroundColor(Color.rgb(15, 11, 26));
        settingsScreen.setPadding(dp(16), dp(12), dp(16), dp(12));
        ((android.view.ViewGroup) editorRoot).addView(settingsScreen,
                new LinearLayout.LayoutParams(-1, -1));

        LinearLayout header = new LinearLayout(this);
        header.setGravity(Gravity.CENTER_VERTICAL);
        header.setOrientation(LinearLayout.HORIZONTAL);
        TextView back = settingsButton("‹  EDITOR", true);
        back.setOnClickListener(v -> closeSettingsScreen());
        header.addView(back, new LinearLayout.LayoutParams(dp(112), dp(48)));
        TextView title = new TextView(this);
        title.setText(page);
        title.setTextColor(Color.rgb(244, 236, 255));
        title.setTextSize(17);
        title.setTypeface(fixedUiFontBold);
        title.setGravity(Gravity.CENTER_VERTICAL);
        header.addView(title, new LinearLayout.LayoutParams(0, dp(48), 1f));
        settingsScreen.addView(header);

        TextView intro = new TextView(this);
        intro.setText(description);
        intro.setTextColor(Color.rgb(169, 154, 189));
        intro.setTextSize(12);
        intro.setPadding(dp(4), dp(4), dp(4), dp(12));
        settingsScreen.addView(intro);

        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(false);
        scroll.setVerticalScrollBarEnabled(true);
        LinearLayout content = new LinearLayout(this);
        content.setOrientation(LinearLayout.VERTICAL);
        content.setPadding(dp(2), dp(4), dp(2), dp(20));
        scroll.addView(content);
        settingsScreen.addView(scroll, new LinearLayout.LayoutParams(-1, 0, 1f));

        if (page.equals("EDITOR SETTINGS")) {
            settingsSection(content, "WORKSPACE MODE");
            content.addView(settingsText("Turn Studio into a project workspace. The editor stays the main code editor; project files and Git controls appear in the toolbar."));
            Switch workspaceMode = new Switch(this);
            workspaceMode.setText("Enable Workspace Mode (projects + Git tools)");
            workspaceMode.setTextColor(Color.rgb(240, 234, 251));
            workspaceMode.setChecked(getPreferences(MODE_PRIVATE).getBoolean("workspace_mode_enabled", false));
            workspaceMode.setPadding(dp(4), dp(8), dp(4), dp(8));
            workspaceMode.setOnCheckedChangeListener((button, checked) -> {
                getPreferences(MODE_PRIVATE).edit().putBoolean("workspace_mode_enabled", checked).apply();
                status.setText("Workspace Mode " + (checked ? "enabled" : "disabled"));
                studioChromeLoaded = false;
                loadStudioChrome();
            });
            content.addView(workspaceMode);
            TextView projectOpen = settingsButton("OPEN PROJECT MANAGER  →", true);
            projectOpen.setOnClickListener(v -> showProjectFolders());
            content.addView(projectOpen, new LinearLayout.LayoutParams(-1, dp(50)));
            TextView gitOpen = settingsButton("OPEN GIT WORKSPACE  →", true);
            gitOpen.setOnClickListener(v -> showGitWorkspace());
            content.addView(gitOpen, new LinearLayout.LayoutParams(-1, dp(50)));
            settingsSection(content, "CUSTOM EDITOR BACKGROUND");
            content.addView(settingsText("Replace the purple editor backdrop with a colour, image or looping video."));
            TextView chooseImage = settingsButton("CHOOSE IMAGE", true);
            chooseImage.setOnClickListener(v -> chooseEditorBackground(REQUEST_BACKGROUND_IMAGE, "image/*"));
            content.addView(chooseImage, new LinearLayout.LayoutParams(-1, dp(48)));
            TextView chooseVideo = settingsButton("CHOOSE VIDEO", false);
            chooseVideo.setOnClickListener(v -> chooseEditorBackground(REQUEST_BACKGROUND_VIDEO, "video/*"));
            content.addView(chooseVideo, new LinearLayout.LayoutParams(-1, dp(48)));
            TextView chooseColor = settingsButton("CHOOSE SOLID COLOUR", false);
            chooseColor.setOnClickListener(v -> showEditorBackgroundColorPicker());
            content.addView(chooseColor, new LinearLayout.LayoutParams(-1, dp(48)));
            content.addView(settingsText("Current background: " + editorBackgroundType.toUpperCase(Locale.ROOT)));
            addEditorBackgroundSlider(content, "BLUR", 100, Math.round(editorBackgroundBlur), value -> editorBackgroundBlur = value);
            addEditorBackgroundSlider(content, "DARKNESS", 100, Math.round(editorBackgroundDarkness), value -> editorBackgroundDarkness = value);
            addEditorBackgroundSlider(content, "OPACITY", 100, Math.round(editorBackgroundOpacity), value -> editorBackgroundOpacity = value);
            TextView resetBackground = settingsButton("RESET TO TRG PURPLE", false);
            resetBackground.setOnClickListener(v -> {
                editorBackgroundType = "color"; editorBackgroundUri = ""; editorBackgroundColor = Color.rgb(16, 12, 27);
                editorBackgroundBlur = 0; editorBackgroundDarkness = 35; editorBackgroundOpacity = 100;
                persistEditorBackground(); applyEditorBackground(); showEditorSettings();
            });
            content.addView(resetBackground, new LinearLayout.LayoutParams(-1, dp(48)));
            settingsSection(content, "FONT SIZE");
            TextView fontValue = settingsText("Editor font: " + Math.round(editorFontSize) + " sp");
            content.addView(fontValue);
            SeekBar font = new SeekBar(this);
            font.setMax(24);
            font.setProgress(Math.max(0, Math.min(24, Math.round(editorFontSize) - 8)));
            font.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
                @Override public void onProgressChanged(SeekBar bar, int value, boolean fromUser) {
                    fontValue.setText("Editor font: " + (value + 8) + " sp");
                    if (fromUser) {
                        editorFontSize = value + 8;
                        getPreferences(MODE_PRIVATE).edit().putFloat("editor_font_size", editorFontSize).apply();
                        if (editor != null) editor.setTextSize(editorFontSize);
                        if (lineNumbers != null) lineNumbers.setTextSize(editorFontSize);
                    }
                }
                @Override public void onStartTrackingTouch(SeekBar bar) {}
                @Override public void onStopTrackingTouch(SeekBar bar) {}
            });
            content.addView(font);
            settingsSection(content, "AUTOCOMPLETE");
            Switch autocomplete = new Switch(this);
            autocomplete.setText("Show command suggestions");
            autocomplete.setTextColor(Color.rgb(240, 234, 251));
            autocomplete.setChecked(isAutocompleteEnabled());
            autocomplete.setPadding(dp(4), dp(8), dp(4), dp(8));
            autocomplete.setOnCheckedChangeListener((button, checked) -> {
                getPreferences(MODE_PRIVATE).edit().putBoolean("editor_autocomplete_enabled", checked).apply();
                if (!checked && completionPopup != null) completionPopup.dismiss();
                status.setText("Autocomplete " + (checked ? "enabled" : "disabled"));
            });
            content.addView(autocomplete);
            settingsSection(content, "COLOR TOOLS");
            TextView color = settingsButton("OPEN COLOR WHEEL  →", false);
            color.setOnClickListener(v -> showColorWheel());
            content.addView(color, new LinearLayout.LayoutParams(-1, dp(54)));
            settingsSection(content, "EDITOR INFORMATION");
            content.addView(settingsText("Current file: " + currentDocumentName));
            content.addView(settingsText("Open files: " + openDocuments.size()));
            content.addView(settingsText("Undo history: " + undoHistory.size()));
            content.addView(settingsText("Redo history: " + redoHistory.size()));
        } else if (page.equals("EDITOR FONT SIZE")) {
            settingsSection(content, "FONT SIZE");
            TextView fontValue = settingsText("Editor font: " + Math.round(editorFontSize) + " sp");
            content.addView(fontValue);
            SeekBar font = new SeekBar(this);
            font.setMax(24);
            font.setProgress(Math.max(0, Math.min(24, Math.round(editorFontSize) - 8)));
            font.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
                @Override public void onProgressChanged(SeekBar bar, int value, boolean fromUser) {
                    fontValue.setText("Editor font: " + (value + 8) + " sp");
                    if (fromUser) {
                        editorFontSize = value + 8;
                        getPreferences(MODE_PRIVATE).edit().putFloat("editor_font_size", editorFontSize).apply();
                        if (editor != null) editor.setTextSize(editorFontSize);
                        if (lineNumbers != null) lineNumbers.setTextSize(editorFontSize);
                    }
                }
                @Override public void onStartTrackingTouch(SeekBar bar) {}
                @Override public void onStopTrackingTouch(SeekBar bar) {}
            });
            content.addView(font);
        } else if (page.equals("COLOR WHEEL")) {
            settingsSection(content, "COLOR PICKER");
            TextView swatch = settingsText("Selected color   #FF0000");
            swatch.setGravity(Gravity.CENTER);
            swatch.setPadding(dp(8), dp(18), dp(8), dp(18));
            content.addView(swatch, new LinearLayout.LayoutParams(-1, dp(76)));
            SeekBar hue = settingsSlider(content, "HUE", 360, 0);
            SeekBar saturation = settingsSlider(content, "SATURATION", 100, 100);
            SeekBar brightness = settingsSlider(content, "BRIGHTNESS", 100, 100);
            String[] formats = {"#RRGGBB", "#GGBBRR", "#BBGGRR", "##BBRRGG", "#GGRRBB", "#RRBBGG"};
            final int[] formatIndex = {0};
            final boolean[] usePrefix = {false};
            final int[] selected = {Color.RED};
            LinearLayout formatRows = new LinearLayout(this);
            formatRows.setOrientation(LinearLayout.VERTICAL);
            settingsSection(content, "OUTPUT FORMAT");
            for (int i = 0; i < formats.length; i++) {
                final int index = i;
                TextView choice = settingsButton(formats[i], i == 0);
                choice.setOnClickListener(v -> {
                    formatIndex[0] = index;
                    for (int j = 0; j < formatRows.getChildCount(); j++) {
                        View child = formatRows.getChildAt(j);
                        if (child instanceof TextView) child.setBackground(settingsTile(j == index));
                    }
                    swatch.setText("Selected color   " + formattedColor(selected[0], formats[formatIndex[0]], usePrefix[0]));
                });
                formatRows.addView(choice, new LinearLayout.LayoutParams(-1, dp(42)));
            }
            content.addView(formatRows);
            Switch prefix = new Switch(this);
            prefix.setText("Use 0x prefix instead of #");
            prefix.setTextColor(Color.rgb(240, 234, 251));
            prefix.setOnCheckedChangeListener((button, checked) -> {
                usePrefix[0] = checked;
                swatch.setText("Selected color   " + formattedColor(selected[0], formats[formatIndex[0]], usePrefix[0]));
            });
            content.addView(prefix);
            Runnable update = () -> {
                selected[0] = Color.HSVToColor(new float[]{hue.getProgress(),
                        saturation.getProgress() / 100f, brightness.getProgress() / 100f});
                swatch.setBackgroundColor(selected[0]);
                swatch.setTextColor(brightness.getProgress() < 45 ? Color.WHITE : Color.BLACK);
                swatch.setText("Selected color   " + formattedColor(selected[0], formats[formatIndex[0]], usePrefix[0]));
            };
            SeekBar.OnSeekBarChangeListener listener = new SeekBar.OnSeekBarChangeListener() {
                @Override public void onProgressChanged(SeekBar bar, int value, boolean fromUser) { update.run(); }
                @Override public void onStartTrackingTouch(SeekBar bar) {}
                @Override public void onStopTrackingTouch(SeekBar bar) {}
            };
            hue.setOnSeekBarChangeListener(listener);
            saturation.setOnSeekBarChangeListener(listener);
            brightness.setOnSeekBarChangeListener(listener);
            update.run();
            TextView copy = settingsButton("COPY COLOR", true);
            copy.setOnClickListener(v -> {
                String value = formattedColor(selected[0], formats[formatIndex[0]], usePrefix[0]);
                ClipboardManager clipboard = (ClipboardManager) getSystemService(CLIPBOARD_SERVICE);
                if (clipboard != null) clipboard.setPrimaryClip(ClipData.newPlainText("TRG color", value));
                status.setText("Copied " + value);
            });
            content.addView(copy, new LinearLayout.LayoutParams(-1, dp(52)));
        }
    }

    private interface BackgroundValueSetter { void set(float value); }

    private void addEditorBackgroundSlider(LinearLayout parent, String label, int max, int progress, BackgroundValueSetter setter) {
        TextView value = settingsText(label + ": " + progress + "%"); parent.addView(value);
        SeekBar slider = new SeekBar(this); slider.setMax(max); slider.setProgress(progress);
        slider.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override public void onProgressChanged(SeekBar bar, int p, boolean fromUser) {
                value.setText(label + ": " + p + "%");
                if (fromUser) { setter.set(p); persistEditorBackground(); applyEditorBackground(); }
            }
            @Override public void onStartTrackingTouch(SeekBar bar) {}
            @Override public void onStopTrackingTouch(SeekBar bar) {}
        });
        parent.addView(slider);
    }

    private void chooseEditorBackground(int request, String mime) {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE); intent.setType(mime);
        intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
        startActivityForResult(intent, request);
    }

    private void showEditorBackgroundColorPicker() {
        final int[] color = {editorBackgroundColor};
        LinearLayout panel = new LinearLayout(this); panel.setOrientation(LinearLayout.VERTICAL);
        SeekBar[] bars = new SeekBar[3]; String[] names = {"RED", "GREEN", "BLUE"};
        for (int i=0;i<3;i++) {
            panel.addView(settingsText(names[i])); bars[i] = new SeekBar(this); bars[i].setMax(255);
            bars[i].setProgress(i==0?Color.red(color[0]):i==1?Color.green(color[0]):Color.blue(color[0])); panel.addView(bars[i]);
        }
        View swatch = new View(this); panel.addView(swatch,new LinearLayout.LayoutParams(-1,dp(48)));
        Runnable update = () -> { color[0]=Color.rgb(bars[0].getProgress(),bars[1].getProgress(),bars[2].getProgress()); swatch.setBackgroundColor(color[0]); };
        for (SeekBar bar:bars) bar.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar b,int p,boolean u){update.run();}
            public void onStartTrackingTouch(SeekBar b){} public void onStopTrackingTouch(SeekBar b){}
        });
        update.run();
        new AlertDialog.Builder(this).setTitle("Editor background colour").setView(panel).setNegativeButton("Cancel",null)
            .setPositiveButton("Apply",(d,w)->{ editorBackgroundColor=color[0]; editorBackgroundType="color"; editorBackgroundUri="";
                persistEditorBackground(); applyEditorBackground(); Toast.makeText(this,"Editor colour updated",Toast.LENGTH_SHORT).show(); }).show();
    }

    private void persistEditorBackground() {
        getPreferences(MODE_PRIVATE).edit().putString("editor_bg_type",editorBackgroundType).putString("editor_bg_uri",editorBackgroundUri)
            .putInt("editor_bg_color",editorBackgroundColor).putFloat("editor_bg_blur",editorBackgroundBlur)
            .putFloat("editor_bg_darkness",editorBackgroundDarkness).putFloat("editor_bg_opacity",editorBackgroundOpacity).apply();
    }

    private void loadEditorBackground() {
        android.content.SharedPreferences p=getPreferences(MODE_PRIVATE);
        editorBackgroundType=p.getString("editor_bg_type","color"); editorBackgroundUri=p.getString("editor_bg_uri","");
        editorBackgroundColor=p.getInt("editor_bg_color",Color.rgb(16,12,27)); editorBackgroundBlur=p.getFloat("editor_bg_blur",0);
        editorBackgroundDarkness=p.getFloat("editor_bg_darkness",35); editorBackgroundOpacity=p.getFloat("editor_bg_opacity",100);
        applyEditorBackground();
    }

    private void applyEditorBackground() {
        if (editorSurface==null) return;
        editorBackgroundImage.setVisibility(View.GONE); editorBackgroundVideo.setVisibility(View.GONE);
        editorBackgroundVideo.stopPlayback(); editorBackgroundImage.setImageDrawable(null);
        editorSurface.setBackgroundColor(editorBackgroundColor);
        if (!editorBackgroundUri.isEmpty()) try {
            Uri uri=Uri.parse(editorBackgroundUri);
            if ("video".equals(editorBackgroundType)) {
                editorBackgroundVideo.setAlpha(Math.max(0f,Math.min(1f,editorBackgroundOpacity/100f)));
                if (Build.VERSION.SDK_INT>=31) {
                    float radius=editorBackgroundBlur*0.25f;
                    editorBackgroundVideo.setRenderEffect(radius>0?android.graphics.RenderEffect.createBlurEffect(radius,radius,android.graphics.Shader.TileMode.CLAMP):null);
                }
                editorBackgroundVideo.setVideoURI(uri); editorBackgroundVideo.setVisibility(View.VISIBLE);
            } else {
                editorBackgroundImage.setImageURI(uri);
                editorBackgroundImage.setAlpha(Math.max(0f,Math.min(1f,editorBackgroundOpacity/100f)));
                editorBackgroundImage.setVisibility(View.VISIBLE);
                if (Build.VERSION.SDK_INT>=31) {
                    float radius=editorBackgroundBlur*0.25f;
                    editorBackgroundImage.setRenderEffect(radius>0?android.graphics.RenderEffect.createBlurEffect(radius,radius,android.graphics.Shader.TileMode.CLAMP):null);
                }
            }
        } catch(Exception e) { Toast.makeText(this,"Could not load background: "+e.getMessage(),Toast.LENGTH_LONG).show(); }
        int shade=Math.round(255f*Math.max(0f,Math.min(1f,editorBackgroundDarkness/100f)));
        editorBackgroundShade.setBackgroundColor(Color.argb(shade,0,0,0));
    }

    private SeekBar settingsSlider(LinearLayout parent, String label, int max, int progress) {
        parent.addView(settingsText(label));
        SeekBar slider = new SeekBar(this);
        slider.setMax(max);
        slider.setProgress(progress);
        parent.addView(slider);
        return slider;
    }

    private void settingsSection(LinearLayout parent, String label) {
        TextView heading = settingsText(label);
        heading.setTextColor(Color.rgb(167, 123, 255));
        heading.setTypeface(fixedUiFontBold);
        heading.setPadding(dp(6), dp(18), dp(6), dp(6));
        parent.addView(heading);
    }

    private TextView settingsText(String value) {
        TextView text = new TextView(this);
        text.setText(value);
        text.setTextColor(Color.rgb(224, 215, 239));
        text.setTextSize(13);
        text.setPadding(dp(6), dp(8), dp(6), dp(8));
        return text;
    }

    private TextView settingsButton(String value, boolean primary) {
        TextView text = new TextView(this);
        text.setText(value);
        text.setTextColor(Color.rgb(244, 236, 255));
        text.setTextSize(12);
        text.setTypeface(fixedUiFontBold);
        text.setGravity(Gravity.CENTER);
        text.setPadding(dp(10), dp(8), dp(10), dp(8));
        text.setBackground(settingsTile(primary));
        return text;
    }

    private android.graphics.drawable.GradientDrawable settingsTile(boolean primary) {
        android.graphics.drawable.GradientDrawable tile = new android.graphics.drawable.GradientDrawable();
        tile.setColor(primary ? Color.rgb(91, 61, 139) : Color.rgb(39, 29, 55));
        tile.setCornerRadius(dp(10));
        tile.setStroke(dp(1), Color.rgb(91, 67, 125));
        return tile;
    }

    private void closeSettingsScreen() {
        if (settingsScreen != null && editorRoot instanceof android.view.ViewGroup) {
            ((android.view.ViewGroup) editorRoot).removeView(settingsScreen);
            settingsScreen = null;
        }
        if (editorScreen != null) editorScreen.setVisibility(menuReturnShowingOutput ? View.GONE : View.VISIBLE);
        if (outputScreen != null) outputScreen.setVisibility(menuReturnShowingOutput ? View.VISIBLE : View.GONE);
        if (editor != null && !menuReturnShowingOutput) editor.requestFocus();
    }

    private String formattedColor(int color, String format, boolean use0x) {
        String red = String.format(Locale.ROOT, "%02X", Color.red(color));
        String green = String.format(Locale.ROOT, "%02X", Color.green(color));
        String blue = String.format(Locale.ROOT, "%02X", Color.blue(color));
        String body;
        if (format.contains("RRGGBB")) body = red + green + blue;
        else if (format.contains("GGBBRR")) body = green + blue + red;
        else if (format.contains("BBGGRR")) body = blue + green + red;
        else if (format.contains("BBRRGG")) body = blue + red + green;
        else if (format.contains("GGRRBB")) body = green + red + blue;
        else body = red + blue + green;
        if (use0x) return "0x" + body;
        return (format.startsWith("##") ? "##" : "#") + body;
    }

    private void showGitWorkspace() {
        ensureProjectFolders();
        String[] labels = {"INITIALIZE LOCAL REPOSITORY", "STATUS / CHANGES", "STAGE ALL CHANGES", "COMMIT", "COMMIT HISTORY",
                "BRANCHES", "SET GITHUB REMOTE", "PULL FROM GITHUB", "PUSH TO GITHUB", "CLONE REPOSITORY"};
        String[] actions = {"init", "status", "stage", "commit", "history", "branches", "remote", "pull", "push", "clone"};
        new AlertDialog.Builder(this).setTitle("GIT WORKSPACE")
                .setItems(labels, (dialog, which) -> {
                    String action = actions[which];
                    if ("commit".equals(action)) promptGitCommit();
                    else if ("stage".equals(action)) runGitTask("Stage all changes", () -> {
                        GitWorkspace.stageAll(projectRootDirectory());
                        return "All tracked and untracked project changes are staged.";
                    });
                    else if ("remote".equals(action)) promptGitRemote();
                    else if ("pull".equals(action) || "push".equals(action)) promptGitToken(action);
                    else if ("clone".equals(action)) promptGitClone();
                    else if ("branches".equals(action)) showGitBranches();
                    else if ("init".equals(action)) runGitTask("Initialize Git", () -> {
                        GitWorkspace.initialize(projectRootDirectory());
                        return "Local Git repository initialized in the active project.";
                    });
                    else if ("status".equals(action)) runGitTask("Git status", () -> GitWorkspace.status(projectRootDirectory()));
                    else if ("history".equals(action)) runGitTask("Commit history", () -> GitWorkspace.history(projectRootDirectory(), 40));
                }).setNegativeButton("CLOSE", null).show();
    }

    private void runGitTask(String title, GitTask task) {
        status.setText(title + "…");
        executor.execute(() -> {
            String result;
            try { result = task.run(); }
            catch (Exception error) { result = "Git operation failed: " + error.getMessage(); }
            final String outputText = result;
            runOnUiThread(() -> {
                status.setText(title + " finished.");
                new AlertDialog.Builder(this).setTitle(title).setMessage(outputText)
                        .setPositiveButton("OK", null).show();
            });
        });
    }

    private void promptGitCommit() {
        EditText message = new EditText(this);
        message.setSingleLine(true);
        message.setHint("Describe this change");
        new AlertDialog.Builder(this).setTitle("Commit project changes")
                .setView(message).setNegativeButton("CANCEL", null)
                .setPositiveButton("COMMIT", (d, w) -> runGitTask("Commit", () -> {
                    GitWorkspace.commit(projectRootDirectory(), message.getText().toString(), "TRG Studio", "studio@trg.local");
                    return "Changes committed.";
                })).show();
    }

    private void promptGitRemote() {
        EditText url = new EditText(this);
        url.setSingleLine(true);
        url.setHint("https://github.com/owner/repository.git");
        try {
            String current = GitWorkspace.isRepository(projectRootDirectory()) ? GitWorkspace.remote(projectRootDirectory()) : null;
            if (current != null) url.setText(current);
        } catch (Exception ignored) { }
        new AlertDialog.Builder(this).setTitle("Set GitHub origin URL").setView(url)
                .setNegativeButton("CANCEL", null).setPositiveButton("SAVE", (d, w) -> {
                    String value = url.getText().toString().trim();
                    runGitTask("Set remote", () -> {
                        if (!GitWorkspace.isRepository(projectRootDirectory()))
                            throw new IOException("Initialize the local repository first.");
                        if (value.isEmpty()) throw new IOException("Remote URL cannot be empty.");
                        GitWorkspace.setRemote(projectRootDirectory(), "origin", value);
                        return "GitHub remote saved: " + value;
                    });
                }).show();
    }

    private void promptGitToken(String operation) {
        EditText token = new EditText(this);
        token.setSingleLine(true);
        token.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD);
        token.setHint("GitHub token (not saved)");
        new AlertDialog.Builder(this).setTitle("GitHub authentication")
                .setMessage("Enter a GitHub token with repository access. Studio uses it only for this operation and does not store it.")
                .setView(token).setNegativeButton("CANCEL", null)
                .setPositiveButton("CONTINUE", (d, w) -> {
                    String secret = token.getText().toString();
                    runGitTask("Git " + operation, () -> {
                        if (!GitWorkspace.isRepository(projectRootDirectory()))
                            throw new IOException("Initialize or clone a repository first.");
                        if ("pull".equals(operation)) GitWorkspace.pull(projectRootDirectory(), secret);
                        else GitWorkspace.push(projectRootDirectory(), secret);
                        return "Git " + operation + " completed.";
                    });
                }).show();
    }

    private void showGitBranches() {
        executor.execute(() -> {
            try {
                java.util.List<String> branches = GitWorkspace.branches(projectRootDirectory());
                runOnUiThread(() -> {
                    String[] labels = new String[branches.size() + 1];
                    for (int i = 0; i < branches.size(); i++) labels[i] = branches.get(i);
                    labels[branches.size()] = "+ CREATE BRANCH";
                    new AlertDialog.Builder(this).setTitle("GIT BRANCHES")
                            .setItems(labels, (dialog, which) -> {
                                if (which == branches.size()) promptCreateGitBranch();
                                else runGitTask("Switch branch", () -> {
                                    GitWorkspace.checkout(projectRootDirectory(), branches.get(which));
                                    return "Switched to " + branches.get(which);
                                });
                            }).setNegativeButton("CLOSE", null).show();
                });
            } catch (Exception error) {
                runOnUiThread(() -> showError("Could not load Git branches", error));
            }
        });
    }

    private void promptCreateGitBranch() {
        EditText name = new EditText(this);
        name.setSingleLine(true);
        name.setHint("feature/my-change");
        new AlertDialog.Builder(this).setTitle("Create and switch branch").setView(name)
                .setNegativeButton("CANCEL", null).setPositiveButton("CREATE", (d, w) -> {
                    String branch = name.getText().toString().trim();
                    runGitTask("Create branch", () -> {
                        GitWorkspace.createBranch(projectRootDirectory(), branch);
                        return "Created and switched to " + branch;
                    });
                }).show();
    }

    private void promptGitClone() {
        LinearLayout form = new LinearLayout(this);
        form.setOrientation(LinearLayout.VERTICAL);
        form.setPadding(dp(12), dp(4), dp(12), dp(4));
        EditText url = new EditText(this);
        url.setSingleLine(true);
        url.setHint("HTTPS repository URL");
        EditText folder = new EditText(this);
        folder.setSingleLine(true);
        folder.setHint("Folder name inside projects/");
        EditText token = new EditText(this);
        token.setSingleLine(true);
        token.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD);
        token.setHint("GitHub token (optional; private repos)");
        form.addView(url);
        form.addView(folder);
        form.addView(token);
        new AlertDialog.Builder(this).setTitle("Clone GitHub repository").setView(form)
                .setNegativeButton("CANCEL", null).setPositiveButton("CLONE", (d, w) -> {
                    String remoteUrl = url.getText().toString().trim();
                    String folderName = folder.getText().toString().trim();
                    String cloneToken = token.getText().toString();
                    runGitTask("Clone repository", () -> {
                        if (folderName.isEmpty() || folderName.contains("/") || folderName.contains("\\")
                                || folderName.equals(".") || folderName.equals(".."))
                            throw new IOException("Enter a simple folder name.");
                        File destination = new File(new File(getFilesDir(), "projects"), folderName);
                        GitWorkspace.cloneRepository(remoteUrl, destination, cloneToken);
                        getPreferences(MODE_PRIVATE).edit().putString("active_project_name", folderName).apply();
                        return "Repository cloned to projects/" + folderName + " and selected as the active project.";
                    });
                }).show();
    }

    private File projectRootDirectory() {
        String active = getPreferences(MODE_PRIVATE).getString("active_project_name", "default");
        if (active == null || active.trim().isEmpty() || active.contains("/") || active.contains("\\")) active = "default";
        return new File(new File(getFilesDir(), "projects"), active);
    }

    private void ensureProjectFolders() {
        File root = projectRootDirectory();
        new File(root, "src").mkdirs();
        new File(root, "assets").mkdirs();
        new File(root, "data").mkdirs();
        new File(root, "build").mkdirs();
    }

    private File safeProjectFile(String relativePath) throws IOException {
        if (relativePath == null || relativePath.trim().isEmpty()) throw new IOException("Project path is empty.");
        File root = projectRootDirectory().getCanonicalFile();
        File target = new File(root, relativePath).getCanonicalFile();
        String rootPath = root.getPath() + File.separator;
        if (!target.getPath().startsWith(rootPath)) throw new IOException("Project paths must stay inside the project folder.");
        return target;
    }

    private String normalizeSourceName(String name) throws IOException {
        String clean = name.replace('\\', '/').trim();
        if (clean.startsWith("/")) throw new IOException("Source file path must be relative.");
        if (!clean.toLowerCase(Locale.ROOT).endsWith(".trg")) clean += ".trg";
        File target = safeProjectFile(clean.startsWith("src/") ? clean : "src/" + clean);
        return projectRootDirectory().getCanonicalFile().toPath().relativize(target.toPath()).toString().replace('\\', '/');
    }

    private void saveProjectSource(String name, String content) throws IOException {
        String relative = name.startsWith("src/") ? name : "src/" + name;
        File target = safeProjectFile(relative);
        File parent = target.getParentFile();
        if (parent != null && !parent.exists() && !parent.mkdirs()) throw new IOException("Could not create source folder.");
        try (OutputStream output = new java.io.FileOutputStream(target)) {
            output.write(content.getBytes(StandardCharsets.UTF_8));
        }
    }

    private void showProjectFolders() {
        File projects = new File(getFilesDir(), "projects");
        if (!projects.exists()) projects.mkdirs();
        File[] entries = projects.listFiles(File::isDirectory);
        java.util.ArrayList<File> folders = new java.util.ArrayList<>();
        if (entries != null) {
            java.util.Arrays.sort(entries, (a, b) -> a.getName().compareToIgnoreCase(b.getName()));
            folders.addAll(java.util.Arrays.asList(entries));
        }
        String active = getPreferences(MODE_PRIVATE).getString("active_project_name", "default");
        String[] labels = new String[folders.size() + 2];
        for (int i = 0; i < folders.size(); i++)
            labels[i] = (folders.get(i).getName().equals(active) ? "✓ " : "") + folders.get(i).getName();
        labels[folders.size()] = "+ CREATE PROJECT";
        labels[folders.size() + 1] = "OPEN ACTIVE PROJECT FILES";
        new AlertDialog.Builder(this).setTitle("WORKSPACE PROJECTS  ·  " + active)
                .setItems(labels, (dialog, which) -> {
                    if (which == folders.size()) promptCreateWorkspaceProject();
                    else if (which == folders.size() + 1) showProjectSourcePicker();
                    else {
                        String selected = folders.get(which).getName();
                        getPreferences(MODE_PRIVATE).edit().putString("active_project_name", selected).apply();
                        ensureProjectFolders();
                        status.setText("Active project: " + selected);
                        showProjectFolders();
                    }
                }).setPositiveButton("CREATE FOLDER", (dialog, which) -> promptCreateProjectFolder())
                .setNegativeButton("IMPORT FILE", (dialog, which) -> openDocument()).show();
    }

    private void promptCreateWorkspaceProject() {
        EditText name = new EditText(this);
        name.setSingleLine(true);
        name.setHint("Project name");
        new AlertDialog.Builder(this).setTitle("Create workspace project").setView(name)
                .setNegativeButton("CANCEL", null).setPositiveButton("CREATE", (d, w) -> {
                    String value = name.getText().toString().trim();
                    if (value.isEmpty() || value.contains("/") || value.contains("\\\\")
                            || value.equals(".") || value.equals("..")) {
                        showError("Invalid project name", new IOException("Use a simple folder name."));
                        return;
                    }
                    File project = new File(new File(getFilesDir(), "projects"), value);
                    if (!project.exists() && !project.mkdirs()) {
                        showError("Project creation failed", new IOException("Could not create project folder."));
                        return;
                    }
                    getPreferences(MODE_PRIVATE).edit().putString("active_project_name", value).apply();
                    ensureProjectFolders();
                    status.setText("Created project: " + value);
                    showProjectFolders();
                }).show();
    }

    private void showProjectDeletePicker() {
        ArrayList<File> items = new ArrayList<>();
        collectProjectItems(projectRootDirectory(), items, true);
        if (items.isEmpty()) {
            Toast.makeText(this, "No project files or folders to delete.", Toast.LENGTH_SHORT).show();
            return;
        }
        String[] labels = new String[items.size()];
        for (int i = 0; i < items.size(); i++) {
            File item = items.get(i);
            String relative = projectRootDirectory().toURI().relativize(item.toURI()).getPath();
            labels[i] = (item.isDirectory() ? "[FOLDER] " : "[FILE] ") + relative;
        }
        new AlertDialog.Builder(this).setTitle("Choose item to delete")
                .setItems(labels, (dialog, which) -> confirmDeleteProjectItem(items.get(which)))
                .setNegativeButton("CANCEL", null).show();
    }

    private void collectProjectItems(File directory, ArrayList<File> items, boolean root) {
        File[] entries = directory.listFiles();
        if (entries == null) return;
        java.util.Arrays.sort(entries, (a, b) -> a.getName().compareToIgnoreCase(b.getName()));
        for (File entry : entries) {
            if (entry.getName().equals(".trg-trash")) continue;
            items.add(entry);
            if (entry.isDirectory()) collectProjectItems(entry, items, false);
        }
    }

    private void confirmDeleteProjectItem(File target) {
        String kind = target.isDirectory() ? "folder" : "file";
        new AlertDialog.Builder(this)
                .setTitle("Delete " + kind + "?")
                .setMessage("Move '" + target.getName() + "' to the TRG trash? You can restore it with Undo.")
                .setNegativeButton("CANCEL", null)
                .setPositiveButton("DELETE", (dialog, which) -> archiveProjectItem(target))
                .show();
    }

    private void archiveProjectItem(File target) {
        try {
            commitPendingTextHistory();
            File root = projectRootDirectory().getCanonicalFile();
            File canonical = target.getCanonicalFile();
            String rootPath = root.getPath() + File.separator;
            if (!canonical.getPath().startsWith(rootPath) || canonical.equals(root))
                throw new IOException("That project location cannot be deleted.");
            boolean deletingDirectory = target.isDirectory();
            File trash = projectTrashDirectory();
            File archived = new File(trash, System.currentTimeMillis() + "_" + target.getName());
            if (!target.renameTo(archived)) throw new IOException("Could not move the item to trash.");
            pushHistory(new FileHistoryEntry(target, archived));
            if (deletingDirectory) {
                ArrayList<String> removed = new ArrayList<>();
                for (String name : new ArrayList<>(openDocuments.keySet())) {
                    File openFile = safeProjectFile(name);
                    if (openFile.getAbsolutePath().startsWith(target.getAbsolutePath() + File.separator)) {
                        openDocuments.remove(name);
                        removed.add(name);
                    }
                }
                if (removed.contains(currentDocumentName)) {
                    currentDocumentName = openDocuments.isEmpty() ? "src/program.trg" : openDocuments.keySet().iterator().next();
                    sourceText = openDocuments.getOrDefault(currentDocumentName, "");
                    if (openDocuments.isEmpty()) openDocuments.put(currentDocumentName, sourceText);
                    if (editor != null) editor.setText(sourceText);
                }
            } else {
                String relative = root.toURI().relativize(target.toURI()).getPath();
                if (openDocuments.containsKey(relative)) {
                    openDocuments.remove(relative);
                    if (relative.equals(currentDocumentName)) {
                        currentDocumentName = openDocuments.isEmpty() ? "src/program.trg" : openDocuments.keySet().iterator().next();
                        sourceText = openDocuments.getOrDefault(currentDocumentName, "");
                        if (openDocuments.isEmpty()) openDocuments.put(currentDocumentName, sourceText);
                        if (editor != null) editor.setText(sourceText);
                    }
                }
            }
            scheduleWorkspaceSave();
            refreshFileTabs();
            status.setText("Moved " + (deletingDirectory ? "folder" : "file") + " to trash. Undo can restore it.");
        } catch (Exception exception) {
            showError("Delete failed", exception);
        }
    }

    private void appendProjectTree(File directory, String prefix, StringBuilder output, int depth) {
        if (depth > 3) return;
        File[] entries = directory.listFiles();
        if (entries == null) return;
        java.util.Arrays.sort(entries, (a, b) -> a.getName().compareToIgnoreCase(b.getName()));
        for (File entry : entries) {
            if (entry.getName().equals(".trg-trash")) continue;
            output.append(prefix).append(entry.isDirectory() ? "[DIR] " : "      ")
                    .append(entry.getName()).append('\n');
            if (entry.isDirectory()) appendProjectTree(entry, prefix + "  ", output, depth + 1);
        }
    }

    private void promptCreateProjectFolder() {
        EditText folderInput = new EditText(this);
        folderInput.setSingleLine(true);
        folderInput.setHint("assets/sprites or levels");
        new AlertDialog.Builder(this)
                .setTitle("Create project folder")
                .setView(folderInput)
                .setNegativeButton("CANCEL", null)
                .setPositiveButton("CREATE", (dialog, which) -> {
                    try {
                        File folder = safeProjectFile(folderInput.getText().toString().trim());
                        if (!folder.exists() && !folder.mkdirs()) throw new IOException("Could not create the folder.");
                        status.setText("Project folder created: " + folder.getName());
                    } catch (Exception exception) {
                        showError("Folder creation failed", exception);
                    }
                })
                .show();
    }

    private void showProjectSourcePicker() {
        java.util.ArrayList<File> files = new java.util.ArrayList<>();
        collectProjectSources(new File(projectRootDirectory(), "src"), files);
        if (files.isEmpty()) {
            Toast.makeText(this, "No project source files yet.", Toast.LENGTH_SHORT).show();
            return;
        }
        String[] labels = new String[files.size()];
        for (int i = 0; i < files.size(); i++) {
            String path = projectRootDirectory().toURI().relativize(files.get(i).toURI()).getPath();
            labels[i] = path == null ? files.get(i).getName() : path;
        }
        new AlertDialog.Builder(this).setTitle("Open project source")
                .setItems(labels, (dialog, which) -> openProjectSource(files.get(which), labels[which])).show();
    }

    private void collectProjectSources(File directory, java.util.List<File> files) {
        File[] entries = directory.listFiles();
        if (entries == null) return;
        for (File entry : entries) {
            if (entry.isDirectory()) collectProjectSources(entry, files);
            else if (entry.getName().toLowerCase(Locale.ROOT).endsWith(".trg")) files.add(entry);
        }
    }

    private void openProjectSource(File file, String relativeName) {
        try {
            String content;
            try (InputStream input = new java.io.FileInputStream(file)) { content = readText(input); }
            openDocuments.put(currentDocumentName, editor.getText().toString());
            currentDocumentName = relativeName;
            sourceText = content;
            openDocuments.put(currentDocumentName, sourceText);
            editor.setText(sourceText);
            editor.setSelection(0);
            refreshFileTabs();
            showCodeScreen();
            status.setText("Project source opened: " + relativeName);
        } catch (Exception exception) {
            showError("Could not open project source", exception);
        }
    }

    private void restoreWorkspace() {
        android.content.SharedPreferences preferences = getPreferences(MODE_PRIVATE);
        String savedDocuments = preferences.getString("workspace_documents", null);
        if (savedDocuments == null || savedDocuments.isEmpty()) return;
        try {
            JSONObject stored = new JSONObject(savedDocuments);
            LinkedHashMap<String, String> restored = new LinkedHashMap<>();
            java.util.Iterator<String> names = stored.keys();
            while (names.hasNext()) {
                String name = names.next();
                String normalizedName = name.toLowerCase(Locale.ROOT);
                if (normalizedName.equals("2d editor") || normalizedName.equals("3d editor")
                        || normalizedName.equals("2deditor.trg") || normalizedName.equals("3deditor.trg"))
                    continue;
                restored.put(name, stored.optString(name, ""));
            }
            if (!restored.isEmpty()) {
                openDocuments.clear();
                openDocuments.putAll(restored);
                currentDocumentName = preferences.getString("workspace_current_document",
                        restored.keySet().iterator().next());
                if (!openDocuments.containsKey(currentDocumentName))
                    currentDocumentName = restored.keySet().iterator().next();
                sourceText = openDocuments.get(currentDocumentName);
            }
        } catch (JSONException ignored) {
            // A damaged autosave must not prevent Studio from opening.
        }
    }

    private void scheduleWorkspaceSave() {
        workspaceSaveHandler.removeCallbacks(workspaceSaveRunnable);
        workspaceSaveHandler.postDelayed(workspaceSaveRunnable, 350);
    }

    private void saveWorkspace() {
        if (editor != null && !showingOutput) {
            sourceText = editor.getText().toString();
            openDocuments.put(currentDocumentName, sourceText);
        }
        try {
            JSONObject stored = new JSONObject();
            for (java.util.Map.Entry<String, String> entry : openDocuments.entrySet()) {
                stored.put(entry.getKey(), entry.getValue());
                try { saveProjectSource(entry.getKey(), entry.getValue()); }
                catch (IOException ignored) { /* Keep autosave available if a project path is invalid. */ }
            }
            getPreferences(MODE_PRIVATE).edit()
                    .putString("workspace_documents", stored.toString())
                    .putString("workspace_current_document", currentDocumentName)
                    .apply();
        } catch (JSONException ignored) {
            // Keep the in-memory editor usable if an autosave cannot be serialized.
        }
    }

    private void showErrorExplanation() {
        String problem = lastRunError == null ? "" : lastRunError.trim();
        String explanation;
        if (problem.isEmpty()) {
            String currentStatus = status == null ? "" : status.getText().toString();
            explanation = "No compiler error is recorded. Run the program to compile the current source, then open DEBUG again.\n\n"
                    + "Current status: " + currentStatus
                    + "\n\nLive diagnostics check unclosed strings, unmatched parentheses, and unused variables.";
        } else {
            explanation = "DEBUG REPORT\n\n" + problem
                    + "\n\nCheck the reported line first. Verify command spelling, required arguments, variable names, and matching parentheses. "
                    + "After correcting the source, run it again to refresh this report.";
        }
        showCodeScreen();
        if (output != null) {
            output.setText(explanation);
            output.setTextColor(Color.rgb(245, 235, 255));
        }
        if (outputScreen != null) outputScreen.setVisibility(View.VISIBLE);
        if (editorScreen != null) editorScreen.setVisibility(View.GONE);
        showingOutput = true;
        if (status != null) status.setText(problem.isEmpty() ? "Debug: no compiler error recorded" : "Debug report ready");
    }

    private void showCodeScreen() {
        // The menu's BACK TO CODE action must also dismiss the fullscreen preview dialog.
        Dialog previewDialog = programPreviewDialog;
        programPreviewDialog = null;
        if (previewDialog != null && previewDialog.isShowing()) previewDialog.dismiss();
        activeProgramPreview = null;
        cancelEverySchedules();
        nativeStop();
        showingOutput = false;
        outputScreen.setVisibility(View.GONE);
        editorScreen.setVisibility(View.VISIBLE);
        status.setText("Editor ready  |  " + currentDocumentName);
    }

    private void addEditorPrimaryAction(LinearLayout parent, String label, int background,
                                        Runnable action, float weight) {
        TextView button = new TextView(this);
        button.setText("[" + label + "]");
        button.setTextColor(Color.WHITE);
        button.setTextSize(21);
        button.setTypeface(fixedUiFontBold);
        button.setGravity(Gravity.CENTER);
        android.graphics.drawable.GradientDrawable primaryShape =
                new android.graphics.drawable.GradientDrawable();
        primaryShape.setColor(background);
        primaryShape.setCornerRadius(dp(13));
        primaryShape.setStroke(dp(1), Color.argb(45, 255, 255, 255));
        button.setBackground(primaryShape);
        button.setElevation(dp(2));
        button.setMinHeight(dp(44));
        button.setClickable(false);
        button.setFocusable(false);
        FrameLayout outlinedButton = new FrameLayout(this);
        outlinedButton.setClipChildren(false);
        outlinedButton.setClipToPadding(false);
        outlinedButton.setClickable(true);
        outlinedButton.setFocusable(true);
        outlinedButton.setContentDescription(label);
        outlinedButton.setOnClickListener(view -> action.run());
        outlinedButton.addView(button, new FrameLayout.LayoutParams(-1, -1));
        View topEdge = new View(this);
        android.graphics.drawable.GradientDrawable topEdgeShape =
                new android.graphics.drawable.GradientDrawable();
        topEdgeShape.setColor(Color.argb(150, 239, 226, 255));
        topEdgeShape.setCornerRadius(dp(2));
        topEdge.setBackground(topEdgeShape);
        FrameLayout.LayoutParams edgeParams =
                new FrameLayout.LayoutParams(-1, dp(1), Gravity.TOP | Gravity.CENTER_HORIZONTAL);
        edgeParams.setMargins(dp(13), dp(2), dp(13), 0);
        outlinedButton.addView(topEdge, edgeParams);
        View fullOutline = new View(this);
        android.graphics.drawable.GradientDrawable fullOutlineShape =
                new android.graphics.drawable.GradientDrawable();
        fullOutlineShape.setColor(Color.TRANSPARENT);
        fullOutlineShape.setCornerRadius(dp(13));
        fullOutlineShape.setStroke(dp(1), Color.argb(225, 224, 207, 255));
        fullOutline.setBackground(fullOutlineShape);
        fullOutline.setClickable(false);
        fullOutline.setFocusable(false);
        outlinedButton.addView(fullOutline, new FrameLayout.LayoutParams(-1, -1));
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(0, dp(44), weight);
        params.setMargins(dp(4), 0, dp(4), 0);
        parent.addView(outlinedButton, params);
    }

    private void addEditorToolbarAction(LinearLayout parent, String label, int background,
                                        Runnable action, float weight) {
        TextView button = new TextView(this);
        button.setText("[" + label + "]");
        button.setTextColor(Color.rgb(246, 240, 255));
        button.setTextSize(11);
        button.setTypeface(fixedUiFontBold);
        button.setGravity(Gravity.CENTER);
        button.setPadding(dp(5), 0, dp(5), 0);
        button.setSingleLine(true);
        button.setEllipsize(android.text.TextUtils.TruncateAt.END);
        android.graphics.drawable.GradientDrawable toolbarShape =
                new android.graphics.drawable.GradientDrawable();
        toolbarShape.setColor(background);
        toolbarShape.setCornerRadius(dp(10));
        toolbarShape.setStroke(dp(1), Color.argb(35, 220, 205, 255));
        button.setBackground(toolbarShape);
        button.setElevation(dp(1));
        button.setClickable(false);
        button.setFocusable(false);
        FrameLayout outlinedButton = new FrameLayout(this);
        outlinedButton.setClipChildren(false);
        outlinedButton.setClipToPadding(false);
        outlinedButton.setClickable(true);
        outlinedButton.setFocusable(true);
        outlinedButton.setContentDescription(label);
        outlinedButton.setOnClickListener(view -> action.run());
        outlinedButton.addView(button, new FrameLayout.LayoutParams(-1, -1));
        View topEdge = new View(this);
        android.graphics.drawable.GradientDrawable topEdgeShape =
                new android.graphics.drawable.GradientDrawable();
        topEdgeShape.setColor(Color.argb(135, 239, 226, 255));
        topEdgeShape.setCornerRadius(dp(2));
        topEdge.setBackground(topEdgeShape);
        FrameLayout.LayoutParams edgeParams =
                new FrameLayout.LayoutParams(-1, dp(1), Gravity.TOP | Gravity.CENTER_HORIZONTAL);
        edgeParams.setMargins(dp(11), dp(2), dp(11), 0);
        outlinedButton.addView(topEdge, edgeParams);
        View fullOutline = new View(this);
        android.graphics.drawable.GradientDrawable fullOutlineShape =
                new android.graphics.drawable.GradientDrawable();
        fullOutlineShape.setColor(Color.TRANSPARENT);
        fullOutlineShape.setCornerRadius(dp(10));
        fullOutlineShape.setStroke(dp(1), Color.argb(215, 224, 207, 255));
        fullOutline.setBackground(fullOutlineShape);
        fullOutline.setClickable(false);
        fullOutline.setFocusable(false);
        outlinedButton.addView(fullOutline, new FrameLayout.LayoutParams(-1, -1));
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(dp(88), dp(36));
        params.setMargins(dp(3), 0, dp(3), 0);
        parent.addView(outlinedButton, params);
    }

    private void createNewDocument() {
        final EditText nameInput = new EditText(this);
        nameInput.setSingleLine(true);
        nameInput.setInputType(InputType.TYPE_CLASS_TEXT);
        nameInput.setText("program" + (openDocuments.size() + 1) + ".trg");
        nameInput.setHint("filename.trg");
        new AlertDialog.Builder(this)
                .setTitle("New TRG file")
                .setView(nameInput)
                .setNegativeButton("CANCEL", null)
                .setPositiveButton("CREATE", (dialog, which) -> {
                    String name = nameInput.getText().toString().trim();
                    if (name.isEmpty()) name = "program.trg";
                    try { name = normalizeSourceName(name); }
                    catch (IOException exception) { showError("Invalid project source path", exception); return; }
                    if (openDocuments.containsKey(name)) {
                        Toast.makeText(this, "A file with that name is already open.", Toast.LENGTH_SHORT).show();
                        return;
                    }
                    try {
                        File target = safeProjectFile(name);
                        if (target.exists()) {
                            Toast.makeText(this, "A file with that name already exists.", Toast.LENGTH_SHORT).show();
                            return;
                        }
                        openDocuments.put(currentDocumentName, editor.getText().toString());
                        currentDocumentName = name;
                        sourceText = "";
                        openDocuments.put(name, sourceText);
                        saveProjectSource(name, sourceText);
                    } catch (IOException exception) {
                        showError("Could not create source file", exception);
                        return;
                    }
                    editor.setText(sourceText);
                    editor.setSelection(0);
                    refreshFileTabs();
                    showCodeScreen();
                    status.setText("New file  |  " + currentDocumentName);
                })
                .show();
    }

    private void refreshFileTabs() {
        if (studioTabsView == null || studioTabsScroller == null) return;
        final ArrayList<String> names = new ArrayList<>(openDocuments.keySet());
        final int revision = ++studioTabsRevision;
        final int tabWidthDp = 132;
        final int contentWidthDp = Math.max(tabWidthDp, tabWidthDp * names.size());
        studioTabsView.setLayoutParams(new HorizontalScrollView.LayoutParams(
                dp(contentWidthDp), -1));

        StringBuilder script = new StringBuilder(512 + names.size() * 260);
        script.append("add (ui)\nadd (style)\n")
                .append("background color #120F1D\n")
                .append("style tab-active ( color #49316F text_color #FFFFFF text_size 0.25 bold true edges round )\n")
                .append("style tab-idle ( color #211A30 text_color #C9B9E0 text_size 0.25 edges round )\n")
                .append("style tab-close ( color #34243F text_color #E9DDF7 text_size 0.30 edges round )\n");
        int count = Math.max(1, names.size());
        for (int i = 0; i < names.size(); i++) {
            double cell = 100.0 / count;
            double x = i * cell;
            double tabX = x + cell * 0.015;
            double tabW = cell * 0.765;
            double closeX = x + cell * 0.795;
            double closeW = cell * 0.19;
            String label = new File(names.get(i)).getName();
            if (label.length() > 15) label = label.substring(0, 12) + "...";
            String style = names.get(i).equals(currentDocumentName) ? "tab-active" : "tab-idle";
            script.append("button style ").append(style).append(" name tab_").append(i)
                    .append(" label ").append(trgQuote(label))
                    .append(" x ").append(tabX).append(" y 10 w ").append(tabW)
                    .append(" h 80\n");
            script.append("button style tab-close name close_").append(i)
                    .append(" label \"×\" x ").append(closeX).append(" y 10 w ")
                    .append(closeW).append(" h 80\n");
        }

        executor.execute(() -> {
            final String raw;
            try {
                raw = nativeRun(script.toString());
            } catch (RuntimeException exception) {
                android.util.Log.e("TRGStudio", "TRG file tabs failed to render", exception);
                return;
            }
            runOnUiThread(() -> {
                if (isFinishing() || isDestroyed() || revision != studioTabsRevision
                        || studioTabsView == null) return;
                try {
                    JSONObject state = new JSONObject(raw);
                    studioTabsView.setState(state);
                    studioTabsView.removeViews(0, studioTabsView.getChildCount());
                    studioTabsView.post(() -> installStudioTabHitTargets(state, names, revision));
                } catch (JSONException | RuntimeException exception) {
                    android.util.Log.e("TRGStudio", "Could not install TRG file tabs", exception);
                }
            });
        });
    }

    private void installStudioTabHitTargets(JSONObject state, ArrayList<String> names, int revision) {
        if (studioTabsView == null || revision != studioTabsRevision
                || studioTabsView.getWidth() <= 0 || studioTabsView.getHeight() <= 0) return;
        JSONArray buttons = state.optJSONArray("buttons");
        if (buttons == null) return;
        for (int i = 0; i < buttons.length(); i++) {
            JSONObject button = buttons.optJSONObject(i);
            if (button == null || !button.optBoolean("visible", true)) continue;
            String id = button.optString("name", "");
            boolean close = id.startsWith("close_");
            String indexText = id.startsWith("tab_") ? id.substring(4)
                    : close ? id.substring(6) : "";
            if (indexText.isEmpty()) continue;
            final int index;
            try { index = Integer.parseInt(indexText); }
            catch (NumberFormatException ignored) { continue; }
            if (index < 0 || index >= names.size()) continue;
            final String document = names.get(index);
            int left = Math.round((float)(button.optDouble("x")
                    * studioTabsView.getWidth() / 100.0));
            int top = Math.round((float)((100.0 - button.optDouble("y")
                    - button.optDouble("h")) * studioTabsView.getHeight() / 100.0));
            int width = Math.round((float)(button.optDouble("w")
                    * studioTabsView.getWidth() / 100.0));
            int height = Math.round((float)(button.optDouble("h")
                    * studioTabsView.getHeight() / 100.0));
            if (width <= 0 || height <= 0) continue;
            View hit = new View(this);
            hit.setBackgroundColor(Color.TRANSPARENT);
            hit.setClickable(true);
            hit.setFocusable(true);
            hit.setContentDescription((close ? "Close " : "Open ") + document);
            if (close) hit.setOnClickListener(view -> closeDocument(document));
            else hit.setOnClickListener(view -> switchDocument(document));
            hit.setOnLongClickListener(view -> {
                showDocumentActions(document, view);
                return true;
            });
            FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(
                    width, height, Gravity.TOP | Gravity.LEFT);
            params.leftMargin = left;
            params.topMargin = top;
            studioTabsView.addView(hit, params);
        }
    }

    private String trgQuote(String value) {
        return "\"" + value.replace("\\", "\\\\")
                .replace("\"", "\\\"")
                .replace("\n", " ").replace("\r", " ") + "\"";
    }

    private void showDocumentActions(String name, View anchor) {
        PopupMenu menu = new PopupMenu(this, anchor);
        menu.getMenu().add("Rename file").setOnMenuItemClickListener(item -> {
            renameDocument(name);
            return true;
        });
        menu.getMenu().add("Delete file").setOnMenuItemClickListener(item -> {
            confirmDeleteDocument(name);
            return true;
        });
        menu.getMenu().add("Close tab").setOnMenuItemClickListener(item -> {
            closeDocument(name);
            return true;
        });
        menu.show();
    }

    private void renameDocument(String oldName) {
        if (!openDocuments.containsKey(oldName)) return;
        EditText nameInput = new EditText(this);
        nameInput.setSingleLine(true);
        nameInput.setInputType(InputType.TYPE_CLASS_TEXT);
        nameInput.setText(oldName);
        nameInput.setSelection(nameInput.getText().length());
        nameInput.setHint("src/file.trg");
        new AlertDialog.Builder(this)
                .setTitle("Rename project file")
                .setMessage("Use a project-relative path. The .trg extension is added automatically.")
                .setView(nameInput)
                .setNegativeButton("CANCEL", null)
                .setPositiveButton("RENAME", (dialog, which) -> {
                    try {
                        String newName = normalizeSourceName(nameInput.getText().toString());
                        if (newName.equals(oldName)) return;
                        if (openDocuments.containsKey(newName) || safeProjectFile(newName).exists()) {
                            throw new IOException("A file with that name already exists.");
                        }
                        String contents = oldName.equals(currentDocumentName)
                                ? editor.getText().toString() : openDocuments.get(oldName);
                        saveProjectSource(newName, contents);
                        File oldFile = safeProjectFile(oldName);
                        if (oldFile.exists() && !oldFile.delete()) {
                            safeProjectFile(newName).delete();
                            throw new IOException("Could not remove the old file after renaming.");
                        }
                        LinkedHashMap<String, String> renamed = new LinkedHashMap<>();
                        for (java.util.Map.Entry<String, String> entry : openDocuments.entrySet()) {
                            renamed.put(entry.getKey().equals(oldName) ? newName : entry.getKey(),
                                    entry.getKey().equals(oldName) ? contents : entry.getValue());
                        }
                        openDocuments.clear();
                        openDocuments.putAll(renamed);
                        if (oldName.equals(currentDocumentName)) currentDocumentName = newName;
                        sourceText = contents;
                        scheduleWorkspaceSave();
                        refreshFileTabs();
                        status.setText("Renamed file  |  " + newName);
                    } catch (Exception exception) {
                        showError("Rename failed", exception);
                    }
                })
                .show();
    }

    private void confirmDeleteDocument(String name) {
        new AlertDialog.Builder(this)
                .setTitle("Delete " + new File(name).getName() + "?")
                .setMessage("This moves the project source file to TRG trash. Use Undo to restore it. Closing a tab does not delete it.")
                .setNegativeButton("CANCEL", null)
                .setPositiveButton("DELETE", (dialog, which) -> deleteDocument(name))
                .show();
    }

    private void deleteDocument(String name) {
        try {
            commitPendingTextHistory();
            File target = safeProjectFile(name);
            if (target.exists()) {
                File archived = new File(projectTrashDirectory(), System.currentTimeMillis() + "_" + target.getName());
                if (!target.renameTo(archived)) throw new IOException("Could not move the file to trash.");
                pushHistory(new FileHistoryEntry(target, archived));
            }
            boolean wasOpen = openDocuments.containsKey(name);
            if (wasOpen) openDocuments.remove(name);
            if (name.equals(currentDocumentName)) {
                if (openDocuments.isEmpty()) {
                    currentDocumentName = "src/program.trg";
                    sourceText = "";
                    openDocuments.put(currentDocumentName, sourceText);
                    saveProjectSource(currentDocumentName, sourceText);
                } else {
                    currentDocumentName = openDocuments.keySet().iterator().next();
                    sourceText = openDocuments.get(currentDocumentName);
                }
                editor.setText(sourceText);
                editor.setSelection(0);
            }
            scheduleWorkspaceSave();
            refreshFileTabs();
            status.setText("Deleted project file  |  " + name);
            Toast.makeText(this, "Deleted " + new File(name).getName(), Toast.LENGTH_SHORT).show();
        } catch (Exception exception) {
            showError("Delete failed", exception);
        }
    }

    private void switchDocument(String name) {
        if (!openDocuments.containsKey(name)) return;
        if (editor != null) openDocuments.put(currentDocumentName, editor.getText().toString());
        currentDocumentName = name;
        sourceText = openDocuments.get(name);
        editor.setText(sourceText);
        editor.setSelection(0);
        refreshFileTabs();
        status.setText("Opened  |  " + name);
    }

    private void closeDocument(String name) {
        if (!openDocuments.containsKey(name)) return;
        if (editor != null) openDocuments.put(currentDocumentName, editor.getText().toString());
        try {
            saveProjectSource(name, openDocuments.get(name));
        } catch (IOException exception) {
            showError("Could not save file before closing", exception);
            return;
        }
        openDocuments.remove(name);
        if (openDocuments.isEmpty()) {
            currentDocumentName = "src/program.trg";
            sourceText = "";
            openDocuments.put(currentDocumentName, sourceText);
        } else if (name.equals(currentDocumentName)) {
            currentDocumentName = openDocuments.keySet().iterator().next();
            sourceText = openDocuments.get(currentDocumentName);
        }
        editor.setText(sourceText);
        editor.setSelection(0);
        scheduleWorkspaceSave();
        refreshFileTabs();
        status.setText("Closed " + name + " (saved project files remain available in PROJECT).");
    }

    private void autoOrganizeSource() {
        if (editor == null) return;
        String original = editor.getText().toString();
        String[] lines = original.split("\n", -1);
        StringBuilder formatted = new StringBuilder(original.length() + 32);
        int depth = 0;
        for (int lineIndex = 0; lineIndex < lines.length; lineIndex++) {
            String trimmed = lines[lineIndex].trim();
            if (trimmed.isEmpty()) {
                if (lineIndex < lines.length - 1) formatted.append('\n');
                continue;
            }
            int leadingClosers = 0;
            while (leadingClosers < trimmed.length() && trimmed.charAt(leadingClosers) == ')') leadingClosers++;
            depth = Math.max(0, depth - leadingClosers);
            formatted.append(repeatSpaces(Math.max(0, depth) * 4)).append(trimmed);
            boolean quoted = false;
            boolean escaped = false;
            for (int i = leadingClosers; i < trimmed.length(); i++) {
                char ch = trimmed.charAt(i);
                if (!quoted && ch == '/' && i + 1 < trimmed.length() && trimmed.charAt(i + 1) == '/') break;
                if (escaped) { escaped = false; continue; }
                if (quoted && ch == '\\') { escaped = true; continue; }
                if (ch == '"') { quoted = !quoted; continue; }
                if (quoted) continue;
                if (ch == '(') depth++;
                else if (ch == ')') depth = Math.max(0, depth - 1);
            }
            if (lineIndex < lines.length - 1) formatted.append('\n');
        }
        String result = formatted.toString();
        editor.setText(result);
        editor.setSelection(Math.min(editor.getText().length(), result.length()));
        status.setText("Code organized · indentation normalized.");
    }

    private void cancelEverySchedules() {
        for (Runnable task : scheduledEveryTasks.values()) everyHandler.removeCallbacks(task);
        scheduledEveryTasks.clear();
        everyScheduleSignature = "";
    }

    private void updateEverySchedules(JSONObject state) {
        JSONArray tasks = state.optJSONArray("every");
        String signature = tasks == null ? "[]" : tasks.toString();
        if (signature.equals(everyScheduleSignature)) return;
        cancelEverySchedules();
        everyScheduleSignature = signature;
        if (!showingOutput || tasks == null) return;
        for (int i = 0; i < tasks.length(); i++) {
            JSONObject task = tasks.optJSONObject(i);
            if (task == null) continue;
            int index = task.optInt("index", i);
            long interval = Math.max(1, task.optLong("ms", 1000));
            Runnable ticker = new Runnable() {
                @Override public void run() {
                    if (!showingOutput || !signature.equals(everyScheduleSignature)) return;
                    executor.execute(() -> {
                        String result = nativeRunEvery(index);
                        runOnUiThread(() -> {
                            applyState(result);
                            if (showingOutput && signature.equals(everyScheduleSignature)
                                    && scheduledEveryTasks.get(index) == this) {
                                everyHandler.postDelayed(this, interval);
                            }
                        });
                    });
                }
            };
            scheduledEveryTasks.put(index, ticker);
            everyHandler.postDelayed(ticker, interval);
        }
    }

    private void showProgramPreview() {
        String source = editor != null ? editor.getText().toString() : sourceText;
        sourceText = source;
        activePreviewSource = source;
        cancelEverySchedules();
        showingOutput = true;
        status.setText("Building live preview  |  " + currentDocumentName);
        executor.execute(() -> {
            String result = nativeRun(source);
            runOnUiThread(() -> {
                applyState(result);
                showProgramPreviewDialog();
            });
        });
    }

    private void runPreviewProgram() {
        // Never replay a cached preview snapshot after the user edits the source.
        // The editor buffer is the source of truth for every Run action.
        final String program;
        if (editor != null) {
            program = editor.getText().toString();
            sourceText = program;
            activePreviewSource = program;
            openDocuments.put(currentDocumentName, program);
        } else {
            program = sourceText == null ? "" : sourceText;
            activePreviewSource = program;
        }
        cancelEverySchedules();
        showingOutput = true;
        status.setText("Running preview  |  " + currentDocumentName);
        executor.execute(() -> {
            String result = nativeRun(program);
            runOnUiThread(() -> {
                applyState(result);
                status.setText("Live preview updated  |  " + currentDocumentName);
            });
        });
    }

    private void showProgramPreviewDialog() {
        PreviewView programPreview = new PreviewView(false, false, false);
        JSONObject previewSnapshot;
        try { previewSnapshot = new JSONObject(lastRunState.toString()); }
        catch (JSONException exception) { previewSnapshot = new JSONObject(); }
        programPreview.setState(previewSnapshot);
        Dialog dialog = new Dialog(this);
        programPreviewDialog = dialog;
        activeProgramPreview = programPreview;
        dialog.setOnDismissListener(ignored -> {
            if (programPreviewDialog == dialog) programPreviewDialog = null;
            if (activeProgramPreview == programPreview) activeProgramPreview = null;
            showCodeScreen();
        });

        // The program owns every pixel in fullscreen preview: no Studio chrome or controls.
        FrameLayout fullScreen = new FrameLayout(this);
        fullScreen.setBackgroundColor(Color.rgb(15, 11, 26));
        // The preview owns the entire display, including the former status-bar inset.
        fullScreen.setFitsSystemWindows(false);
        programPreview.setFitsSystemWindows(false);
        fullScreen.addView(programPreview, new FrameLayout.LayoutParams(-1, -1));
        dialog.setContentView(fullScreen);
        dialog.show();
        makeImmersive(dialog);
        if (dialog.getWindow() != null) {
            dialog.getWindow().setLayout(-1, -1);
            if (android.os.Build.VERSION.SDK_INT >= 30) {
                dialog.getWindow().setDecorFitsSystemWindows(false);
                if (android.os.Build.VERSION.SDK_INT >= 29) {
                    dialog.getWindow().setStatusBarContrastEnforced(false);
                    dialog.getWindow().setNavigationBarContrastEnforced(false);
                }
                android.view.WindowInsetsController controller =
                        dialog.getWindow().getInsetsController();
                if (controller != null) {
                    controller.hide(android.view.WindowInsets.Type.statusBars()
                            | android.view.WindowInsets.Type.navigationBars()
                            | android.view.WindowInsets.Type.captionBar());
                    controller.setSystemBarsBehavior(
                            android.view.WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
                }
            } else {
                dialog.getWindow().getDecorView().setSystemUiVisibility(
                        View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                                | View.SYSTEM_UI_FLAG_FULLSCREEN
                                | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                                | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                                | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
            }
        }
    }

    // Receives interleaved stereo PCM directly from the native TRG synthesizer.
    // The final empty chunk drains the stream and releases the output device.
    public synchronized void onTrgAudio(short[] samples, boolean finished) {
        if (finished) {
            AudioTrack track = trgSynthAudioTrack;
            if (track != null) {
                try {
                    final long targetFrames = trgSynthFramesWritten;
                    final long deadline = android.os.SystemClock.elapsedRealtime() + 65000L;
                    while (track.getPlayState() == AudioTrack.PLAYSTATE_PLAYING
                            && (((long) track.getPlaybackHeadPosition()) & 0xffffffffL) < targetFrames
                            && android.os.SystemClock.elapsedRealtime() < deadline) {
                        try { Thread.sleep(4L); }
                        catch (InterruptedException interrupted) {
                            Thread.currentThread().interrupt();
                            break;
                        }
                    }
                    track.stop();
                } catch (IllegalStateException ignored) {
                } finally {
                    track.release();
                    trgSynthAudioTrack = null;
                    trgSynthFramesWritten = 0L;
                }
            }
            return;
        }
        if (samples == null || samples.length == 0) return;
        if (trgSynthAudioTrack == null) {
            int minimum = AudioTrack.getMinBufferSize(44100, AudioFormat.CHANNEL_OUT_STEREO,
                    AudioFormat.ENCODING_PCM_16BIT);
            if (minimum <= 0) throw new IllegalStateException("Android audio output is unavailable");
            int bufferBytes = Math.max(minimum * 2, 16384);
            trgSynthAudioTrack = new AudioTrack(AudioManager.STREAM_MUSIC, 44100,
                    AudioFormat.CHANNEL_OUT_STEREO, AudioFormat.ENCODING_PCM_16BIT,
                    bufferBytes, AudioTrack.MODE_STREAM);
            if (trgSynthAudioTrack.getState() != AudioTrack.STATE_INITIALIZED) {
                trgSynthAudioTrack.release();
                trgSynthAudioTrack = null;
                throw new IllegalStateException("Could not initialize Android audio output");
            }
            trgSynthFramesWritten = 0L;
            trgSynthAudioTrack.play();
        }
        int offset = 0;
        while (offset < samples.length) {
            int written = trgSynthAudioTrack.write(samples, offset, samples.length - offset,
                    AudioTrack.WRITE_BLOCKING);
            if (written <= 0) throw new IllegalStateException("Android audio stream stopped");
            offset += written;
        }
        trgSynthFramesWritten += samples.length / 2L;
    }

    private void displayTrgMedia(String action) {
        String[] parts = action.split(":", 3);
        if (parts.length != 3) { showError("Media command failed", new IllegalArgumentException("Expected media type and file path.")); return; }
        String type = parts[1].toLowerCase(Locale.ROOT);
        File file = new File(parts[2]);
        if (!file.isFile()) { showError("Media file not found", new IllegalArgumentException(file.getPath())); return; }
        Uri uri = Uri.fromFile(file);
        if (type.equals("show_image")) {
            ImageView image = new ImageView(this);
            image.setImageURI(uri);
            image.setAdjustViewBounds(true);
            image.setScaleType(ImageView.ScaleType.FIT_CENTER);
            showFullScreenContent(image, () -> {});
        } else if (type.equals("play_video")) {
            VideoView video = new VideoView(this);
            video.setVideoURI(uri);
            MediaController controls = new MediaController(this);
            controls.setAnchorView(video);
            video.setMediaController(controls);
            video.setOnPreparedListener(player -> video.start());
            showFullScreenContent(video, video::stopPlayback);
        } else if (type.equals("play_audio")) {
            if (activeAudio != null) { activeAudio.release(); activeAudio = null; }
            activeAudio = MediaPlayer.create(this, uri);
            if (activeAudio == null) { showError("Audio could not be opened", new IllegalArgumentException(file.getName())); return; }
            MediaPlayer player = activeAudio;
            AlertDialog dialog = new AlertDialog.Builder(this).setTitle(file.getName())
                    .setMessage("Playing audio from the TRG project folder.")
                    .setPositiveButton("Close", null).create();
            dialog.setOnDismissListener(ignored -> {
                if (activeAudio == player) { player.release(); activeAudio = null; }
            });
            dialog.show();
            player.start();
        }
    }

    private void displayWebAssembly(String path) {
        File module = new File(path);
        if (!module.isFile() || !module.getName().toLowerCase(Locale.ROOT).endsWith(".wasm")) {
            showError("WebAssembly module not found", new IllegalArgumentException(path));
            return;
        }
        try {
            byte[] bytes = java.nio.file.Files.readAllBytes(module.toPath());
            String encoded = Base64.encodeToString(bytes, Base64.NO_WRAP);
            String html = "<!doctype html><meta name='viewport' content='width=device-width,initial-scale=1'>"
                    + "<body style='margin:0;background:#111;color:#eee;font:16px sans-serif;padding:20px'>"
                    + "<h2>TRG WebAssembly</h2><p>" + module.getName() + "</p><pre id='status'>Loading module…</pre>"
                    + "<script>try{const b=Uint8Array.from(atob('" + encoded + "'),c=>c.charCodeAt(0));"
                    + "WebAssembly.instantiate(b,{env:{}}).then(r=>{window.trgWasm=r.instance;"
                    + "document.getElementById('status').textContent='Module loaded and its start function ran.';})"
                    + ".catch(e=>document.getElementById('status').textContent='Module error: '+e); }"
                    + "catch(e){document.getElementById('status').textContent='Module error: '+e}</script></body>";
            WebView web = new WebView(this);
            WebSettings settings = web.getSettings();
            settings.setJavaScriptEnabled(true);
            settings.setAllowFileAccess(false);
            web.loadDataWithBaseURL("https://localhost/", html, "text/html", "UTF-8", null);
            showFullScreenWebContent(web);
        } catch (Exception exception) {
            showError("Could not load WebAssembly module", exception);
        }
    }

    private void displayWebPage(String html) {
        WebView web = new WebView(this);
        web.getSettings().setJavaScriptEnabled(true);
        web.getSettings().setAllowFileAccess(false);
        web.loadDataWithBaseURL("https://localhost/", html, "text/html", "UTF-8", null);
        showFullScreenWebContent(web);
    }

    private void showFullScreenWebContent(WebView web) {
        showFullScreenContent(web, web::destroy);
    }

    private void showFullScreenContent(View mainContent, Runnable onDismiss) {
        FrameLayout content = new FrameLayout(this);
        content.addView(mainContent, new FrameLayout.LayoutParams(-1, -1));
        Dialog dialog = new Dialog(this);
        programPreviewDialog = dialog;
        dialog.setOnDismissListener(ignored -> {
            onDismiss.run();
            if (programPreviewDialog == dialog) programPreviewDialog = null;
        });
        dialog.setContentView(content);
        dialog.show();
        makeImmersive(dialog);
    }

    private void makeImmersive(Dialog dialog) {
        if (dialog.getWindow() == null) return;
        android.view.Window window = dialog.getWindow();
        window.setLayout(-1, -1);
        window.setBackgroundDrawable(new android.graphics.drawable.ColorDrawable(
                Color.rgb(15, 11, 26)));
        // Remove any inherited translucent-bar treatment and lay content behind
        // the system-bar regions instead of reserving a blank inset at the top.
        window.clearFlags(WindowManager.LayoutParams.FLAG_TRANSLUCENT_STATUS
                | WindowManager.LayoutParams.FLAG_TRANSLUCENT_NAVIGATION);
        window.addFlags(WindowManager.LayoutParams.FLAG_DRAWS_SYSTEM_BAR_BACKGROUNDS
                | WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS);
        window.getDecorView().setFitsSystemWindows(false);
        if (android.os.Build.VERSION.SDK_INT >= 28) {
            WindowManager.LayoutParams attrs = window.getAttributes();
            attrs.layoutInDisplayCutoutMode =
                    WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            window.setAttributes(attrs);
        }
        window.setStatusBarColor(Color.TRANSPARENT);
        window.setNavigationBarColor(Color.TRANSPARENT);
        // Do not let Android add a contrast-protection scrim over the top of
        // fullscreen TRG previews. The preview must own the complete canvas.
        if (android.os.Build.VERSION.SDK_INT >= 29) {
            window.setStatusBarContrastEnforced(false);
            window.setNavigationBarContrastEnforced(false);
        }
        if (android.os.Build.VERSION.SDK_INT >= 30) {
            window.setDecorFitsSystemWindows(false);
            android.view.WindowInsetsController controller = window.getInsetsController();
            if (controller != null) {
                controller.hide(android.view.WindowInsets.Type.statusBars()
                        | android.view.WindowInsets.Type.navigationBars());
                controller.setSystemBarsBehavior(
                        android.view.WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
            }
        } else {
            window.getDecorView().setSystemUiVisibility(
                    View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                            | View.SYSTEM_UI_FLAG_FULLSCREEN
                            | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                            | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                            | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                            | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
        }
    }

    private void updateLineNumbers(CharSequence source) {
        if (lineNumbers == null || source == null) return;
        android.text.Layout editorLayout = editor == null ? null : editor.getLayout();
        if (editorLayout == null || editorLayout.getText().length() != source.length()
                || editorLayout.getLineCount() == 0) {
            // During IME resize Android temporarily invalidates EditText's Layout.
            // Keep the last correct visual-row map rather than replacing it with
            // plain source-line numbers (which causes the gutter to jump to 1).
            if (editor != null) editor.postOnAnimation(() -> {
                if (editor != null && editor.getLayout() != null)
                    updateLineNumbers(editor.getText());
            });
            return;
        }
        StringBuilder numbers = new StringBuilder(Math.max(8, source.length() / 8));
        if (editorLayout != null && editorLayout.getLineCount() > 0) {
            // Give every visible editor row a gutter label. When a long source
            // line wraps, repeat its source line number on each continuation
            // row; only an actual newline advances the source line number.
            int sourceLineNumber = 1;
            for (int visualLine = 0; visualLine < editorLayout.getLineCount(); visualLine++) {
                if (visualLine > 0) numbers.append('\n');
                int lineStart = editorLayout.getLineStart(visualLine);
                boolean startsNewSourceLine = visualLine == 0 || lineStart == 0
                        || (lineStart > 0 && source.charAt(Math.min(lineStart - 1,
                                source.length() - 1)) == '\n');
                if (startsNewSourceLine && visualLine > 0) sourceLineNumber++;
                numbers.append(editorBreakpoints.contains(sourceLineNumber)
                        ? ("●" + sourceLineNumber) : String.valueOf(sourceLineNumber));
            }
        }
        if (numbers.length() == 0) numbers.append('1');
        int widestDigits = Math.max(1, String.valueOf(Math.max(1, source.toString().split("\n", -1).length)).length());
        lineNumbers.setTextSize(widestDigits >= 3 ? Math.max(9f, editorFontSize * 0.78f)
                : widestDigits == 2 ? Math.max(10f, editorFontSize * 0.9f) : editorFontSize);
        if (editor != null) {
            lineNumbers.setTypeface(editor.getTypeface());
            lineNumbers.setLineSpacing(editor.getLineSpacingExtra(), editor.getLineSpacingMultiplier());
        }
        android.view.ViewGroup.LayoutParams gutterParams = lineNumbers.getLayoutParams();
        if (gutterParams != null) {
            gutterParams.width = dp(24 + widestDigits * (widestDigits >= 3 ? 8 : 9));
            lineNumbers.setLayoutParams(gutterParams);
        }
        lineNumbers.invalidate();
    }

    private void applyEditorHighlighting(Editable source) {
        if (source == null || formattingEditor) return;
        formattingEditor = true;
        try {
            for (ForegroundColorSpan span : source.getSpans(0, source.length(), ForegroundColorSpan.class)) {
                source.removeSpan(span);
            }
            for (UnderlineSpan span : source.getSpans(0, source.length(), UnderlineSpan.class)) {
                source.removeSpan(span);
            }
            String text = source.toString();
            HashSet<String> knownCommands = new HashSet<>(BASE_COMMANDS);
            for (String sourceLine : text.split("\n")) {
                String[] declaration = sourceLine.trim().split("\\s+");
                if (declaration.length >= 2 && declaration[0].equalsIgnoreCase("define")) knownCommands.add(declaration[1].toLowerCase(Locale.ROOT));
                if (declaration.length >= 2 && (declaration[0].equalsIgnoreCase("block")
                        || declaration[0].equalsIgnoreCase("sprite") || declaration[0].equalsIgnoreCase("image")
                        || declaration[0].equalsIgnoreCase("button") || declaration[0].equalsIgnoreCase("new"))) {
                    if (declaration[0].equalsIgnoreCase("block")) {
                        for (int i = 1; i + 1 < declaration.length; i++) {
                            if (declaration[i].equalsIgnoreCase("name")) knownCommands.add(declaration[i + 1].toLowerCase(Locale.ROOT));
                        }
                    } else if (declaration[0].equalsIgnoreCase("new")) knownCommands.add(declaration[2 < declaration.length ? 2 : 1].toLowerCase(Locale.ROOT));
                    else knownCommands.add(declaration[1].toLowerCase(Locale.ROOT));
                }
            }
            int lineStart = 0;
            while (lineStart < text.length()) {
                int lineEnd = text.indexOf('\n', lineStart);
                if (lineEnd < 0) lineEnd = text.length();
                String line = text.substring(lineStart, lineEnd);
                String trimmed = line.trim();
            int leading = 0;
            while (leading < line.length() && Character.isWhitespace(line.charAt(leading))) leading++;
                int comment = line.indexOf("//");
                if (comment >= 0) source.setSpan(new ForegroundColorSpan(Color.rgb(150, 128, 180)),
                        lineStart + comment, lineEnd, Spannable.SPAN_EXCLUSIVE_EXCLUSIVE);
                int quote = -1;
                boolean escaped = false;
                for (int i = 0; i < line.length(); i++) {
                    char c = line.charAt(i);
                    if (quote >= 0) {
                        if (!escaped && c == '"') {
                            source.setSpan(new ForegroundColorSpan(Color.rgb(214, 173, 121)),
                                    lineStart + quote, lineStart + i + 1, Spannable.SPAN_EXCLUSIVE_EXCLUSIVE);
                            quote = -1;
                        }
                        escaped = !escaped && c == '\\';
                    } else if (c == '"') { quote = i; escaped = false; }
                }
                if (quote >= 0) source.setSpan(new ForegroundColorSpan(Color.rgb(214, 173, 121)),
                        lineStart + quote, lineEnd, Spannable.SPAN_EXCLUSIVE_EXCLUSIVE);
                int wordEnd = leading;
                while (wordEnd < line.length() && (Character.isLetterOrDigit(line.charAt(wordEnd)) || line.charAt(wordEnd) == '_')) wordEnd++;
                // This is a highlighter, not the TRG parser. An incomplete keyword list
                // must never label a valid command as invalid. Only color recognized
                // commands; real syntax errors are reported by the compiler when Run is pressed.
                if (wordEnd > leading && knownCommands.contains(line.substring(leading, wordEnd).toLowerCase(Locale.ROOT))) {
                    source.setSpan(new ForegroundColorSpan(Color.rgb(190, 155, 255)), lineStart + leading, lineStart + wordEnd,
                            Spannable.SPAN_EXCLUSIVE_EXCLUSIVE);
                }
                lineStart = lineEnd + 1;
            }
            java.util.regex.Matcher numberMatcher = NUMBER_PATTERN.matcher(text);
            while (numberMatcher.find()) source.setSpan(new ForegroundColorSpan(Color.rgb(141, 190, 235)),
                    numberMatcher.start(), numberMatcher.end(), Spannable.SPAN_EXCLUSIVE_EXCLUSIVE);
        } finally {
            formattingEditor = false;
        }
    }

    private static String repeatSpaces(int count) {
        StringBuilder result = new StringBuilder(Math.max(0, count));
        for (int i = 0; i < count; i++) result.append(' ');
        return result.toString();
    }

    @Override
    public void onBackPressed() {
        if (settingsScreen != null) {
            closeSettingsScreen();
            return;
        }
        if (studioMenuDialog != null) {
            closeStudioMenu(null);
            return;
        }
        if (showingOutput) {
            showCodeScreen();
            return;
        }
        super.onBackPressed();
    }

    private void runButton(int index) {
        String actionName = activeProgramPreview == null ? "" : activeProgramPreview.buttonName(index);
        boolean syncHierarchySelection = activeProgramPreview != null && activeProgramPreview.editor3D
                && ("tab_hierarchy".equals(actionName) || "hierarchy_item".equals(actionName));
        nativeSetMobileInput("mobile_tap", "press");
        executor.execute(() -> {
            String result = nativeClickButton(index);
            if (syncHierarchySelection) {
                try {
                    JSONObject next = new JSONObject(result);
                    JSONArray labels = next.optJSONArray("texts");
                    if (labels != null) for (int i = 0; i < labels.length(); i++) {
                        JSONObject label = labels.optJSONObject(i);
                        if (label == null || !"model_label".equals(label.optString("name"))) continue;
                        String selected = label.optString("value");
                        if (selected.endsWith(" (Selected)"))
                            selected = selected.substring(0, selected.length() - " (Selected)".length());
                        if (!selected.isEmpty() && !selected.startsWith("No "))
                            result = nativeSetEditorSelection(selected);
                        break;
                    }
                } catch (JSONException ignored) { }
            }
            nativeSetMobileInput("mobile_tap", "released");
            String finalResult = result;
            runOnUiThread(() -> applyState(finalResult));
        });
    }

    private void applyState(String rawState) {
        try {
            JSONObject state = new JSONObject(rawState);
            lastRunState = state;
            updateEverySchedules(state);
            if (activeProgramPreview != null) activeProgramPreview.setState(state);
            if (runtimeOutputPreview != null) {
                runtimeOutputPreview.setState(state);
                // A previous Studio/menu screen must never leak into a plain
                // console program. Only show the canvas when this source imports UI.
                boolean visual = sourceDeclaresUi(editor != null ? editor.getText().toString() : sourceText);
                runtimeOutputPreview.setVisibility(visual ? View.VISIBLE : View.GONE);
                if (runtimeOutputScroll != null) runtimeOutputScroll.setLayoutParams(new LinearLayout.LayoutParams(-1, visual ? dp(84) : 0, visual ? 0 : 1));
            }
            String programOutput = state.optString("output");
            output.setText(programOutput);
            boolean hasProgramOutput = !programOutput.trim().isEmpty() || state.optInt("errors") > 0;
            if (runtimeOutputScroll != null) {
                runtimeOutputScroll.setVisibility(hasProgramOutput ? View.VISIBLE : View.GONE);
                android.view.ViewGroup.LayoutParams outputParams = runtimeOutputScroll.getLayoutParams();
                outputParams.height = hasProgramOutput ? dp(84) : 0;
                runtimeOutputScroll.setLayoutParams(outputParams);
            }
            lastRunError = "";
            if (state.optInt("errors") > 0) {
                String[] lines = state.optString("output").split("\\R");
                lastRunError = "";
                for (String line : lines) if (line.startsWith("ERROR")) { lastRunError = line; break; }
                status.setText("Error: " + state.optInt("errors") + " issue(s)");
            } else if (!showingOutput) {
                status.setText("Ready  |  TRG C++ interpreter");
            } else if (state.optJSONArray("every") != null && state.optJSONArray("every").length() > 0) {
                status.setText("Running  |  repeating game/update code");
            } else {
                status.setText("Running  |  " + currentDocumentName);
            }
            if (!toolbarInitialized) {
                preview.setState(state);
                toolbarInitialized = true;
            }
        } catch (JSONException exception) {
            status.setText("Could not read the interpreter result.");
            output.setText("Interpreter response error: " + exception.getMessage());
        }
    }


    private static String trgControlForAndroidKey(int keyCode) {
        if (keyCode >= android.view.KeyEvent.KEYCODE_A && keyCode <= android.view.KeyEvent.KEYCODE_Z)
            return "key_" + (char) ('a' + keyCode - android.view.KeyEvent.KEYCODE_A);
        if (keyCode >= android.view.KeyEvent.KEYCODE_0 && keyCode <= android.view.KeyEvent.KEYCODE_9)
            return "key_" + (char) ('0' + keyCode - android.view.KeyEvent.KEYCODE_0);
        if (keyCode >= android.view.KeyEvent.KEYCODE_F1 && keyCode <= android.view.KeyEvent.KEYCODE_F12)
            return "key_f" + (keyCode - android.view.KeyEvent.KEYCODE_F1 + 1);
        switch (keyCode) {
            case android.view.KeyEvent.KEYCODE_SPACE: return "key_space";
            case android.view.KeyEvent.KEYCODE_ENTER: return "key_enter";
            case android.view.KeyEvent.KEYCODE_ESCAPE: return "key_escape";
            case android.view.KeyEvent.KEYCODE_TAB: return "key_tab";
            case android.view.KeyEvent.KEYCODE_SHIFT_LEFT:
            case android.view.KeyEvent.KEYCODE_SHIFT_RIGHT: return "key_shift";
            case android.view.KeyEvent.KEYCODE_CTRL_LEFT:
            case android.view.KeyEvent.KEYCODE_CTRL_RIGHT: return "key_control";
            case android.view.KeyEvent.KEYCODE_ALT_LEFT:
            case android.view.KeyEvent.KEYCODE_ALT_RIGHT: return "key_alt";
            case android.view.KeyEvent.KEYCODE_DPAD_LEFT: return "key_left";
            case android.view.KeyEvent.KEYCODE_DPAD_RIGHT: return "key_right";
            case android.view.KeyEvent.KEYCODE_DPAD_UP: return "key_up";
            case android.view.KeyEvent.KEYCODE_DPAD_DOWN: return "key_down";
            case android.view.KeyEvent.KEYCODE_DEL: return "key_backspace";
            case android.view.KeyEvent.KEYCODE_FORWARD_DEL: return "key_delete";
            case android.view.KeyEvent.KEYCODE_MOVE_HOME: return "key_home";
            case android.view.KeyEvent.KEYCODE_MOVE_END: return "key_end";
            case android.view.KeyEvent.KEYCODE_PAGE_UP: return "key_page_up";
            case android.view.KeyEvent.KEYCODE_PAGE_DOWN: return "key_page_down";
            case android.view.KeyEvent.KEYCODE_BUTTON_A: return "controller_a";
            case android.view.KeyEvent.KEYCODE_BUTTON_B: return "controller_b";
            case android.view.KeyEvent.KEYCODE_BUTTON_X: return "controller_x";
            case android.view.KeyEvent.KEYCODE_BUTTON_Y: return "controller_y";
            case android.view.KeyEvent.KEYCODE_BUTTON_L1: return "controller_lb";
            case android.view.KeyEvent.KEYCODE_BUTTON_R1: return "controller_rb";
            case android.view.KeyEvent.KEYCODE_BUTTON_L2: return "controller_lt";
            case android.view.KeyEvent.KEYCODE_BUTTON_R2: return "controller_rt";
            case android.view.KeyEvent.KEYCODE_BUTTON_THUMBL: return "controller_left_stick";
            case android.view.KeyEvent.KEYCODE_BUTTON_THUMBR: return "controller_right_stick";
            case android.view.KeyEvent.KEYCODE_BUTTON_START: return "controller_start";
            case android.view.KeyEvent.KEYCODE_BUTTON_SELECT: return "controller_back";
            case android.view.KeyEvent.KEYCODE_BUTTON_1: return "mobile_button_1";
            case android.view.KeyEvent.KEYCODE_BUTTON_2: return "mobile_button_2";
            case android.view.KeyEvent.KEYCODE_BUTTON_3: return "mobile_button_3";
            case android.view.KeyEvent.KEYCODE_BUTTON_4: return "mobile_button_4";
            case android.view.KeyEvent.KEYCODE_BUTTON_5: return "mobile_button_5";
            case android.view.KeyEvent.KEYCODE_BUTTON_6: return "mobile_button_6";
            case android.view.KeyEvent.KEYCODE_BUTTON_7: return "mobile_button_7";
            case android.view.KeyEvent.KEYCODE_BUTTON_8: return "mobile_button_8";
            default: return "";
        }
    }

    private static float[] trgApplyStickDeadzone(float x, float y) {
        float magnitude = (float) Math.hypot(x, y);
        final float deadzone = 0.18f;
        if (magnitude <= deadzone) return new float[]{0f, 0f};
        float scaled = Math.min(1f, (magnitude - deadzone) / (1f - deadzone));
        float factor = scaled / magnitude;
        return new float[]{Math.max(-1f, Math.min(1f, x * factor)),
                Math.max(-1f, Math.min(1f, y * factor))};
    }

    private static String trgControllerDpadForAndroidKey(int keyCode) {
        switch (keyCode) {
            case android.view.KeyEvent.KEYCODE_DPAD_UP: return "controller_dpad_up";
            case android.view.KeyEvent.KEYCODE_DPAD_DOWN: return "controller_dpad_down";
            case android.view.KeyEvent.KEYCODE_DPAD_LEFT: return "controller_dpad_left";
            case android.view.KeyEvent.KEYCODE_DPAD_RIGHT: return "controller_dpad_right";
            default: return "";
        }
    }

    private static float trgTriggerAxis(MotionEvent event, int primary, int fallback) {
        float value = event.getAxisValue(primary);
        if (Math.abs(value) < 0.0001f) value = event.getAxisValue(fallback);
        return value < 0f ? (value + 1f) * 0.5f : Math.min(1f, value);
    }

    @Override
    public boolean dispatchKeyEvent(android.view.KeyEvent event) {
        String control = trgControlForAndroidKey(event.getKeyCode());
        if (!control.isEmpty() && (event.getAction() == android.view.KeyEvent.ACTION_DOWN ||
                event.getAction() == android.view.KeyEvent.ACTION_UP)) {
            String state = event.getAction() == android.view.KeyEvent.ACTION_DOWN ? "press" : "released";
            nativeSetMobileInput(control, state);
            String dpad = trgControllerDpadForAndroidKey(event.getKeyCode());
            if (!dpad.isEmpty()) nativeSetMobileInput(dpad, state);
            if (control.startsWith("controller_") || !dpad.isEmpty())
                nativeSetMobileInput("controller_connected", "press");
        }
        return super.dispatchKeyEvent(event);
    }

    @Override
    public boolean dispatchGenericMotionEvent(MotionEvent event) {
        if ((event.getSource() & android.view.InputDevice.SOURCE_JOYSTICK) ==
                android.view.InputDevice.SOURCE_JOYSTICK && event.getAction() == MotionEvent.ACTION_MOVE) {
            float[] left = trgApplyStickDeadzone(event.getAxisValue(MotionEvent.AXIS_X),
                    -event.getAxisValue(MotionEvent.AXIS_Y));
            float rightX = event.getAxisValue(MotionEvent.AXIS_RX);
            float rightY = event.getAxisValue(MotionEvent.AXIS_RY);
            if (Math.abs(rightX) < 0.0001f) rightX = event.getAxisValue(MotionEvent.AXIS_Z);
            if (Math.abs(rightY) < 0.0001f) rightY = event.getAxisValue(MotionEvent.AXIS_RZ);
            float[] right = trgApplyStickDeadzone(rightX, -rightY);
            nativeSetMobileAxis("controller_left_stick_x", left[0]);
            nativeSetMobileAxis("controller_left_stick_y", left[1]);
            nativeSetMobileAxis("controller_right_stick_x", right[0]);
            nativeSetMobileAxis("controller_right_stick_y", right[1]);
            nativeSetMobileAxis("controller_left_stick_magnitude", (float) Math.hypot(left[0], left[1]));
            nativeSetMobileAxis("controller_right_stick_magnitude", (float) Math.hypot(right[0], right[1]));
            nativeSetMobileAxis("controller_left_trigger", trgTriggerAxis(event, MotionEvent.AXIS_LTRIGGER, MotionEvent.AXIS_BRAKE));
            nativeSetMobileAxis("controller_right_trigger", trgTriggerAxis(event, MotionEvent.AXIS_RTRIGGER, MotionEvent.AXIS_GAS));
            nativeSetMobileInput("controller_connected", "press");
        }
        return super.dispatchGenericMotionEvent(event);
    }

    private static String decodeAndroidArgument(String value) {
        return Uri.decode(value == null ? "" : value);
    }

    public void registerTrgAdProvider(String name, TrgMonetization.AdProvider provider) {
        if (trgMonetization != null) trgMonetization.registerProvider(name, provider);
    }

    public String queryTrgAndroid(String query) {
        if (query == null) return "";
        String[] parts = query.split("\\|", -1);
        String operation = parts.length == 0 ? "" : parts[0];
        String argument = parts.length > 1 ? decodeAndroidArgument(parts[1]) : "";
        if ("monetize".equals(operation))
            return trgMonetization == null ? "error:monetization_unavailable" : trgMonetization.execute(query);
        try {
            if ("apps".equals(operation)) {
                Intent launcher = new Intent(Intent.ACTION_MAIN);
                launcher.addCategory(Intent.CATEGORY_LAUNCHER);
                List<ResolveInfo> apps = getPackageManager().queryIntentActivities(launcher, 0);
                java.util.Collections.sort(apps, (a, b) ->
                        String.valueOf(a.loadLabel(getPackageManager())).compareToIgnoreCase(
                                String.valueOf(b.loadLabel(getPackageManager()))));
                StringBuilder result = new StringBuilder();
                HashSet<String> seen = new HashSet<>();
                for (ResolveInfo app : apps) {
                    String packageName = app.activityInfo == null ? "" : app.activityInfo.packageName;
                    if (packageName.isEmpty() || !seen.add(packageName)) continue;
                    if (result.length() > 0) result.append("\n");
                    result.append(app.loadLabel(getPackageManager())).append("  [").append(packageName).append("]");
                }
                return result.toString();
            }
            if ("installed".equals(operation))
                return getPackageManager().getLaunchIntentForPackage(argument) != null ? "true" : "false";
            if ("accessibility_status".equals(operation))
                return "disabled (TRG Studio does not request Accessibility access)";
            if ("device".equals(operation))
                return Build.MANUFACTURER + " " + Build.MODEL + " | Android " + Build.VERSION.RELEASE +
                        " | API " + Build.VERSION.SDK_INT;
            if ("battery".equals(operation)) {
                BatteryManager battery = (BatteryManager) getSystemService(BATTERY_SERVICE);
                return battery == null ? "-1" : String.valueOf(
                        battery.getIntProperty(BatteryManager.BATTERY_PROPERTY_CAPACITY));
            }
            if ("foreground".equals(operation) || "events".equals(operation))
                return "Disabled: TRG Studio does not collect other apps' usage or activity history.";
        } catch (Exception exception) { return "ERROR: " + exception.getMessage(); }
        return "";
    }

    private void postAndroidNotification(String title, String message) {
        NotificationManager manager = (NotificationManager) getSystemService(NOTIFICATION_SERVICE);
        if (manager == null) return;
        String channelId = "trg_script_notifications";
        if (Build.VERSION.SDK_INT >= 26) {
            manager.createNotificationChannel(new NotificationChannel(channelId, "TRG notifications",
                    NotificationManager.IMPORTANCE_DEFAULT));
        }
        Notification.Builder builder = Build.VERSION.SDK_INT >= 26
                ? new Notification.Builder(this, channelId) : new Notification.Builder(this);
        builder.setSmallIcon(android.R.drawable.ic_dialog_info).setContentTitle(title)
                .setContentText(message).setAutoCancel(true);
        manager.notify((int) (System.currentTimeMillis() & 0x7fffffff), builder.build());
    }

    private void handleAndroidAction(String payload) {
        String[] parts = payload.split("\\|", -1);
        String operation = parts.length > 0 ? parts[0] : "";
        String first = parts.length > 1 ? decodeAndroidArgument(parts[1]) : "";
        String second = parts.length > 2 ? decodeAndroidArgument(parts[2]) : "";
        try {
            switch (operation) {
                case "open": {
                    Intent launch = getPackageManager().getLaunchIntentForPackage(first);
                    if (launch == null) Toast.makeText(this, "App not found or not launchable: " + first,
                            Toast.LENGTH_LONG).show();
                    else { launch.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK); startActivity(launch); }
                    break;
                }
                case "notification":
                    if (Build.VERSION.SDK_INT >= 33 && checkSelfPermission("android.permission.POST_NOTIFICATIONS")
                            != PackageManager.PERMISSION_GRANTED) {
                        pendingAndroidNotificationTitle = first;
                        pendingAndroidNotificationMessage = second;
                        requestPermissions(new String[]{"android.permission.POST_NOTIFICATIONS"}, REQUEST_POST_NOTIFICATIONS);
                        Toast.makeText(this, "Allow notifications, then run the command again.",
                                Toast.LENGTH_LONG).show();
                    } else postAndroidNotification(first, second);
                    break;
                case "popup":
                    new AlertDialog.Builder(this).setTitle(first).setMessage(second)
                            .setPositiveButton("OK", null).show();
                    break;
                case "text":
                    Toast.makeText(this, first, Toast.LENGTH_LONG).show();
                    break;
                case "install": {
                    Intent picker = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                    picker.addCategory(Intent.CATEGORY_OPENABLE);
                    picker.setType("application/vnd.android.package-archive");
                    startActivityForResult(picker, REQUEST_INSTALL_APK);
                    break;
                }
                case "uninstall":
                    if (!first.isEmpty()) startActivity(new Intent(Intent.ACTION_DELETE, Uri.parse("package:" + first)));
                    break;
                case "settings":
                case "manage":
                    if (!first.isEmpty()) startActivity(new Intent(Settings.ACTION_APPLICATION_DETAILS_SETTINGS,
                            Uri.parse("package:" + first)));
                    break;
                case "terminate":
                    if (!first.isEmpty()) {
                        Toast.makeText(this, "Android does not let ordinary apps force-stop other apps. Use Force stop on the App info screen.", Toast.LENGTH_LONG).show();
                        startActivity(new Intent(Settings.ACTION_APPLICATION_DETAILS_SETTINGS,
                                Uri.parse("package:" + first)));
                    }
                    break;
                case "usage_access":
                    Toast.makeText(this, "App-usage monitoring is disabled in TRG Studio to protect privacy.", Toast.LENGTH_LONG).show();
                    break;
                case "accessibility_settings":
                    Toast.makeText(this, "Accessibility automation is disabled in TRG Studio to protect device privacy.", Toast.LENGTH_LONG).show();
                    break;
                case "tap":
                case "swipe":
                case "global_action":
                case "accessibility_click":
                case "accessibility_set_text":
                    Toast.makeText(this, "Accessibility automation is disabled in TRG Studio to protect device privacy.", Toast.LENGTH_LONG).show();
                    break;
                case "close":
                    if (programPreviewDialog != null) programPreviewDialog.dismiss();
                    finish();
                    break;
                default:
                    Toast.makeText(this, "Unknown Android operation: " + operation, Toast.LENGTH_SHORT).show();
                    break;
            }
        } catch (Exception exception) {
            Toast.makeText(this, "Android operation failed: " + exception.getMessage(), Toast.LENGTH_LONG).show();
        }
    }

    private boolean sourceDeclaresUi(String source) {
        if (source == null || source.isEmpty()) return false;
        return java.util.regex.Pattern.compile("(?i)\\badd\\s*\\(\\s*(?:ui|all)\\s*\\)")
                .matcher(source).find();
    }

    private boolean hasRenderableOutput(JSONObject state) {
        return (state.optJSONArray("blocks") != null && state.optJSONArray("blocks").length() > 0) ||
                (state.optJSONArray("joysticks") != null && state.optJSONArray("joysticks").length() > 0) ||
                (state.optJSONArray("particles") != null && state.optJSONArray("particles").length() > 0) ||
                (state.optJSONArray("sprites") != null && state.optJSONArray("sprites").length() > 0) ||
                (state.optJSONArray("buttons") != null && state.optJSONArray("buttons").length() > 0) ||
                (state.optJSONArray("texts") != null && state.optJSONArray("texts").length() > 0) ||
                (state.optJSONArray("models") != null && state.optJSONArray("models").length() > 0) ||
                (state.optJSONArray("pixel_buffers") != null && state.optJSONArray("pixel_buffers").length() > 0);
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (requestCode == REQUEST_POST_NOTIFICATIONS && grantResults.length > 0 &&
                grantResults[0] == PackageManager.PERMISSION_GRANTED) {
            postAndroidNotification(pendingAndroidNotificationTitle, pendingAndroidNotificationMessage);
            pendingAndroidNotificationTitle = "";
            pendingAndroidNotificationMessage = "";
        }
    }

    public String requestTrgInput(String prompt) {
        CountDownLatch completed = new CountDownLatch(1);
        String[] answer = new String[1];
        runOnUiThread(() -> {
            if (trgInputRow == null || trgInputField == null || trgInputSubmit == null) {
                completed.countDown();
                return;
            }
            trgInputPrompt.setText(prompt == null ? "" : prompt);
            trgInputField.setText("");
            trgInputRow.setVisibility(View.VISIBLE);
            trgInputSubmit.setOnClickListener(view -> {
                if (completed.getCount() == 0) return;
                answer[0] = trgInputField.getText().toString();
                completed.countDown();
                InputMethodManager keyboard = (InputMethodManager) getSystemService(INPUT_METHOD_SERVICE);
                if (keyboard != null) keyboard.hideSoftInputFromWindow(trgInputField.getWindowToken(), 0);
                trgInputRow.setVisibility(View.GONE);
            });
            trgInputField.setOnEditorActionListener((view, actionId, event) -> {
                if (actionId == android.view.inputmethod.EditorInfo.IME_ACTION_DONE ||
                        (event != null && event.getKeyCode() == android.view.KeyEvent.KEYCODE_ENTER &&
                         event.getAction() == android.view.KeyEvent.ACTION_UP)) {
                    trgInputSubmit.performClick();
                    return true;
                }
                return false;
            });
            trgInputField.requestFocus();
            InputMethodManager keyboard = (InputMethodManager) getSystemService(INPUT_METHOD_SERVICE);
            if (keyboard != null) keyboard.showSoftInput(trgInputField, InputMethodManager.SHOW_IMPLICIT);
            runtimeOutputScroll.post(() -> runtimeOutputScroll.fullScroll(View.FOCUS_DOWN));
        });
        try {
            if (!completed.await(10, TimeUnit.MINUTES)) return null;
        } catch (InterruptedException exception) {
            Thread.currentThread().interrupt();
            return null;
        } finally {
            runOnUiThread(() -> {
                if (trgInputRow != null) trgInputRow.setVisibility(View.GONE);
            });
        }
        return answer[0];
    }

    private void openDocument() {
        externalDocumentUri = null;
        if (isDemoBuild()) {
            status.setText("File import is disabled in this sample-only demo.");
            return;
        }
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        startActivityForResult(intent, REQUEST_IMPORT);
    }

    private void createDocument(String name, int request) {
        if (isDemoBuild()) {
            status.setText("File export is disabled in this sample-only demo.");
            return;
        }
        Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType(request == REQUEST_PACKAGE ? "application/zip" : "text/plain");
        intent.putExtra(Intent.EXTRA_TITLE, new File(name).getName());
        startActivityForResult(intent, request);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (resultCode != RESULT_OK || data == null || data.getData() == null) return;
        Uri uri = data.getData();
        if (requestCode == REQUEST_BACKGROUND_IMAGE || requestCode == REQUEST_BACKGROUND_VIDEO) {
            try { getContentResolver().takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION); } catch (Exception ignored) {}
            editorBackgroundUri=uri.toString(); editorBackgroundType=requestCode==REQUEST_BACKGROUND_VIDEO?"video":"image";
            persistEditorBackground(); applyEditorBackground(); status.setText("Editor "+editorBackgroundType+" background applied"); return;
        }
        if (requestCode == REQUEST_IMPORT) importDocument(uri);
        else if (requestCode == REQUEST_EXPORT) saveSource(uri);
        else if (requestCode == REQUEST_PACKAGE) savePackage(uri);
        else if (requestCode == REQUEST_INSTALL_APK) {
            Intent installer = new Intent(Intent.ACTION_VIEW);
            installer.setDataAndType(uri, "application/vnd.android.package-archive");
            installer.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
            try { startActivity(installer); }
            catch (Exception exception) {
                Toast.makeText(this, "Could not open Android's package installer: " + exception.getMessage(),
                        Toast.LENGTH_LONG).show();
            }
        }
    }

    private void importDocument(Uri uri) {
        try (InputStream input = getContentResolver().openInputStream(uri)) {
            if (input == null) throw new IllegalStateException("The selected document could not be opened.");
            String displayName = getDocumentName(uri);
            if (isProjectAsset(displayName)) {
                File projectCopy = safeProjectFile("assets/" + new File(displayName).getName());
                if (projectCopy.getParentFile() != null) projectCopy.getParentFile().mkdirs();
                try (OutputStream copy = new java.io.FileOutputStream(projectCopy)) {
                    byte[] buffer = new byte[8192];
                    int count;
                    while ((count = input.read(buffer)) != -1) copy.write(buffer, 0, count);
                }
                status.setText("Imported project asset: " + projectCopy.getName());
                return;
            }
            boolean packaged = displayName.toLowerCase(Locale.ROOT).endsWith(".trgpack");
            sourceText = packaged ? readPackagedSource(input) : readText(input);
            currentDocumentName = normalizeSourceName(packaged ? "program.trg" : displayName);
            openDocuments.put(currentDocumentName, sourceText);
            File projectCopy = safeProjectFile(currentDocumentName);
            if (projectCopy.getParentFile() != null) projectCopy.getParentFile().mkdirs();
            try (OutputStream copy = new java.io.FileOutputStream(projectCopy)) {
                copy.write(sourceText.getBytes(StandardCharsets.UTF_8));
            }
            editor.setText(sourceText);
            editor.setSelection(0);
            refreshFileTabs();
            showCodeScreen();
            status.setText("Source imported.");
        } catch (Exception exception) {
            showError("Import failed", exception);
        }
    }

    private String getDocumentName(Uri uri) {
        try (Cursor cursor = getContentResolver().query(uri, null, null, null, null)) {
            if (cursor != null && cursor.moveToFirst()) {
                int index = cursor.getColumnIndex(android.provider.OpenableColumns.DISPLAY_NAME);
                if (index >= 0) {
                    String name = cursor.getString(index);
                    if (name != null && !name.trim().isEmpty()) return name;
                }
            }
        } catch (Exception ignored) {}
        String segment = uri.getLastPathSegment();
        return segment == null || segment.isEmpty() ? "program.trg" : segment;
    }

    private boolean isProjectAsset(String name) {
        String lowerName = name.toLowerCase(Locale.ROOT);
        // Only TRG source and project packages are source imports. Everything
        // else (images, audio, models, fonts, data files, and unknown assets)
        // belongs in the project's assets folder.
        return !lowerName.endsWith(".trg") && !lowerName.endsWith(".trgpack");
    }

    private String readPackagedSource(InputStream input) throws Exception {
        try (ZipInputStream zip = new ZipInputStream(input)) {
            ZipEntry entry;
            while ((entry = zip.getNextEntry()) != null) {
                if ("program.trg".equals(entry.getName())) return readText(zip);
            }
        }
        throw new IllegalArgumentException("The package does not contain program.trg.");
    }

    private String readText(InputStream input) {
        try {
            BufferedReader reader = new BufferedReader(new InputStreamReader(input, StandardCharsets.UTF_8));
            StringBuilder text = new StringBuilder();
            char[] buffer = new char[4096];
            int count;
            while ((count = reader.read(buffer)) != -1) text.append(buffer, 0, count);
            return text.toString();
        } catch (java.io.IOException exception) {
            throw new java.io.UncheckedIOException("Could not read UTF-8 input", exception);
        }
    }

    private void saveSource(Uri uri) {
        try (OutputStream outputStream = getContentResolver().openOutputStream(uri)) {
            if (outputStream == null) throw new IllegalStateException("The selected document could not be written.");
            if (editor != null) sourceText = editor.getText().toString();
            openDocuments.put(currentDocumentName, sourceText);
            outputStream.write(sourceText.getBytes(StandardCharsets.UTF_8));
            status.setText("TRG source exported.");
        } catch (Exception exception) {
            showError("Export failed", exception);
        }
    }

    private void savePackage(Uri uri) {
        try (OutputStream outputStream = getContentResolver().openOutputStream(uri)) {
            if (outputStream == null) throw new IllegalStateException("The selected document could not be written.");
            if (editor != null) sourceText = editor.getText().toString();
            openDocuments.put(currentDocumentName, sourceText);
            try (ZipOutputStream zip = new ZipOutputStream(outputStream)) {
                byte[] source = sourceText.getBytes(StandardCharsets.UTF_8);
                zip.putNextEntry(new ZipEntry("program.trg"));
                zip.write(source);
                zip.closeEntry();
                zip.putNextEntry(new ZipEntry("README.txt"));
                zip.write(("TRG source package. Import this .trgpack in TRG Studio to edit or run it.\n"
                        + "This is not a standalone native executable or APK.\n").getBytes(StandardCharsets.UTF_8));
                zip.closeEntry();
            }
            status.setText("Importable .trgpack created. It is not a standalone native executable.");
        } catch (Exception exception) {
            showError("Packaging failed", exception);
        }
    }

    private void showError(String title, Exception exception) {
        new AlertDialog.Builder(this).setTitle(title)
                .setMessage(exception.getMessage() == null ? exception.toString() : exception.getMessage())
                .setPositiveButton("OK", null).show();
    }

    private int dp(float value) {
        return (int) (value * getResources().getDisplayMetrics().density + 0.5f);
    }

    private final class PreviewView extends FrameLayout {
        private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final RectF buttonRect = new RectF();
        private final List<JSONObject> orderedBlocks = new ArrayList<>();
        private final List<JSONObject> textItems = new ArrayList<>();
        private final List<JSONObject> sprites = new ArrayList<>();        private final List<JSONObject> pixelBuffers = new ArrayList<>();
        private final HashMap<String, Bitmap> pixelBufferBitmaps = new HashMap<>();
        private final HashMap<String, String> pixelBufferEncoded = new HashMap<>();
        private final List<JSONObject> models = new ArrayList<>();
        private final HashMap<String, Bitmap> spriteBitmaps = new HashMap<>();
        private final HashMap<String, Movie> gifMovies = new HashMap<>();
        private final HashSet<String> gifLoading = new HashSet<>();
        private final HashSet<String> gifFailed = new HashSet<>();
        private final HashMap<String, JSONObject> animationByName = new HashMap<>();
        private final HashMap<String, String> groupParents = new HashMap<>();
        private final HashMap<String, float[]> joystickVisualValues = new HashMap<>();
        private final HashMap<Integer, String> joystickPointerOwners = new HashMap<>();
        private final HashMap<String, Integer> colorCache = new HashMap<>();
        private final float[] animatedPositionScratch = new float[2];
        private JSONObject state = new JSONObject();
        private EditText activeUiInput;
        private String activeUiInputName = "";
        private long updatedAt;
        private float touchStartX;
        private float touchStartY;
        private boolean swipeDetected;
        private int touchSequence;
        private final boolean menuToolbar;

        private final boolean editor2D;
        private final boolean editor3D;
        private String selectedEditorName = "";
        private String selectedEditorKind = "";
        private boolean editorObjectDragging;
        private boolean editorMoved;
        private int editorGestureMode;
        private float lastEditorX;
        private float lastEditorY;
        private float lastPinchSpan;
        private float lastPinchCenterX;
        private float lastPinchCenterY;
        private float cameraYaw = 0.48f;
        private float cameraPitch = 0.32f;
        private float cameraZoom = 1.0f;

        private final class EditorHit {
            final String kind;
            final String name;
            EditorHit(String kind, String name) { this.kind = kind; this.name = name; }
        }

        PreviewView() { this(false, false, false); }
        PreviewView(boolean menuToolbar) { this(menuToolbar, false, false); }

        PreviewView(boolean menuToolbar, boolean editor2D, boolean editor3D) {
            super(MainActivity.this);
            this.menuToolbar = menuToolbar;
            this.editor2D = editor2D;
            this.editor3D = editor3D;
            setBackgroundColor(Color.rgb(13, 11, 18));
            setFocusable(true);
            setFocusableInTouchMode(true);
            setWillNotDraw(false);
        }

        private void positionActiveUiInput() {
            if (activeUiInput == null || activeUiInputName.isEmpty()
                    || getWidth() <= 0 || getHeight() <= 0) return;
            JSONObject item = findJsonObject(state.optJSONArray("texts"), activeUiInputName);
            if (item == null) return;
            int left = Math.round((float) (item.optDouble("x") * getWidth() / 100.0));
            int top = Math.round((float) ((100.0 - item.optDouble("y")
                    - item.optDouble("h", 8)) * getHeight() / 100.0));
            int width = Math.max(dp(48), Math.round((float) (item.optDouble("w", 30)
                    * getWidth() / 100.0)));
            int height = Math.max(dp(30), Math.round((float) (item.optDouble("h", 8)
                    * getHeight() / 100.0)));
            FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(width, height,
                    Gravity.TOP | Gravity.LEFT);
            params.leftMargin = left;
            params.topMargin = top;
            activeUiInput.setLayoutParams(params);
        }

        private void finishInlineUiInput(boolean submit) {
            if (activeUiInput == null) return;
            final EditText field = activeUiInput;
            final String name = activeUiInputName;
            final String value = field.getText().toString();
            activeUiInput = null;
            activeUiInputName = "";
            removeView(field);
            InputMethodManager keyboard = (InputMethodManager) getSystemService(INPUT_METHOD_SERVICE);
            if (keyboard != null) keyboard.hideSoftInputFromWindow(field.getWindowToken(), 0);
            if (submit && !name.isEmpty()) {
                executor.execute(() -> {
                    String result = nativeSetInputValue(name, value);
                    runOnUiThread(() -> applyState(result));
                });
            }
        }

        private void showInlineUiInput(String name) {
            if (activeUiInput != null) {
                if (name.equals(activeUiInputName)) {
                    activeUiInput.requestFocus();
                    InputMethodManager keyboard = (InputMethodManager) getSystemService(INPUT_METHOD_SERVICE);
                    if (keyboard != null) keyboard.showSoftInput(activeUiInput, InputMethodManager.SHOW_IMPLICIT);
                    return;
                }
                finishInlineUiInput(true);
            }
            JSONObject item = findJsonObject(state.optJSONArray("texts"), name);
            if (item == null) return;
            EditText field = new EditText(MainActivity.this);
            activeUiInput = field;
            activeUiInputName = name;
            field.setSingleLine(true);
            field.setText(item.optString("value", ""));
            field.setSelection(field.length());
            field.setHint(item.optString("placeholder", ""));
            field.setTextColor(parseColor(item.optString("color", "#20202A")));
            field.setHintTextColor(Color.GRAY);
            field.setTextSize(Math.max(10f, Math.min(20f,
                    (float) (Math.min(getWidth(), getHeight()) * item.optDouble("size", 4) / 100.0))));
            field.setPadding(dp(8), 0, dp(8), 0);
            field.setInputType(InputType.TYPE_CLASS_TEXT);
            field.setImeOptions(android.view.inputmethod.EditorInfo.IME_ACTION_DONE);
            field.setBackgroundColor(parseColor(item.optString("background", "#FFFFFFFF")));
            field.setOnEditorActionListener((view, actionId, event) -> {
                if (actionId == android.view.inputmethod.EditorInfo.IME_ACTION_DONE
                        || (event != null && event.getKeyCode() == android.view.KeyEvent.KEYCODE_ENTER
                        && event.getAction() == android.view.KeyEvent.ACTION_UP)) {
                    finishInlineUiInput(true);
                    return true;
                }
                return false;
            });
            addView(field);
            positionActiveUiInput();
            field.requestFocus();
            InputMethodManager keyboard = (InputMethodManager) getSystemService(INPUT_METHOD_SERVICE);
            if (keyboard != null) keyboard.showSoftInput(field, InputMethodManager.SHOW_IMPLICIT);
        }

        @Override
        protected void onSizeChanged(int width, int height, int oldWidth, int oldHeight) {
            super.onSizeChanged(width, height, oldWidth, oldHeight);
            positionActiveUiInput();
            // The toolbar previews have virtual widths and must not overwrite
            // the active program's real Android viewport dimensions.
            if (!menuToolbar && width > 0 && height > 0) nativeSetScreenSize(width, height);
        }

        private void requestGif(String sourceUrl) {
            if (gifLoading.contains(sourceUrl) || gifFailed.contains(sourceUrl)) return;
            gifLoading.add(sourceUrl);
            gifExecutor.execute(() -> {
                Movie decoded = null;
                try {
                    URLConnection connection = new URL(sourceUrl).openConnection();
                    connection.setConnectTimeout(8000);
                    connection.setReadTimeout(8000);
                    connection.setUseCaches(true);
                    connection.connect();
                    if (!"https".equalsIgnoreCase(connection.getURL().getProtocol()))
                        throw new IOException("GIF redirects must remain on HTTPS");
                    try (InputStream input = connection.getInputStream();
                         ByteArrayOutputStream output = new ByteArrayOutputStream()) {
                        byte[] buffer = new byte[8192];
                        int total = 0;
                        int count;
                        while ((count = input.read(buffer)) != -1) {
                            total += count;
                            if (total > 8 * 1024 * 1024) throw new IOException("GIF exceeds 8 MB limit");
                            output.write(buffer, 0, count);
                        }
                        byte[] bytes = output.toByteArray();
                        decoded = Movie.decodeByteArray(bytes, 0, bytes.length);
                    }
                } catch (Exception ignored) {
                    decoded = null;
                }
                final Movie result = decoded;
                post(() -> {
                    gifLoading.remove(sourceUrl);
                    if (result != null && result.width() > 0 && result.height() > 0) {
                        gifMovies.put(sourceUrl, result);
                    } else {
                        gifFailed.add(sourceUrl);
                    }
                    invalidate();
                });
            });
        }

        private void refreshPixelBufferState() {
            pixelBuffers.clear();
            HashSet<String> activeNames = new HashSet<>();
            JSONArray array = state.optJSONArray("pixel_buffers");
            if (array != null) {
                for (int i = 0; i < array.length(); i++) {
                    JSONObject item = array.optJSONObject(i);
                    if (item == null) continue;
                    String name = item.optString("name");
                    if (name.isEmpty()) continue;
                    activeNames.add(name);
                    if (item.has("pixels")) {
                        String encoded = item.optString("pixels");
                        if (!encoded.equals(pixelBufferEncoded.get(name))) {
                            Bitmap decoded = decodePixelBuffer(item, encoded);
                            if (decoded != null) {
                                Bitmap previous = pixelBufferBitmaps.put(name, decoded);
                                pixelBufferEncoded.put(name, encoded);
                                if (previous != null && !previous.isRecycled()) previous.recycle();
                            }
                        }
                    }
                    if (pixelBufferBitmaps.containsKey(name)) pixelBuffers.add(item);
                }
            }
            for (String name : new ArrayList<>(pixelBufferBitmaps.keySet())) {
                if (!activeNames.contains(name)) {
                    Bitmap removed = pixelBufferBitmaps.remove(name);
                    pixelBufferEncoded.remove(name);
                    if (removed != null && !removed.isRecycled()) removed.recycle();
                }
            }
        }

        private Bitmap decodePixelBuffer(JSONObject item, String encoded) {
            int width = item.optInt("width"), height = item.optInt("height");
            if (width <= 0 || height <= 0 || (long) width * height > 262144L) return null;
            try {
                byte[] bytes = Base64.decode(encoded, Base64.NO_WRAP);
                int pixelCount = width * height;
                if (bytes.length != pixelCount * 4) return null;
                int[] pixels = new int[pixelCount];
                ByteBuffer.wrap(bytes).order(ByteOrder.nativeOrder()).asIntBuffer().get(pixels);
                Bitmap bitmap = Bitmap.createBitmap(width, height, Bitmap.Config.ARGB_8888);
                bitmap.setPixels(pixels, 0, width, 0, 0, width, height);
                return bitmap;
            } catch (IllegalArgumentException | IllegalStateException exception) {
                return null;
            }
        }

        void setState(JSONObject next) {
            state = next;
            updatedAt = SystemClock.uptimeMillis();
            animationByName.clear();
            groupParents.clear();
            JSONArray nextGroups = state.optJSONArray("groups");
            if (nextGroups != null) {
                for (int i = 0; i < nextGroups.length(); i++) {
                    JSONObject group = nextGroups.optJSONObject(i);
                    if (group != null) groupParents.put(group.optString("name"), group.optString("parent", "default"));
                }
            }
            JSONArray nextAnimations = state.optJSONArray("animations");
            if (nextAnimations != null) {
                for (int i = 0; i < nextAnimations.length(); i++) {
                    JSONObject animation = nextAnimations.optJSONObject(i);
                    if (animation != null) animationByName.put(animation.optString("name"), animation);
                }
            }
            orderedBlocks.clear();
            textItems.clear();
            sprites.clear();
            models.clear();
            spriteBitmaps.clear();
            JSONArray modelArray = state.optJSONArray("models");
            if (modelArray != null) {
                for (int i = 0; i < modelArray.length(); i++) {
                    JSONObject model = modelArray.optJSONObject(i);
                    if (model != null) models.add(model);
                }
            }
            JSONArray spriteArray = state.optJSONArray("sprites");
            if (spriteArray != null) {
                for (int i = 0; i < spriteArray.length(); i++) {
                    JSONObject sprite = spriteArray.optJSONObject(i);
                    if (sprite != null) sprites.add(sprite);
                }
                sprites.sort((first, second) ->
                        Integer.compare(first.optInt("z"), second.optInt("z")));
            }
            JSONArray blocks = state.optJSONArray("blocks");
            if (blocks != null) {
                for (int i = 0; i < blocks.length(); i++) {
                    JSONObject block = blocks.optJSONObject(i);
                    if (block != null) orderedBlocks.add(block);
                }
                orderedBlocks.sort((first, second) -> Integer.compare(first.optInt("z"), second.optInt("z")));
            }
            JSONArray texts = state.optJSONArray("texts");
            if (texts != null) {
                for (int i = 0; i < texts.length(); i++) {
                    JSONObject text = texts.optJSONObject(i);
                    if (text != null) textItems.add(text);
                }
            }
            refreshPixelBufferState();

            if (editor2D || editor3D) {
                String selectionLabel = editor3D ? "model_label" : "object_label";
                JSONArray labels = state.optJSONArray("texts");
                if (labels != null) for (int i = 0; i < labels.length(); i++) {
                    JSONObject label = labels.optJSONObject(i);
                    if (label == null || !selectionLabel.equals(label.optString("name"))) continue;
                    String candidate = label.optString("value");
                    if (!candidate.startsWith("No ")) {
                        if (editor3D && candidate.endsWith(" (Selected)"))
                            candidate = candidate.substring(0, candidate.length() - " (Selected)".length());
                        selectedEditorName = candidate;
                        selectedEditorKind = editor3D ? "3d" :
                                findJsonObject(state.optJSONArray("blocks"), candidate) != null ? "block" :
                                findJsonObject(state.optJSONArray("buttons"), candidate) != null ? "button" : "text";
                    } else {
                        selectedEditorName = "";
                        selectedEditorKind = "";
                    }
                    break;
                }
            }
            invalidate();
        }

        private void drawBlockShape(Canvas canvas, JSONObject block, RectF rect) {
            String shape = block.optString("shape", "square").toLowerCase(Locale.ROOT);
            if ("rocket".equals(shape)) {
                float cx = rect.centerX(), top = rect.top, bottom = rect.bottom;
                float bodyWidth = rect.width() * 0.34f;
                float bodyLeft = cx - bodyWidth * 0.5f, bodyRight = cx + bodyWidth * 0.5f;
                float bodyTop = top + rect.height() * 0.22f;
                float bodyBottom = bottom - rect.height() * 0.18f;
                paint.setShader(null);
                paint.setColor(Color.rgb(255, 139, 45));
                Path flame = new Path();
                flame.moveTo(cx - bodyWidth * 0.22f, bodyBottom);
                flame.quadTo(cx, bottom + rect.height() * 0.08f, cx + bodyWidth * 0.22f, bodyBottom);
                flame.close();
                canvas.drawPath(flame, paint);
                paint.setColor(Color.rgb(220, 228, 245));
                RectF body = new RectF(bodyLeft, bodyTop, bodyRight, bodyBottom);
                canvas.drawRoundRect(body, bodyWidth * 0.48f, bodyWidth * 0.48f, paint);
                Path nose = new Path();
                nose.moveTo(cx, top);
                nose.quadTo(cx + bodyWidth * 0.42f, top + rect.height() * 0.12f, bodyRight, bodyTop + rect.height() * 0.12f);
                nose.lineTo(bodyLeft, bodyTop + rect.height() * 0.12f);
                nose.quadTo(cx - bodyWidth * 0.42f, top + rect.height() * 0.12f, cx, top);
                nose.close();
                canvas.drawPath(nose, paint);
                paint.setColor(Color.rgb(90, 177, 255));
                canvas.drawCircle(cx, bodyTop + rect.height() * 0.25f, bodyWidth * 0.23f, paint);
                paint.setColor(Color.rgb(105, 117, 145));
                Path fins = new Path();
                fins.moveTo(bodyLeft, bodyBottom - rect.height() * 0.18f);
                fins.lineTo(rect.left + rect.width() * 0.12f, bottom - rect.height() * 0.05f);
                fins.lineTo(bodyLeft + bodyWidth * 0.18f, bodyBottom);
                fins.close();
                canvas.drawPath(fins, paint);
                fins.reset();
                fins.moveTo(bodyRight, bodyBottom - rect.height() * 0.18f);
                fins.lineTo(rect.right - rect.width() * 0.12f, bottom - rect.height() * 0.05f);
                fins.lineTo(bodyRight - bodyWidth * 0.18f, bodyBottom);
                fins.close();
                canvas.drawPath(fins, paint);
                paint.setColor(Color.rgb(255, 224, 120));
                canvas.drawCircle(cx, bodyBottom + rect.height() * 0.05f, bodyWidth * 0.12f, paint);
                return;
            }
            if ("curve".equals(shape)) {
                float sx=(float)(block.optDouble("curve_x1")*getWidth()/100.0);
                float sy=(float)((100.0-block.optDouble("curve_y1"))*getHeight()/100.0);
                float ex=(float)(block.optDouble("curve_x2")*getWidth()/100.0);
                float ey=(float)((100.0-block.optDouble("curve_y2"))*getHeight()/100.0);
                float bend=(float)(block.optDouble("bend")*getHeight()/100.0);
                paint.setStyle(Paint.Style.STROKE);
                paint.setStrokeWidth(Math.max(dp(1),(float)block.optDouble("line_width",1)));
                Path curve=new Path(); curve.moveTo(sx,sy);
                curve.quadTo((sx+ex)*0.5f,(sy+ey)*0.5f-bend,ex,ey);
                canvas.drawPath(curve,paint);
                paint.setStyle(Paint.Style.FILL);
                return;
            }
            if ("circle".equals(shape)) {
                canvas.drawOval(rect, paint);
                return;
            }
            if ("triangle".equals(shape) || "pentagon".equals(shape)
                    || "hexagon".equals(shape) || "star".equals(shape)) {
                int points = "triangle".equals(shape) ? 3 : "pentagon".equals(shape) ? 5
                        : "hexagon".equals(shape) ? 6 : 10;
                Path path = new Path();
                float cx = rect.centerX(), cy = rect.centerY();
                float rx = rect.width() * 0.5f, ry = rect.height() * 0.5f;
                for (int i = 0; i < points; i++) {
                    double angle = -Math.PI / 2 + i * Math.PI * 2 / points;
                    float factor = "star".equals(shape) && i % 2 == 1 ? 0.42f : 1f;
                    float x = cx + (float) Math.cos(angle) * rx * factor;
                    float y = cy + (float) Math.sin(angle) * ry * factor;
                    if (i == 0) path.moveTo(x, y); else path.lineTo(x, y);
                }
                path.close();
                canvas.drawPath(path, paint);
                return;
            }
            float radius = (float) (Math.max(0, block.optDouble("radius")) * Math.min(getWidth(), getHeight()) / 100);
            radius = Math.min(radius, Math.min(rect.width(), rect.height()) / 2f);
            if (radius > 0) canvas.drawRoundRect(rect, radius, radius, paint);
            else canvas.drawRect(rect, paint);
        }

        private float[] project3DPoint(double x, double y, double z, float width, float height) {
            double cy = Math.cos(cameraYaw), sy = Math.sin(cameraYaw);
            double cp = Math.cos(cameraPitch), sp = Math.sin(cameraPitch);
            double viewX = x * cy - z * sy;
            double depthAxis = x * sy + z * cy;
            double viewY = y * cp - depthAxis * sp;
            double depth = y * sp + depthAxis * cp;
            double perspective = Math.max(0.42, Math.min(1.85, 28.0 / Math.max(8.0, 28.0 + depth)));
            float scale = Math.min(width, height) * 0.115f * cameraZoom;
            return new float[] { width * 0.5f + (float) (viewX * scale * perspective),
                    height * 0.302f - (float) (viewY * scale * perspective), (float) perspective };
        }

        private void draw3DEngineLogo(Canvas canvas, float width, float height) {
            float cx = width * 0.075f;
            float cy = height * 0.031f;
            float sx = width * 0.038f;
            float sy = height * 0.024f;
            Path face = new Path();
            paint.setStyle(Paint.Style.FILL);
            face.moveTo(cx, cy - sy);
            face.lineTo(cx + sx, cy - sy * 0.48f);
            face.lineTo(cx, cy + sy * 0.04f);
            face.lineTo(cx - sx, cy - sy * 0.48f);
            face.close();
            paint.setColor(Color.rgb(165, 91, 255));
            canvas.drawPath(face, paint);
            face.reset();
            face.moveTo(cx - sx, cy - sy * 0.48f);
            face.lineTo(cx, cy + sy * 0.04f);
            face.lineTo(cx, cy + sy);
            face.lineTo(cx - sx, cy + sy * 0.48f);
            face.close();
            paint.setColor(Color.rgb(106, 48, 190));
            canvas.drawPath(face, paint);
            face.reset();
            face.moveTo(cx, cy + sy * 0.04f);
            face.lineTo(cx + sx, cy - sy * 0.48f);
            face.lineTo(cx + sx, cy + sy * 0.48f);
            face.lineTo(cx, cy + sy);
            face.close();
            paint.setColor(Color.rgb(75, 35, 143));
            canvas.drawPath(face, paint);
            paint.setStyle(Paint.Style.STROKE);
            paint.setStrokeWidth(Math.max(1f, dp(0.8f)));
            paint.setColor(Color.argb(210, 35, 18, 65));
            canvas.drawPath(face, paint);
            Path outline = new Path();
            outline.moveTo(cx, cy - sy);
            outline.lineTo(cx + sx, cy - sy * 0.48f);
            outline.lineTo(cx + sx, cy + sy * 0.48f);
            outline.lineTo(cx, cy + sy);
            outline.lineTo(cx - sx, cy + sy * 0.48f);
            outline.lineTo(cx - sx, cy - sy * 0.48f);
            outline.close();
            canvas.drawPath(outline, paint);
            canvas.drawLine(cx, cy + sy * 0.04f, cx, cy + sy, paint);
            canvas.drawLine(cx - sx, cy - sy * 0.48f, cx, cy + sy * 0.04f, paint);
            canvas.drawLine(cx + sx, cy - sy * 0.48f, cx, cy + sy * 0.04f, paint);
            paint.setStyle(Paint.Style.FILL);
        }

        private void draw3DGrid(Canvas canvas, float width, float height) {
            int save = canvas.save();
            canvas.clipRect(width * 0.006f, height * 0.131f, width * 0.994f, height * 0.473f);
            paint.setStyle(Paint.Style.STROKE);
            paint.setStrokeWidth(Math.max(1f, dp(0.7f)));
            paint.setColor(Color.argb(115, 91, 70, 126));
            float vanishingX = width * 0.5f + (cameraYaw - 0.48f) * width * 0.08f;
            float horizonY = height * (0.225f + (cameraPitch - 0.32f) * 0.035f);
            float floorY = height * 0.472f;
            for (int line = 1; line <= 9; line++) {
                float t = line / 9.0f;
                float y = horizonY + (floorY - horizonY) * t * t;
                canvas.drawLine(width * 0.005f, y, width * 0.995f, y, paint);
            }
            for (int line = 0; line <= 14; line++) {
                float bottomX = width * (0.08f + 0.84f * line / 14.0f);
                canvas.drawLine(vanishingX, horizonY, bottomX, floorY, paint);
            }
            paint.setStrokeWidth(dp(1.2f));
            paint.setColor(Color.argb(145, 113, 89, 151));
            canvas.drawLine(width * 0.01f, horizonY, width * 0.99f, horizonY, paint);
            canvas.restoreToCount(save);

            float ox = width * 0.91f, oy = height * 0.245f, axis = width * 0.058f;
            paint.setStrokeWidth(dp(2.2f));
            paint.setStrokeCap(Paint.Cap.ROUND);
            paint.setColor(Color.rgb(238, 55, 88));
            canvas.drawLine(ox, oy, ox + axis, oy + axis * 0.22f, paint);
            paint.setColor(Color.rgb(101, 224, 91));
            canvas.drawLine(ox, oy, ox, oy - axis, paint);
            paint.setColor(Color.rgb(67, 126, 255));
            canvas.drawLine(ox, oy, ox - axis * 0.72f, oy + axis * 0.48f, paint);
            paint.setStyle(Paint.Style.FILL);
            paint.setTypeface(android.graphics.Typeface.create("sans-serif", android.graphics.Typeface.BOLD));
            paint.setTextSize(dp(11));
            paint.setColor(Color.rgb(238, 55, 88));
            canvas.drawText("X", ox + axis + dp(5), oy + axis * 0.22f + dp(4), paint);
            paint.setColor(Color.rgb(101, 224, 91));
            canvas.drawText("Y", ox - dp(3), oy - axis - dp(5), paint);
            paint.setColor(Color.rgb(67, 126, 255));
            canvas.drawText("Z", ox - axis * 0.72f - dp(5), oy + axis * 0.48f + dp(13), paint);
            paint.setStrokeCap(Paint.Cap.BUTT);
            paint.setStyle(Paint.Style.FILL);
        }

        private void draw3DModels(Canvas canvas, float width, float height) {
            if (models.isEmpty() || width <= 0 || height <= 0) return;
            final int[][] faces = {
                    {0, 1, 2, 3}, {4, 5, 6, 7}, {0, 3, 7, 4},
                    {1, 2, 6, 5}, {0, 1, 5, 4}, {3, 2, 6, 7}
            };
            final float[] shades = {0.58f, 1.0f, 0.68f, 0.78f, 0.52f, 0.90f};
            for (JSONObject model : models) {
                if (!model.optBoolean("visible", true)) continue;
                int base = parseColor(model.optString("color", "#8B5CF6"));
                float opacity = Math.max(0f, Math.min(1f, (float) model.optDouble("opacity", 1.0)));
                double rx = Math.toRadians(model.optDouble("rx"));
                double ry = Math.toRadians(model.optDouble("ry"));
                double rz = Math.toRadians(model.optDouble("rz"));
                double cx = Math.cos(rx), sx = Math.sin(rx);
                double cy = Math.cos(ry), sy = Math.sin(ry);
                double cz = Math.cos(rz), sz = Math.sin(rz);
                float halfW = (float) model.optDouble("w", 2) * 0.5f;
                float halfH = (float) model.optDouble("h", 2) * 0.5f;
                float halfD = (float) model.optDouble("d", 2) * 0.5f;
                double[][] local = {
                        {-halfW,-halfH,-halfD}, {halfW,-halfH,-halfD},
                        {halfW,halfH,-halfD}, {-halfW,halfH,-halfD},
                        {-halfW,-halfH,halfD}, {halfW,-halfH,halfD},
                        {halfW,halfH,halfD}, {-halfW,halfH,halfD}
                };
                float[][] projected = new float[8][2];
                for (int i = 0; i < 8; i++) {
                    double x1 = local[i][0];
                    double y1 = local[i][1] * cx - local[i][2] * sx;
                    double z1 = local[i][1] * sx + local[i][2] * cx;
                    double x2 = x1 * cy + z1 * sy;
                    double y2 = y1;
                    double z2 = -x1 * sy + z1 * cy;
                    double x3 = x2 * cz - y2 * sz + model.optDouble("x");
                    double y3 = x2 * sz + y2 * cz + model.optDouble("y");
                    double z3 = z2 + model.optDouble("z");
                    float[] point = project3DPoint(x3, y3, z3, width, height);
                    projected[i][0] = point[0];
                    projected[i][1] = point[1];
                }
                float[] center = project3DPoint(model.optDouble("x"), model.optDouble("y"),
                        model.optDouble("z"), width, height);
                float[] ground = project3DPoint(model.optDouble("x"),
                        model.optDouble("y") - halfH - 0.08, model.optDouble("z"), width, height);
                float shadowWidth = Math.max(dp(10), halfW * Math.min(width, height) * 0.115f * cameraZoom * ground[2]);
                float shadowHeight = Math.max(dp(4), halfD * Math.min(width, height) * 0.038f * cameraZoom * ground[2]);
                paint.setStyle(Paint.Style.FILL);
                paint.setColor(Color.argb(46, 18, 14, 30));
                canvas.drawOval(new RectF(ground[0] - shadowWidth, ground[1] - shadowHeight * 0.5f,
                        ground[0] + shadowWidth, ground[1] + shadowHeight * 0.5f), paint);
                if ("sphere".equals(model.optString("shape"))) {
                    float radiusX = halfW * Math.min(width, height) * 0.115f * cameraZoom * center[2];
                    float radiusY = halfH * Math.min(width, height) * 0.115f * cameraZoom * center[2];
                    RectF sphere = new RectF(center[0] - radiusX, center[1] - radiusY,
                            center[0] + radiusX, center[1] + radiusY);
                    int red = Color.red(base), green = Color.green(base), blue = Color.blue(base);
                    int highlight = Color.rgb(Math.min(255, red + 82), Math.min(255, green + 82),
                            Math.min(255, blue + 82));
                    int shadowColor = Color.rgb(Math.round(red * 0.38f), Math.round(green * 0.38f),
                            Math.round(blue * 0.42f));
                    paint.setStyle(Paint.Style.FILL);
                    paint.setShader(new android.graphics.RadialGradient(
                            sphere.left + radiusX * 0.34f, sphere.top + radiusY * 0.28f,
                            Math.max(radiusX, radiusY) * 1.35f,
                            new int[] { highlight, base, shadowColor },
                            new float[] { 0f, 0.58f, 1f }, android.graphics.Shader.TileMode.CLAMP));
                    paint.setAlpha(Math.round(255 * opacity));
                    canvas.drawOval(sphere, paint);
                    paint.setShader(null);
                    paint.setAlpha(255);
                } else {
                    Integer[] order = {0, 1, 2, 3, 4, 5};
                    java.util.Arrays.sort(order, (a, b) -> {
                        double da = 0, db = 0;
                        for (int vertex : faces[a]) da += projected[vertex][1];
                        for (int vertex : faces[b]) db += projected[vertex][1];
                        return Double.compare(da, db);
                    });
                    for (int face : order) {
                        Path path = new Path();
                        path.moveTo(projected[faces[face][0]][0], projected[faces[face][0]][1]);
                        for (int corner = 1; corner < 4; corner++)
                            path.lineTo(projected[faces[face][corner]][0], projected[faces[face][corner]][1]);
                        path.close();
                        float shade = shades[face] * opacity;
                        paint.setStyle(Paint.Style.FILL);
                        paint.setColor(Color.rgb(Math.round(Color.red(base) * shade),
                                Math.round(Color.green(base) * shade), Math.round(Color.blue(base) * shade)));
                        canvas.drawPath(path, paint);
                        paint.setStyle(Paint.Style.STROKE);
                        paint.setStrokeWidth(dp(1));
                        paint.setColor(Color.rgb(37, 29, 53));
                        canvas.drawPath(path, paint);
                    }
                    paint.setStyle(Paint.Style.FILL);
                }
                if (model.optString("name").equals(selectedEditorName)) {
                    float radius = Math.max(dp(18), Math.max(halfW, Math.max(halfH, halfD))
                            * Math.min(width, height) * 0.115f * cameraZoom * center[2] * 1.35f);
                    paint.setStyle(Paint.Style.STROKE);
                    paint.setStrokeWidth(dp(2));
                    paint.setColor(Color.rgb(224, 204, 255));
                    canvas.drawCircle(center[0], center[1], radius, paint);
                    paint.setStyle(Paint.Style.FILL);
                }
            }
            paint.setColor(Color.rgb(178, 165, 204));
            paint.setTypeface(fixedUiFontBold);
            paint.setTextSize(dp(10));
            paint.setTextAlign(Paint.Align.LEFT);
            float hintY = editor3D ? height * 0.615f : height - dp(14);
            canvas.drawText(editor3D ? "DRAG MODEL  •  PINCH TO ORBIT + ZOOM"
                    : "DRAG OBJECT  •  TWO FINGERS: ORBIT + ZOOM", dp(12), hintY, paint);
        }

        // TRG UI coordinates use a bottom-left origin. Android Canvas uses top-left.
        private float screenTopPercent(double y, double objectHeight) {
            return (float) (100.0 - y - objectHeight);
        }

        private void drawSelected2DOutline(Canvas canvas, float width, float height) {
            if (selectedEditorName.isEmpty() || editor3D) return;
            JSONObject match = findJsonObject(state.optJSONArray("blocks"), selectedEditorName);
            if (match == null) match = findJsonObject(state.optJSONArray("sprites"), selectedEditorName);
            if (match == null) match = findJsonObject(state.optJSONArray("buttons"), selectedEditorName);
            boolean textObject = false;
            if (match == null) {
                match = findJsonObject(state.optJSONArray("texts"), selectedEditorName);
                textObject = match != null;
            }
            if (match == null) return;
            double x = match.optDouble("x"), y = match.optDouble("y");
            double w = match.optDouble("w", match.optDouble("size") * 3);
            double h = match.optDouble("h", match.optDouble("size") * 1.4);
            float top = (textObject ? (float) (100.0 - y) : screenTopPercent(y, h)) * height / 100f;
            buttonRect.set((float) (x * width / 100 - dp(3)), top - dp(3),
                    (float) ((x + w) * width / 100 + dp(3)), top + (float) (h * height / 100) + dp(3));
            paint.setStyle(Paint.Style.STROKE);
            paint.setStrokeWidth(dp(2));
            paint.setColor(Color.rgb(224, 204, 255));
            canvas.drawRoundRect(buttonRect, dp(4), dp(4), paint);
            paint.setStyle(Paint.Style.FILL);
        }

        private JSONObject findJsonObject(JSONArray array, String name) {
            if (array == null) return null;
            for (int i = 0; i < array.length(); i++) {
                JSONObject item = array.optJSONObject(i);
                if (item != null && name.equals(item.optString("name"))) return item;
            }
            return null;
        }

        private float[] animatedPosition(String name, float x, float y, double elapsed, JSONArray animations) {
            JSONObject animation = animationByName.get(name);
            if (animation != null) {
                double start = animation.optDouble("start");
                double duration = Math.max(0.001, animation.optDouble("duration", 1));
                double progress = Math.max(0, Math.min(1, (elapsed - start) / duration));
                x = (float) (animation.optDouble("x") + animation.optDouble("dx") * progress);
                y = (float) (animation.optDouble("y") + animation.optDouble("dy") * progress);
            }
            animatedPositionScratch[0] = x;
            animatedPositionScratch[1] = y;
            return animatedPositionScratch;
        }

        private void applyGroupAnimation(String group, float[] position, double elapsed) {
            HashSet<String> visited = new HashSet<>();
            String current = group;
            while (current != null && !current.isEmpty() && !"default".equals(current)
                    && visited.add(current)) {
                JSONObject animation = animationByName.get(current);
                if (animation != null) {
                    double start = animation.optDouble("start");
                    double duration = Math.max(0.001, animation.optDouble("duration", 1));
                    double progress = Math.max(0, Math.min(1, (elapsed - start) / duration));
                    position[0] += (float) (animation.optDouble("dx") * progress);
                    position[1] += (float) (animation.optDouble("dy") * progress);
                }
                current = groupParents.get(current);
            }
        }

        private void updateJoystickTouch(int pointerId, float touchX, float touchY, boolean down) {
            JSONArray joysticks = state.optJSONArray("joysticks");
            if (joysticks == null || getWidth() <= 0 || getHeight() <= 0) return;
            String owned = joystickPointerOwners.get(pointerId);
            if (!down) {
                if (owned != null) {
                    joystickPointerOwners.remove(pointerId);
                    joystickVisualValues.put(owned, new float[] {0f, 0f});
                    invalidate();
                }
                return;
            }
            JSONObject target = null;
            if (owned != null) {
                for (int i = 0; i < joysticks.length(); i++) {
                    JSONObject item = joysticks.optJSONObject(i);
                    if (item != null && owned.equals(item.optString("name"))) { target = item; break; }
                }
            } else {
                for (int i = 0; i < joysticks.length(); i++) {
                    JSONObject item = joysticks.optJSONObject(i);
                    if (item == null || !item.optBoolean("visible", true)) continue;
                    String name = item.optString("name");
                    if (joystickPointerOwners.containsValue(name)) continue;
                    float cx = (float) item.optDouble("x") * getWidth() / 100f;
                    float cy = (100f - (float) item.optDouble("y")) * getHeight() / 100f;
                    float radius = (float) item.optDouble("radius") * Math.min(getWidth(), getHeight()) / 100f;
                    float dx = touchX - cx, dy = cy - touchY;
                    if (dx * dx + dy * dy <= radius * radius) {
                        target = item;
                        joystickPointerOwners.put(pointerId, name);
                        owned = name;
                        break;
                    }
                }
            }
            if (target == null || owned == null) return;
            float cx = (float) target.optDouble("x") * getWidth() / 100f;
            float cy = (100f - (float) target.optDouble("y")) * getHeight() / 100f;
            float radius = Math.max(1f, (float) target.optDouble("radius") *
                    Math.min(getWidth(), getHeight()) / 100f);
            float dx = touchX - cx, dy = cy - touchY;
            float length = (float) Math.sqrt(dx * dx + dy * dy);
            if (length > radius && length > 0) {
                dx *= radius / length;
                dy *= radius / length;
            }
            joystickVisualValues.put(owned, new float[] {dx / radius, dy / radius});
            invalidate();
        }

        private String rotationSource(JSONObject model, String name) {
            double rx = model.optDouble("rx"), ry = model.optDouble("ry"), rz = model.optDouble("rz");
            if (Math.abs(rx) < 0.001 && Math.abs(ry) < 0.001 && Math.abs(rz) < 0.001) return "";
            return "\n3d rotate " + name + " " + number(rx) + " " + number(ry) + " " + number(rz);
        }

        @Override
        protected void onDraw(Canvas canvas) {
            super.onDraw(canvas);
            canvas.drawColor(Color.rgb(13, 11, 18));
            float width = getWidth();
            float height = getHeight();
            canvas.save();
            canvas.clipRect(0f, 0f, width, height);
            JSONArray blocks = state.optJSONArray("blocks");
            boolean animating = false;
            boolean gifAnimating = false;
            double elapsed = state.optDouble("elapsed")
                    + (SystemClock.uptimeMillis() - updatedAt) / 1000.0;
            JSONArray animations = state.optJSONArray("animations");
            if (!animationByName.isEmpty()) {
                for (JSONObject animation : animationByName.values()) {
                    if (elapsed < animation.optDouble("start") + animation.optDouble("duration")
                            && elapsed >= animation.optDouble("start")) animating = true;
                }
            }
            if (blocks != null) {
                for (JSONObject block : orderedBlocks) {
                    if (!block.optBoolean("visible", true)) continue;
                    double x = block.optDouble("x");
                    double y = block.optDouble("y");
                    double bx = x;
                    double by = y;
                    JSONObject animation = animationByName.get(block.optString("name"));
                    if (animation != null) {
                        double start = animation.optDouble("start");
                        double duration = Math.max(0.001, animation.optDouble("duration", 1));
                        double progress = Math.max(0, Math.min(1, (elapsed - start) / duration));
                        if (elapsed < start + duration) animating = true;
                        bx = animation.optDouble("x") + animation.optDouble("dx") * progress;
                        by = animation.optDouble("y") + animation.optDouble("dy") * progress;
                    }
                    float[] groupPosition = new float[] {(float) bx, (float) by};
                    applyGroupAnimation(block.optString("group"), groupPosition, elapsed);
                    bx = groupPosition[0];
                    by = groupPosition[1];
                    int blockColor = parseColor(block.optString("color"));
                    paint.setColor(Color.argb(Math.round(Color.alpha(blockColor) * Math.max(0f,
                            Math.min(1f, (float) block.optDouble("opacity", 1.0)))), Color.red(blockColor),
                            Color.green(blockColor), Color.blue(blockColor)));
                    paint.setStyle(Paint.Style.FILL);
                    double blockWidth = block.optDouble("w");
                    double blockHeight = block.optDouble("h");
                    double visualWidth = blockWidth * block.optDouble("scale_x", 1.0);
                    double visualHeight = blockHeight * block.optDouble("scale_y", 1.0);
                    bx -= (visualWidth - blockWidth) * 0.5;
                    by -= (visualHeight - blockHeight) * 0.5;
                    float blockTop = screenTopPercent(by, visualHeight) * height / 100f;
                    buttonRect.set((float) (bx * width / 100), blockTop,
                            (float) ((bx + visualWidth) * width / 100),
                            blockTop + (float) (visualHeight * height / 100));
                    int blockSave = canvas.save();
                    float blockAngle = (float) block.optDouble("angle", 0);
                    if (Math.abs(blockAngle) > 0.001f)
                        canvas.rotate(blockAngle, buttonRect.centerX(), buttonRect.centerY());
                    String gradientColor = block.optString("gradient", "");
                    if (!gradientColor.isEmpty()) {
                        double angle = Math.toRadians(block.optDouble("gradient_angle", 90));
                        float dx = (float) Math.cos(angle) * buttonRect.width() * 0.5f;
                        float dy = (float) Math.sin(angle) * buttonRect.height() * 0.5f;
                        int gradientEnd = parseColor(gradientColor);
                        float blockOpacity = (float) Math.max(0f, Math.min(1f, block.optDouble("opacity", 1.0)));
                        gradientEnd = Color.argb(Math.round(Color.alpha(gradientEnd) * blockOpacity),
                                Color.red(gradientEnd), Color.green(gradientEnd), Color.blue(gradientEnd));
                        paint.setShader(new LinearGradient(buttonRect.centerX() - dx,
                                buttonRect.centerY() - dy, buttonRect.centerX() + dx,
                                buttonRect.centerY() + dy, paint.getColor(), gradientEnd,
                                Shader.TileMode.CLAMP));
                    } else paint.setShader(null);
                    String shadowColor = block.optString("shadow", "");
                    if (!shadowColor.isEmpty()) {
                        paint.setShadowLayer(dp((float) block.optDouble("shadow_blur", 0)),
                                dp((float) block.optDouble("shadow_x", 0)),
                                dp((float) block.optDouble("shadow_y", 0)), parseColor(shadowColor));
                    } else if (!block.optString("glow", "").isEmpty()) {
                        float intensity = (float) Math.max(0, Math.min(1, block.optDouble("glow_intensity", 0.5)));
                        paint.setShadowLayer(dp(4 + 16 * intensity), 0, 0, parseColor(block.optString("glow")));
                    }
                    drawBlockShape(canvas, block, buttonRect);
                    String blockLabel = block.optString("label", "");
                    if (!"curve".equals(block.optString("shape")) && !blockLabel.isEmpty()) {
                        paint.clearShadowLayer();
                        paint.setShader(null);
                        paint.setStyle(Paint.Style.FILL);
                        paint.setColor(Color.WHITE);
                        paint.setTextAlign(Paint.Align.CENTER);
                        paint.setFakeBoldText(true);
                        paint.setTextSize(Math.max(dp(9), Math.min(dp(18), buttonRect.height() * 0.42f)));
                        Paint.FontMetrics labelMetrics = paint.getFontMetrics();
                        float labelBaseline = buttonRect.centerY()
                                - (labelMetrics.ascent + labelMetrics.descent) * 0.5f;
                        canvas.drawText(blockLabel, buttonRect.centerX(), labelBaseline, paint);
                        paint.setTextAlign(Paint.Align.LEFT);
                        paint.setFakeBoldText(false);
                    }
                    paint.clearShadowLayer();
                    paint.setShader(null);
                    float gridStep = (float) block.optDouble("grid", 0) * Math.min(width, height) / 100f;
                    if (gridStep >= 1f) {
                        int gridColor = parseColor(block.optString("grid_color", "#FFFFFF18"));
                        canvas.save();
                        canvas.clipRect(buttonRect);
                        paint.setStyle(Paint.Style.STROKE);
                        paint.setStrokeWidth(Math.max(0.5f, dp(0.6f)));
                        paint.setColor(gridColor);
                        for (float gx = buttonRect.left; gx <= buttonRect.right; gx += gridStep)
                            canvas.drawLine(gx, buttonRect.top, gx, buttonRect.bottom, paint);
                        for (float gy = buttonRect.top; gy <= buttonRect.bottom; gy += gridStep)
                            canvas.drawLine(buttonRect.left, gy, buttonRect.right, gy, paint);
                        canvas.restore();
                        paint.setStyle(Paint.Style.FILL);
                    }
                    canvas.restoreToCount(blockSave);
                }
            }
            JSONArray particleArray = state.optJSONArray("particles");
            if (particleArray != null) {
                for (int i = 0; i < particleArray.length(); i++) {
                    JSONObject particle = particleArray.optJSONObject(i);
                    if (particle == null) continue;
                    double age = Math.max(0, elapsed - particle.optDouble("start"));
                    double life = Math.max(0.001, particle.optDouble("life", 1));
                    double remaining = life - age;
                    if (remaining <= 0) continue;
                    animating = true;
                    double px = particle.optDouble("x") + particle.optDouble("vx") * age * 60.0;
                    double py = particle.optDouble("y") + particle.optDouble("vy") * age * 60.0;
                    int particleColor = parseColor(particle.optString("color", "#FFFFFF"));
                    int alpha = Math.round(Color.alpha(particleColor) * (float) Math.max(0, Math.min(1, remaining / life)));
                    paint.setStyle(Paint.Style.FILL);
                    paint.setShader(null);
                    paint.setColor(Color.argb(alpha, Color.red(particleColor), Color.green(particleColor), Color.blue(particleColor)));
                    float radius = Math.max(0.5f, (float) particle.optDouble("size", 4) * width / 100f * 0.5f);
                    float centerX = (float) (px * width / 100.0);
                    float centerY = screenTopPercent(py, 0) * height / 100f;
                    canvas.drawCircle(centerX, centerY, radius, paint);
                }
            }
            JSONArray joystickArray = state.optJSONArray("joysticks");
            if (joystickArray != null) {
                for (int i = 0; i < joystickArray.length(); i++) {
                    JSONObject joystick = joystickArray.optJSONObject(i);
                    if (joystick == null || !joystick.optBoolean("visible", true)) continue;
                    float[] center = new float[] {(float) joystick.optDouble("x"), (float) joystick.optDouble("y")};
                    applyGroupAnimation(joystick.optString("group"), center, elapsed);
                    float radius = Math.max(dp(18), (float) joystick.optDouble("radius") * Math.min(width, height) / 100f);
                    float centerX = center[0] * width / 100f;
                    float centerY = (100f - center[1]) * height / 100f;
                    int baseColor = parseColor(joystick.optString("color", "#29334AFF"));
                    int thumbColor = parseColor(joystick.optString("thumb_color", "#FFFFFFFF"));
                    paint.setShader(null);
                    paint.setStyle(Paint.Style.FILL);
                    paint.setColor(Color.argb(150, Color.red(baseColor), Color.green(baseColor), Color.blue(baseColor)));
                    paint.setShadowLayer(dp(8), 0, dp(3), Color.argb(100, 0, 0, 0));
                    canvas.drawCircle(centerX, centerY, radius, paint);
                    paint.clearShadowLayer();
                    paint.setStyle(Paint.Style.STROKE);
                    paint.setStrokeWidth(dp(1.5f));
                    paint.setColor(Color.argb(185, 225, 232, 255));
                    canvas.drawCircle(centerX, centerY, radius, paint);
                    paint.setStyle(Paint.Style.FILL);
                    float[] liveAxes = joystickVisualValues.get(joystick.optString("name"));
                    float axisX = liveAxes == null ? (float) joystick.optDouble("value_x") : liveAxes[0];
                    float axisY = liveAxes == null ? (float) joystick.optDouble("value_y") : liveAxes[1];
                    float knobX = centerX + axisX * radius * 0.58f;
                    float knobY = centerY - axisY * radius * 0.58f;
                    paint.setColor(thumbColor);
                    paint.setShadowLayer(dp(5), 0, dp(2), Color.argb(110, 0, 0, 0));
                    canvas.drawCircle(knobX, knobY, radius * 0.36f, paint);
                    paint.clearShadowLayer();
                    paint.setStyle(Paint.Style.STROKE);
                    paint.setStrokeWidth(dp(1));
                    paint.setColor(Color.argb(190, 255, 255, 255));
                    canvas.drawCircle(knobX, knobY, radius * 0.36f, paint);
                    paint.setStyle(Paint.Style.FILL);
                }
            }
            if (editor3D) draw3DGrid(canvas, width, height);
            draw3DModels(canvas, width, height);
            for (JSONObject sprite : sprites) {
                if (!sprite.optBoolean("visible", true)) continue;
                String path = sprite.optString("path");
                float[] spritePosition = animatedPosition(sprite.optString("name"),
                        (float) sprite.optDouble("x"), (float) sprite.optDouble("y"), elapsed, animations);
                applyGroupAnimation(sprite.optString("group"), spritePosition, elapsed);
                if (path.startsWith("https://")) {
                    Movie movie = gifMovies.get(path);
                    if (movie == null) {
                        requestGif(path);
                        continue;
                    }
                    int duration = Math.max(1, movie.duration());
                    movie.setTime((int) (SystemClock.uptimeMillis() % duration));
                    float drawWidth = (float) sprite.optDouble("w") * width / 100f;
                    float drawHeight = (float) sprite.optDouble("h") * height / 100f;
                    float left = spritePosition[0] * width / 100f;
                    float top = screenTopPercent(spritePosition[1],
                            drawHeight * 100f / Math.max(1f, height)) * height / 100f;
                    canvas.save();
                    canvas.translate(left, top);
                    canvas.scale(drawWidth / Math.max(1, movie.width()),
                            drawHeight / Math.max(1, movie.height()));
                    paint.setAlpha(255);
                    movie.draw(canvas, 0, 0, paint);
                    canvas.restore();
                    gifAnimating = true;
                    continue;
                }
                Bitmap bitmap = spriteBitmaps.get(path);
                if (bitmap == null) {
                    bitmap = BitmapFactory.decodeFile(path);
                    if (bitmap != null) spriteBitmaps.put(path, bitmap);
                }
                if (bitmap != null) {
                    float naturalWidth = Math.max(1, bitmap.getWidth());
                    float naturalHeight = Math.max(1, bitmap.getHeight());
                    float aspect = naturalWidth / naturalHeight;
                    boolean autoWidth = sprite.optBoolean("autoW", false);
                    boolean autoHeight = sprite.optBoolean("autoH", false);
                    float drawWidth = autoWidth ? naturalWidth :
                            (float) sprite.optDouble("w") * width / 100f;
                    float drawHeight = autoHeight ? naturalHeight :
                            (float) sprite.optDouble("h") * height / 100f;
                    if (autoWidth && !autoHeight) drawWidth = drawHeight * aspect;
                    else if (!autoWidth && autoHeight) drawHeight = drawWidth / aspect;
                    else if (autoWidth && autoHeight) {
                        float fit = Math.min(1f, Math.min(width / naturalWidth, height / naturalHeight));
                        drawWidth *= fit;
                        drawHeight *= fit;
                    }
                    float left = spritePosition[0] * width / 100f;
                    float top = screenTopPercent(spritePosition[1],
                            drawHeight * 100f / Math.max(1f, height)) * height / 100f;
                    buttonRect.set(left, top, left + drawWidth, top + drawHeight);
                    paint.setAlpha(Math.round(255 * Math.max(0f, Math.min(1f,
                            (float) sprite.optDouble("opacity", 1.0)))));
                    canvas.drawBitmap(bitmap, null, buttonRect, paint);
                }
            }

            if (gifAnimating) postInvalidateDelayed(33);

            for (JSONObject pixelBuffer : pixelBuffers) {
                if (!pixelBuffer.optBoolean("visible", true)) continue;
                Bitmap bitmap = pixelBufferBitmaps.get(pixelBuffer.optString("name"));
                if (bitmap == null || bitmap.isRecycled()) continue;
                float left = (float) (pixelBuffer.optDouble("x") * width / 100f);
                float bufferWidth = (float) (pixelBuffer.optDouble("w") * width / 100f);
                float bufferHeight = (float) (pixelBuffer.optDouble("h") * height / 100f);
                float top = screenTopPercent(pixelBuffer.optDouble("y"),
                        pixelBuffer.optDouble("h")) * height / 100f;
                float right = left + bufferWidth;
                float bottom = top + bufferHeight;
                buttonRect.set(left, top, right, bottom);
                paint.setAlpha(255);
                paint.setFilterBitmap(false);
                canvas.drawBitmap(bitmap, null, buttonRect, paint);
            }
            for (JSONObject text : textItems) {
                int textColor = parseColor(text.optString("color"));
                paint.setColor(Color.argb(Math.round(Color.alpha(textColor) * Math.max(0f,
                        Math.min(1f, (float) text.optDouble("opacity", 1.0)))), Color.red(textColor),
                        Color.green(textColor), Color.blue(textColor)));
                paint.setTextAlign("center".equals(text.optString("align")) ? Paint.Align.CENTER :
                        "right".equals(text.optString("align")) ? Paint.Align.RIGHT : Paint.Align.LEFT);
                paint.setTypeface(editor3D
                        ? android.graphics.Typeface.create("sans-serif", text.optBoolean("bold", true)
                            ? android.graphics.Typeface.BOLD : android.graphics.Typeface.NORMAL)
                        : text.optBoolean("bold", true) ? fixedUiFontBold : fixedUiFont);
                String textValue = text.optString("value");
                float textSize = (float) (Math.min(width, height) * text.optDouble("size") / 100);
                paint.setTextSize(Math.max(0.1f, textSize));
                float[] textPosition = animatedPosition(text.optString("name"),
                        (float) text.optDouble("x"), (float) text.optDouble("y"), elapsed, animations);
                applyGroupAnimation(text.optString("group"), textPosition, elapsed);
                float textX = textPosition[0] * width / 100;
                float textY = (float) ((100.0 - textPosition[1]) * height / 100.0);
                if (text.optBoolean("is_input", false)) {
                    float inputWidth = (float) (text.optDouble("w", 30) * width / 100.0);
                    float inputHeight = (float) (text.optDouble("h", 8) * height / 100.0);
                    float top = screenTopPercent(textPosition[1], text.optDouble("h", 8)) * height / 100f;
                    buttonRect.set(textX, top, textX + inputWidth, top + inputHeight);
                    paint.setColor(parseColor(text.optString("background", "#FFFFFFFF")));
                    canvas.drawRoundRect(buttonRect, dp(5), dp(5), paint);
                    paint.setStyle(Paint.Style.STROKE);
                    paint.setStrokeWidth(dp(1));
                    paint.setColor(Color.rgb(150, 125, 190));
                    canvas.drawRoundRect(buttonRect, dp(5), dp(5), paint);
                    paint.setStyle(Paint.Style.FILL);
                    int inputTextColor = parseColor(text.optString("color", "#20202A"));
                    paint.setColor(Color.argb(Math.round(Color.alpha(inputTextColor)
                            * Math.max(0f, Math.min(1f, (float) text.optDouble("opacity", 1.0)))),
                            Color.red(inputTextColor), Color.green(inputTextColor), Color.blue(inputTextColor)));
                    paint.setTextAlign(Paint.Align.LEFT);
                    paint.setTextSize(Math.max(dp(10), Math.min(inputHeight * 0.72f, textSize)));
                    String shown = textValue.isEmpty() ? text.optString("placeholder", "") : textValue;
                    if (!textValue.isEmpty() || !shown.isEmpty())
                        canvas.drawText(shown, buttonRect.left + dp(8),
                                buttonRect.centerY() - (paint.ascent() + paint.descent()) * 0.5f, paint);
                } else {
                    // Do not auto-shrink oversized text to fit. The viewport clip
                    // removes only the pixels outside the preview; the requested
                    // font size and position remain unchanged.
                    canvas.drawText(textValue, textX, textY, paint);
                }
            }
            drawSelected2DOutline(canvas, width, height);
            JSONArray buttons = state.optJSONArray("buttons");
            if (buttons != null) {
                paint.setTextAlign(Paint.Align.CENTER);
                paint.setTextSize(dp(12));
                for (int i = 0; i < buttons.length(); i++) {
                    JSONObject button = buttons.optJSONObject(i);
                    if (button == null || !button.optBoolean("visible", true)) continue;
                    float[] buttonPosition = animatedPosition(button.optString("name"),
                            (float) button.optDouble("x"), (float) button.optDouble("y"), elapsed, animations);
                    applyGroupAnimation(button.optString("group"), buttonPosition, elapsed);
                    float left = buttonPosition[0] * width / 100;
                    float top = screenTopPercent(buttonPosition[1], button.optDouble("h")) * height / 100;
                    float right = (buttonPosition[0] + (float) button.optDouble("w")) * width / 100;
                    float bottom = top + (float) button.optDouble("h") * height / 100;
                    int buttonColor = parseColor(button.optString("color", "#7043BE"));
                    float buttonOpacity = (float) Math.max(0f, Math.min(1f, button.optDouble("opacity", 1.0)));
                    paint.setColor(Color.argb(Math.round(Color.alpha(buttonColor) * buttonOpacity),
                            Color.red(buttonColor), Color.green(buttonColor), Color.blue(buttonColor)));
                    buttonRect.set(left, top, right, bottom);
                    String buttonGradient = button.optString("gradient", "");
                    if (!buttonGradient.isEmpty()) {
                        double angle = Math.toRadians(button.optDouble("gradient_angle", 90));
                        float dx = (float) Math.cos(angle) * buttonRect.width() * 0.5f;
                        float dy = (float) Math.sin(angle) * buttonRect.height() * 0.5f;
                        int gradientEnd = parseColor(buttonGradient);
                        gradientEnd = Color.argb(Math.round(Color.alpha(gradientEnd) * buttonOpacity),
                                Color.red(gradientEnd), Color.green(gradientEnd), Color.blue(gradientEnd));
                        paint.setShader(new LinearGradient(buttonRect.centerX() - dx,
                                buttonRect.centerY() - dy, buttonRect.centerX() + dx,
                                buttonRect.centerY() + dy, paint.getColor(), gradientEnd,
                                Shader.TileMode.CLAMP));
                    } else paint.setShader(null);
                    String buttonShadow = button.optString("shadow", "");
                    if (!buttonShadow.isEmpty()) {
                        paint.setShadowLayer(dp((float) button.optDouble("shadow_blur", 0)),
                                dp((float) button.optDouble("shadow_x", 0)),
                                dp((float) button.optDouble("shadow_y", 0)), parseColor(buttonShadow));
                    }
                    float radius = (float) Math.max(0, button.optDouble("radius", 7));
                    radius = Math.min(dp(radius), Math.min(buttonRect.width(), buttonRect.height()) / 2f);
                    if (radius > 0) canvas.drawRoundRect(buttonRect, radius, radius, paint);
                    else canvas.drawRect(buttonRect, paint);
                    paint.clearShadowLayer();
                    paint.setShader(null);
                    int labelColor = parseColor(button.optString("text_color", "#FFFFFF"));
                    paint.setColor(Color.argb(Math.round(Color.alpha(labelColor) * Math.max(0f,
                            Math.min(1f, (float) button.optDouble("opacity", 1.0)))), Color.red(labelColor),
                            Color.green(labelColor), Color.blue(labelColor)));
                    paint.setTypeface(editor3D
                            ? android.graphics.Typeface.create("sans-serif", button.optBoolean("bold", true)
                                ? android.graphics.Typeface.BOLD : android.graphics.Typeface.NORMAL)
                            : button.optBoolean("bold", true) ? fixedUiFontBold : fixedUiFont);
                    paint.setTextSize((float) (button.optDouble("text_size", 0.34)
                            * Math.min(buttonRect.height(), buttonRect.width())));
                    String[] labelLines = button.optString("label").split("\n", -1);
                    float lineHeight = paint.getTextSize() * 1.12f;
                    float firstBaseline = (top + bottom) * 0.5f
                            - (labelLines.length - 1) * lineHeight * 0.5f
                            - (paint.ascent() + paint.descent()) * 0.5f;
                    for (int line = 0; line < labelLines.length; line++)
                        canvas.drawText(labelLines[line], (left + right) * 0.5f,
                                firstBaseline + line * lineHeight, paint);
                    if (button.optString("name").equals(state.optString("focused_widget", ""))) {
                        paint.setStyle(Paint.Style.STROKE);
                        paint.setStrokeWidth(dp(2));
                        paint.setColor(Color.rgb(196, 181, 253));
                        canvas.drawRoundRect(buttonRect, dp(4), dp(4), paint);
                        paint.setStyle(Paint.Style.FILL);
                    }
                }
            }
            if (editor3D) draw3DEngineLogo(canvas, width, height);
            if (animating) postInvalidateDelayed(16);
            if ((blocks == null || blocks.length() == 0) && sprites.isEmpty() && pixelBuffers.isEmpty() && models.isEmpty()
                    && (buttons == null || buttons.length() == 0)
                    && (textItems == null || textItems.isEmpty())) {
                paint.setColor(Color.LTGRAY);
                paint.setTextAlign(Paint.Align.CENTER);
                paint.setTextSize(dp(14));
                canvas.drawText("No UI elements were created by this run", width / 2, height / 2, paint);
            }
            canvas.restore();
        }

        @Override
        public boolean onKeyDown(int keyCode, android.view.KeyEvent event) {
            if (editor2D || editor3D || menuToolbar) return super.onKeyDown(keyCode, event);
            if (keyCode == android.view.KeyEvent.KEYCODE_TAB) {
                JSONArray order = state.optJSONArray("focus_order");
                if (order == null || order.length() == 0) return super.onKeyDown(keyCode, event);
                String current = state.optString("focused_widget", "");
                int currentIndex = -1;
                for (int i = 0; i < order.length(); i++) {
                    if (current.equals(order.optString(i))) { currentIndex = i; break; }
                }
                boolean backwards = event.isShiftPressed();
                int nextIndex = currentIndex < 0
                        ? (backwards ? order.length() - 1 : 0)
                        : (currentIndex + (backwards ? -1 : 1) + order.length()) % order.length();
                String next = order.optString(nextIndex, "");
                if (!next.isEmpty()) {
                    executor.execute(() -> {
                        String result = nativeSetFocusedWidget(next);
                        runOnUiThread(() -> applyState(result));
                    });
                    return true;
                }
            }
            if (keyCode == android.view.KeyEvent.KEYCODE_ENTER ||
                    keyCode == android.view.KeyEvent.KEYCODE_SPACE) {
                String focused = state.optString("focused_widget", "");
                JSONArray buttons = state.optJSONArray("buttons");
                if (buttons != null && !focused.isEmpty()) {
                    for (int i = 0; i < buttons.length(); i++) {
                        JSONObject button = buttons.optJSONObject(i);
                        if (button != null && focused.equals(button.optString("name"))) {
                            runButton(button.optInt("index", i));
                            return true;
                        }
                    }
                }
            }
            return super.onKeyDown(keyCode, event);
        }

        @Override
        public boolean onTouchEvent(MotionEvent event) {
            if (editor2D || editor3D) return handleEditorTouch(event);
            if (event.getAction() == MotionEvent.ACTION_DOWN) {
                requestFocus();
                if (menuToolbar) return true;
                touchSequence++;
                touchStartX = event.getX();
                touchStartY = event.getY();
                swipeDetected = false;
                releaseSwipes();
                nativeSetMobileInput("mobile_tap", "press");
                nativeSetMobileInput("mobile_hold", "press");
                nativeSetPointer(event.getPointerId(0),
                        getWidth() == 0 ? 0 : event.getX() * 100f / getWidth(),
                        getHeight() == 0 ? 0 : 100f - event.getY() * 100f / getHeight(), true);
                updateJoystickTouch(event.getPointerId(0), event.getX(), event.getY(), true);
                return true;
            }
            if (event.getActionMasked() == MotionEvent.ACTION_POINTER_DOWN) {
                int index = event.getActionIndex();
                nativeSetPointer(event.getPointerId(index),
                        getWidth() == 0 ? 0 : event.getX(index) * 100f / getWidth(),
                        getHeight() == 0 ? 0 : 100f - event.getY(index) * 100f / getHeight(), true);
                updateJoystickTouch(event.getPointerId(index), event.getX(index), event.getY(index), true);
                return true;
            }
            if (event.getActionMasked() == MotionEvent.ACTION_POINTER_UP) {
                int index = event.getActionIndex();
                nativeSetPointer(event.getPointerId(index),
                        getWidth() == 0 ? 0 : event.getX(index) * 100f / getWidth(),
                        getHeight() == 0 ? 0 : 100f - event.getY(index) * 100f / getHeight(), false);
                updateJoystickTouch(event.getPointerId(index), event.getX(index), event.getY(index), false);
                return true;
            }
            if (event.getAction() == MotionEvent.ACTION_MOVE) {
                for (int pointer = 0; pointer < event.getPointerCount(); pointer++) {
                    nativeSetPointer(event.getPointerId(pointer),
                            getWidth() == 0 ? 0 : event.getX(pointer) * 100f / getWidth(),
                            getHeight() == 0 ? 0 : 100f - event.getY(pointer) * 100f / getHeight(), true);
                    updateJoystickTouch(event.getPointerId(pointer), event.getX(pointer), event.getY(pointer), true);
                }
                if (swipeDetected) return true;
                float deltaX = event.getX() - touchStartX;
                float deltaY = event.getY() - touchStartY;
                if (Math.max(Math.abs(deltaX), Math.abs(deltaY)) >= dp(32)) {
                    if (Math.abs(deltaX) > Math.abs(deltaY)) {
                        nativeSetMobileInput(deltaX < 0 ? MOBILE_SWIPES[0] : MOBILE_SWIPES[1], "press");
                    } else {
                        nativeSetMobileInput(deltaY < 0 ? MOBILE_SWIPES[2] : MOBILE_SWIPES[3], "press");
                    }
                    swipeDetected = true;
                }
                return true;
            }
            if (event.getAction() == MotionEvent.ACTION_UP) {
                nativeSetPointer(event.getPointerId(0),
                        getWidth() == 0 ? 0 : event.getX() * 100f / getWidth(),
                        getHeight() == 0 ? 0 : 100f - event.getY() * 100f / getHeight(), false);
                updateJoystickTouch(event.getPointerId(0), event.getX(), event.getY(), false);
                if (menuToolbar) {
                    int tappedButton = hitButton(event.getX(), event.getY());
                    JSONArray toolbarButtons = state.optJSONArray("buttons");
                    if (tappedButton >= 0 && toolbarButtons != null) {
                        for (int i = 0; i < toolbarButtons.length(); i++) {
                            JSONObject item = toolbarButtons.optJSONObject(i);
                            if (item != null && item.optInt("index", i) == tappedButton) {
                                onTrgStudioAction(item.optString("name", "menu"));
                                break;
                            }
                        }
                    }
                    performClick();
                    return true;
                }
                nativeSetMobileInput("mobile_hold", "released");
                int buttonIndex = hitButton(event.getX(), event.getY());
                if (buttonIndex < 0) {
                    String inputName = hitInput(event.getX(), event.getY());
                    if (!inputName.isEmpty()) {
                        showInputDialog(inputName);
                        nativeSetMobileInput("mobile_tap", "released");
                        releaseSwipes();
                        performClick();
                        return true;
                    }
                }
                int sequence = touchSequence;
                if (buttonIndex >= 0 && studioMenuPreview == this) {
                    String action = buttonName(buttonIndex);
                    nativeSetMobileInput("mobile_tap", "released");
                    if (!action.isEmpty()) onTrgStudioAction(action);
                    postDelayed(() -> {
                        if (sequence == touchSequence) releaseSwipes();
                    }, 150);
                } else if (buttonIndex >= 0) {
                    String tappedName = buttonName(buttonIndex);
                    if (editor3D && "reset_view".equals(tappedName)) {
                        cameraYaw = 0.48f;
                        cameraPitch = 0.32f;
                        cameraZoom = 1.0f;
                        invalidate();
                    }
                    runButton(buttonIndex);
                    postDelayed(() -> {
                        if (sequence == touchSequence) releaseSwipes();
                    }, 150);
                } else {
                    postDelayed(() -> {
                        if (sequence == touchSequence) {
                            nativeSetMobileInput("mobile_tap", "released");
                            releaseSwipes();
                        }
                    }, 150);
                }
                performClick();
                return true;
            }
            if (event.getAction() == MotionEvent.ACTION_CANCEL) {
                for (int pointer = 0; pointer < event.getPointerCount(); pointer++) {
                    nativeSetPointer(event.getPointerId(pointer),
                            getWidth() == 0 ? 0 : event.getX(pointer) * 100f / getWidth(),
                            getHeight() == 0 ? 0 : 100f - event.getY(pointer) * 100f / getHeight(), false);
                    updateJoystickTouch(event.getPointerId(pointer), event.getX(pointer), event.getY(pointer), false);
                }
                touchSequence++;
                nativeSetMobileInput("mobile_hold", "released");
                nativeSetMobileInput("mobile_tap", "released");
                releaseSwipes();
                return true;
            }
            return true;
        }

        private EditorHit hitEditorObject(float px, float py) {
            if (getWidth() <= 0 || getHeight() <= 0) return null;
            float x = px * 100f / getWidth();
            float y = 100f - py * 100f / getHeight();
            if (y < 52 || y > 87) return null;
            if (editor3D) {
                for (int i = models.size() - 1; i >= 0; i--) {
                    JSONObject model = models.get(i);
                    if (!model.optBoolean("visible", true)) continue;
                    float[] center = project3DPoint(model.optDouble("x"), model.optDouble("y"),
                            model.optDouble("z"), getWidth(), getHeight());
                    float radius = Math.max(dp(22), (float) Math.max(model.optDouble("w", 2),
                            Math.max(model.optDouble("h", 2), model.optDouble("d", 2)))
                            * Math.min(getWidth(), getHeight()) * 0.115f * cameraZoom * center[2] * 0.85f);
                    if (Math.hypot(px - center[0], py - center[1]) <= radius)
                        return new EditorHit("3d", model.optString("name"));
                }
                return null;
            }
            for (int i = orderedBlocks.size() - 1; i >= 0; i--) {
                JSONObject item = orderedBlocks.get(i);
                String name = item.optString("name");
                if (!item.optBoolean("visible", true) || name.startsWith("EDITOR_")
                        || name.startsWith("GRID_") || name.equals("CANVAS")
                        || name.equals("CANVAS_FRAME") || name.equals("VIEWPORT")
                        || name.equals("VIEWPORT_FRAME") || name.startsWith("FLOOR_")) continue;
                if (inside(x, y, item.optDouble("x"), item.optDouble("y"),
                        item.optDouble("w"), item.optDouble("h"))) return new EditorHit("block", name);
            }
            for (int i = sprites.size() - 1; i >= 0; i--) {
                JSONObject item = sprites.get(i);
                if (item.optBoolean("visible", true) && inside(x, y, item.optDouble("x"),
                        item.optDouble("y"), item.optDouble("w"), item.optDouble("h")))
                    return new EditorHit("sprite", item.optString("name"));
            }
            JSONArray buttonArray = state.optJSONArray("buttons");
            if (buttonArray != null) for (int i = buttonArray.length() - 1; i >= 0; i--) {
                JSONObject item = buttonArray.optJSONObject(i);
                if (item != null && item.optBoolean("visible", true) && inside(x, y,
                        item.optDouble("x"), item.optDouble("y"), item.optDouble("w"), item.optDouble("h")))
                    return new EditorHit("button", item.optString("name"));
            }
            JSONArray textArray = state.optJSONArray("texts");
            if (textArray != null) for (int i = textArray.length() - 1; i >= 0; i--) {
                JSONObject item = textArray.optJSONObject(i);
                if (item == null || !item.optBoolean("visible", true)) continue;
                double size = item.optDouble("size", 4);
                double textWidth = Math.max(size, item.optString("value").length() * size * 0.58);
                if (inside(x, y, item.optDouble("x"), item.optDouble("y") - size,
                        textWidth, size * 1.4)) return new EditorHit("text", item.optString("name"));
            }
            return null;
        }

        private boolean inside(double x, double y, double left, double top, double width, double height) {
            return x >= left && x <= left + width && y >= top && y <= top + height;
        }

        private float span(MotionEvent event) {
            if (event.getPointerCount() < 2) return 0;
            return (float) Math.hypot(event.getX(0) - event.getX(1), event.getY(0) - event.getY(1));
        }

        private boolean handleEditorTouch(MotionEvent event) {
            int action = event.getActionMasked();
            if (action == MotionEvent.ACTION_DOWN) {
                touchSequence++;
                lastEditorX = event.getX();
                lastEditorY = event.getY();
                editorMoved = false;
                editorGestureMode = 0;
                EditorHit hit = hitEditorObject(lastEditorX, lastEditorY);
                if (hit != null) {
                    selectedEditorKind = hit.kind;
                    selectedEditorName = hit.name;
                    applyEditorTransform(nativeSetEditorSelection(selectedEditorName));
                    status.setText("Selected: " + selectedEditorName);
                    editorObjectDragging = true;
                    editorGestureMode = 1;
                } else {
                    editorObjectDragging = false;
                    if (editor3D && lastEditorY * 100f / Math.max(1, getHeight()) >= 13f
                            && lastEditorY * 100f / Math.max(1, getHeight()) <= 48f) editorGestureMode = 2;
                }
                invalidate();
                return true;
            }
            if (action == MotionEvent.ACTION_POINTER_DOWN && editor3D && editorGestureMode == 2
                    && event.getPointerCount() >= 2) {
                editorGestureMode = 3;
                editorObjectDragging = false;
                lastPinchSpan = Math.max(1, span(event));
                lastPinchCenterX = (event.getX(0) + event.getX(1)) * 0.5f;
                lastPinchCenterY = (event.getY(0) + event.getY(1)) * 0.5f;
                return true;
            }
            if (action == MotionEvent.ACTION_MOVE) {
                if (editor3D && editorGestureMode == 3 && event.getPointerCount() >= 2) {
                    float currentSpan = Math.max(1, span(event));
                    float centerX = (event.getX(0) + event.getX(1)) * 0.5f;
                    float centerY = (event.getY(0) + event.getY(1)) * 0.5f;
                    if (lastPinchSpan > 0) cameraZoom = Math.max(0.3f, Math.min(4.0f,
                            cameraZoom * currentSpan / lastPinchSpan));
                    cameraYaw += (centerX - lastPinchCenterX) * 0.006f;
                    cameraPitch = Math.max(-1.25f, Math.min(1.25f,
                            cameraPitch + (centerY - lastPinchCenterY) * 0.006f));
                    lastPinchSpan = currentSpan;
                    lastPinchCenterX = centerX;
                    lastPinchCenterY = centerY;
                    editorMoved = true;
                    invalidate();
                    return true;
                }
                float x = event.getX();
                float y = event.getY();
                float dx = x - lastEditorX;
                float dy = y - lastEditorY;
                if (Math.abs(dx) + Math.abs(dy) > dp(2)) editorMoved = true;
                if (editorGestureMode == 1 && !selectedEditorName.isEmpty()) {
                    if (editor2D) {
                        String result = nativeTransformEditorObject("2d", selectedEditorName,
                                dx * 100f / Math.max(1, getWidth()),
                                -dy * 100f / Math.max(1, getHeight()), 0);
                        applyEditorTransform(result);
                    } else if (editor3D) {
                        float unit = 1f / Math.max(1f, Math.min(getWidth(), getHeight()) * 0.115f * cameraZoom);
                        float worldX = dx * unit * (float) Math.cos(cameraYaw);
                        float worldZ = -dx * unit * (float) Math.sin(cameraYaw);
                        float worldY = -dy * unit;
                        String result = nativeTransformEditorObject("3d", selectedEditorName, worldX, worldY, worldZ);
                        applyEditorTransform(result);
                    }
                } else if (editor3D && editorGestureMode == 2) {
                    cameraYaw += dx * 0.008f;
                    cameraPitch = Math.max(-1.25f, Math.min(1.25f, cameraPitch + dy * 0.008f));
                    invalidate();
                }
                lastEditorX = x;
                lastEditorY = y;
                return true;
            }
            if (action == MotionEvent.ACTION_POINTER_UP) {
                if (editor3D) {
                    float touchY = event.getY(event.getActionIndex()) * 100f / Math.max(1, getHeight());
                    editorGestureMode = touchY >= 13f && touchY <= 48f ? 2 : 0;
                    if (event.getPointerCount() > 1) {
                        int remaining = event.getActionIndex() == 0 ? 1 : 0;
                        lastEditorX = event.getX(remaining);
                        lastEditorY = event.getY(remaining);
                    }
                }
                return true;
            }
            if (action == MotionEvent.ACTION_UP) {
                int tappedButton = hitButton(event.getX(), event.getY());
                if (!editorMoved && tappedButton >= 0) {
                    String actionName = buttonName(tappedButton);
                    if ("copy_code".equalsIgnoreCase(actionName)) copySelectedObjectCode();
                    else if ("reset_view".equalsIgnoreCase(actionName)) {
                        cameraYaw = 0.48f;
                        cameraPitch = 0.32f;
                        cameraZoom = 1.0f;
                        invalidate();
                    } else runButton(tappedButton);
                } else if (!editorMoved && selectedEditorName.isEmpty()) {
                    EditorHit hit = hitEditorObject(event.getX(), event.getY());
                    if (hit != null) {
                        selectedEditorKind = hit.kind;
                        selectedEditorName = hit.name;
                        invalidate();
                    }
                }
                editorObjectDragging = false;
                editorGestureMode = 0;
                performClick();
                return true;
            }
            if (action == MotionEvent.ACTION_CANCEL) {
                editorObjectDragging = false;
                editorGestureMode = 0;
                return true;
            }
            return true;
        }

        private void applyEditorTransform(String rawState) {
            try {
                JSONObject next = new JSONObject(rawState);
                lastRunState = next;
                state = next;
                updatedAt = SystemClock.uptimeMillis();
                orderedBlocks.clear();
                textItems.clear();
                sprites.clear();
                models.clear();
                JSONArray modelArray = state.optJSONArray("models");
                if (modelArray != null) for (int i = 0; i < modelArray.length(); i++) {
                    JSONObject item = modelArray.optJSONObject(i);
                    if (item != null) models.add(item);
                }
                JSONArray spriteArray = state.optJSONArray("sprites");
                if (spriteArray != null) for (int i = 0; i < spriteArray.length(); i++) {
                    JSONObject item = spriteArray.optJSONObject(i);
                    if (item != null) sprites.add(item);
                }
                JSONArray blockArray = state.optJSONArray("blocks");
                if (blockArray != null) for (int i = 0; i < blockArray.length(); i++) {
                    JSONObject item = blockArray.optJSONObject(i);
                    if (item != null) orderedBlocks.add(item);
                }
                orderedBlocks.sort((first, second) -> Integer.compare(first.optInt("z"), second.optInt("z")));
                JSONArray textArray = state.optJSONArray("texts");
                if (textArray != null) for (int i = 0; i < textArray.length(); i++) {
                    JSONObject item = textArray.optJSONObject(i);
                    if (item != null) textItems.add(item);
                }
                refreshPixelBufferState();

                invalidate();
            } catch (JSONException exception) {
                status.setText("Editor update failed: " + exception.getMessage());
            }
        }

        private void copySelectedObjectCode() {
            String name = selectedEditorName;
            if (name.isEmpty() || (editor3D
                    ? findJsonObject(state.optJSONArray("models"), name) == null
                    : findJsonObject(state.optJSONArray("blocks"), name) == null
                        && findJsonObject(state.optJSONArray("buttons"), name) == null
                        && findJsonObject(state.optJSONArray("texts"), name) == null)) {
                String labelName = editor3D ? "model_label" : "object_label";
                JSONArray labels = state.optJSONArray("texts");
                if (labels != null) for (int i = 0; i < labels.length(); i++) {
                    JSONObject label = labels.optJSONObject(i);
                    if (label != null && labelName.equals(label.optString("name"))) {
                        String value = label.optString("value");
                        if (!value.startsWith("No ")) name = value;
                        break;
                    }
                }
            }
            if (name.isEmpty()) {
                Toast.makeText(MainActivity.this, "Select an object first", Toast.LENGTH_SHORT).show();
                return;
            }
            String code = null;
            if (editor3D) {
                JSONObject model = findJsonObject(state.optJSONArray("models"), name);
                if (model != null) {
                    if ("sphere".equals(model.optString("shape"))) {
                        code = "3d sphere " + name + " x " + number(model.optDouble("x"))
                                + " y " + number(model.optDouble("y")) + " z " + number(model.optDouble("z"))
                                + " size " + number(model.optDouble("w")) + " color " + model.optString("color")
                                + rotationSource(model, name);
                    } else {
                        code = "3d box " + name + " x " + number(model.optDouble("x"))
                                + " y " + number(model.optDouble("y")) + " z " + number(model.optDouble("z"))
                                + " w " + number(model.optDouble("w")) + " h " + number(model.optDouble("h"))
                                + " d " + number(model.optDouble("d")) + " color " + model.optString("color")
                                + rotationSource(model, name);
                    }
                }
            } else {
                JSONObject block = findJsonObject(state.optJSONArray("blocks"), name);
                if (block != null) {
                    code = "block z " + block.optInt("z") + " x " + number(block.optDouble("x"))
                            + " y " + number(block.optDouble("y")) + " h " + number(block.optDouble("h"))
                            + " w " + number(block.optDouble("w")) + " color " + block.optString("color")
                            + " shape " + block.optString("shape", "square") + " name " + name;
                } else {
                    JSONObject button = findJsonObject(state.optJSONArray("buttons"), name);
                    if (button != null) {
                        code = "button " + name + " \"" + escapeCode(button.optString("label")) + "\" x "
                                + number(button.optDouble("x")) + " y " + number(button.optDouble("y"))
                                + " w " + number(button.optDouble("w")) + " h " + number(button.optDouble("h"))
                                + " color " + button.optString("color") + " ( say \"Clicked " + name + "\" )";
                    } else {
                        JSONObject text = findJsonObject(state.optJSONArray("texts"), name);
                        if (text != null) {
                            code = "text " + name + " \"" + escapeCode(text.optString("value")) + "\" x "
                                    + number(text.optDouble("x")) + " y " + number(text.optDouble("y"))
                                    + " size " + number(text.optDouble("size")) + " color " + text.optString("color");
                        }
                    }
                }
            }
            if (code == null) {
                Toast.makeText(MainActivity.this, "Could not find the selected object", Toast.LENGTH_SHORT).show();
                return;
            }
            code = (editor3D ? "add (3d)\n" : "add (ui)\n") + code;
            ClipboardManager clipboard = (ClipboardManager) getSystemService(CLIPBOARD_SERVICE);
            if (clipboard != null) {
                clipboard.setPrimaryClip(ClipData.newPlainText("TRG object source", code));
                Toast.makeText(MainActivity.this, "TRG creation code copied", Toast.LENGTH_SHORT).show();
            }
        }

        private String escapeCode(String value) {
            return value.replace("\\", "\\\\").replace("\"", "\\\"");
        }

        private String number(double value) {
            return String.format(Locale.US, "%.3f", value).replaceAll("0+$", "").replaceAll("\\.$", "");
        }

        private void releaseSwipes() {
            for (String swipe : MOBILE_SWIPES) nativeSetMobileInput(swipe, "released");
        }

        private String buttonName(int index) {
            JSONArray buttons = state.optJSONArray("buttons");
            if (buttons == null) return "";
            for (int i = 0; i < buttons.length(); i++) {
                JSONObject button = buttons.optJSONObject(i);
                if (button != null && button.optInt("index", i) == index)
                    return button.optString("name", "");
            }
            return "";
        }

        private String hitInput(float x, float y) {
            JSONArray texts = state.optJSONArray("texts");
            if (texts == null || getWidth() <= 0 || getHeight() <= 0) return "";
            for (int i = texts.length() - 1; i >= 0; i--) {
                JSONObject input = texts.optJSONObject(i);
                if (input == null || !input.optBoolean("is_input", false)
                        || !input.optBoolean("visible", true) || input.optBoolean("noclip", false)) continue;
                float left = (float) (input.optDouble("x") * getWidth() / 100.0);
                float top = (float) ((100.0 - input.optDouble("y") - input.optDouble("h", 8)) * getHeight() / 100.0);
                float right = left + (float) (input.optDouble("w", 30) * getWidth() / 100.0);
                float bottom = top + (float) (input.optDouble("h", 8) * getHeight() / 100.0);
                if (x >= left && x < right && y >= top && y < bottom) {
                    int inputZ = input.optInt("z", 300000);
                    JSONArray sprites = state.optJSONArray("sprites");
                    if (sprites != null) for (int j = 0; j < sprites.length(); j++) {
                        JSONObject overlay = sprites.optJSONObject(j);
                        if (overlay == null || !overlay.optBoolean("visible", true)
                                || overlay.optBoolean("noclip", false) || overlay.optInt("z", 0) <= inputZ) continue;
                        float ol = (float) (overlay.optDouble("x") * getWidth() / 100.0);
                        float ot = (float) ((100.0 - overlay.optDouble("y") - overlay.optDouble("h")) * getHeight() / 100.0);
                        float or = (float) ((overlay.optDouble("x") + overlay.optDouble("w")) * getWidth() / 100.0);
                        float ob = ot + (float) (overlay.optDouble("h") * getHeight() / 100.0);
                        if (x >= ol && x < or && y >= ot && y < ob) return "";
                    }
                    JSONArray blocks = state.optJSONArray("blocks");
                    if (blocks != null) for (int j = 0; j < blocks.length(); j++) {
                        JSONObject overlay = blocks.optJSONObject(j);
                        if (overlay == null || !overlay.optBoolean("visible", true)
                                || overlay.optBoolean("noclip", false) || overlay.optInt("z", 0) <= inputZ) continue;
                        float ol = (float) (overlay.optDouble("x") * getWidth() / 100.0);
                        float ot = (float) ((100.0 - overlay.optDouble("y") - overlay.optDouble("h")) * getHeight() / 100.0);
                        float or = (float) ((overlay.optDouble("x") + overlay.optDouble("w")) * getWidth() / 100.0);
                        float ob = ot + (float) (overlay.optDouble("h") * getHeight() / 100.0);
                        if (x >= ol && x < or && y >= ot && y < ob) return "";
                    }
                    return input.optString("name");
                }
            }
            return "";
        }

        private void showInputDialog(String name) {
            showInlineUiInput(name);
        }

        private int hitButton(float x, float y) {
            JSONArray buttons = state.optJSONArray("buttons");
            if (buttons == null || getWidth() == 0 || getHeight() == 0) return -1;
            JSONArray order = state.optJSONArray("button_order");
            if (order != null && order.length() > 0) {
                for (int j = order.length() - 1; j >= 0; j--) {
                    String name = order.optString(j, "");
                    for (int i = 0; i < buttons.length(); i++) {
                        JSONObject button = buttons.optJSONObject(i);
                        if (button == null || !name.equals(button.optString("name")) ||
                                !button.optBoolean("visible", true) || button.optBoolean("noclip", false)) continue;
                        float left = (float) (button.optDouble("x") * getWidth() / 100);
                        float top = (float) ((100.0 - button.optDouble("y") - button.optDouble("h")) * getHeight() / 100);
                        float right = (float) ((button.optDouble("x") + button.optDouble("w")) * getWidth() / 100);
                        float bottom = top + (float) (button.optDouble("h") * getHeight() / 100);
                        if (x >= left && x < right && y >= top && y < bottom)
                            return button.optInt("index", i);
                    }
                }
            }
            // Some UI states omit button_order or contain stale names. Never
            // make the buttons untappable just because the optional order list
            // is missing or incomplete.
            for (int i = buttons.length() - 1; i >= 0; i--) {
                JSONObject button = buttons.optJSONObject(i);
                if (button == null || !button.optBoolean("visible", true) || button.optBoolean("noclip", false)) continue;
                float left = (float) (button.optDouble("x") * getWidth() / 100);
                float top = (float) ((100.0 - button.optDouble("y") - button.optDouble("h")) * getHeight() / 100);
                float right = (float) ((button.optDouble("x") + button.optDouble("w")) * getWidth() / 100);
                float bottom = top + (float) (button.optDouble("h") * getHeight() / 100);
                if (x >= left && x < right && y >= top && y < bottom) return button.optInt("index", i);
            }
            return -1;
        }

        @Override
        public boolean performClick() {
            super.performClick();
            return true;
        }

        private int parseColor(String source) {
            Integer cached = colorCache.get(source);
            if (cached != null) return cached;
            int parsed = Color.MAGENTA;
            try {
                if (source.startsWith("##") && source.length() == 8) {
                    long channels = Long.parseLong(source.substring(2), 16);
                    int blue = (int) ((channels >> 16) & 255);
                    int red = (int) ((channels >> 8) & 255);
                    int green = (int) (channels & 255);
                    parsed = Color.rgb(red, green, blue);
                } else if (source.startsWith("#")) {
                    parsed = Color.parseColor(source);
                } else if (source.startsWith("0x") || source.startsWith("0X")) {
                    long value = Long.parseLong(source.substring(2), 16);
                    if (source.length() > 8) parsed = (int) value;
                    else parsed = Color.rgb((int) ((value >> 16) & 255), (int) ((value >> 8) & 255), (int) (value & 255));
                }
            } catch (IllegalArgumentException ignored) {
                parsed = Color.MAGENTA;
            }
            if (colorCache.size() >= 128) colorCache.clear();
            colorCache.put(source, parsed);
            return parsed;
        }
    }
}
