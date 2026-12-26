#!/usr/bin/env bash
# Build TRG Studio for Android and collect the language documentation in Info/.
set -Eeuo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
ANDROID_DIR="$ROOT/android-app"
GRADLEW="$ANDROID_DIR/gradlew"
APK_SOURCE="$ANDROID_DIR/app/build/outputs/apk/debug/app-debug.apk"
APK_OUTPUT="$ROOT/TRG-Studio.apk"
INFO_DIR="$ROOT/Info"

fail() {
    printf '\nERROR: %s\n' "$*" >&2
    exit 1
}

printf '%s\n' '========================================'
printf '%s\n' '       TRG STUDIO - ANDROID BUILDER'
printf '%s\n' '========================================'

[[ -d "$ANDROID_DIR" ]] || fail "android-app/ was not found. Run this script from a complete TRG-code checkout."
[[ -f "$GRADLEW" ]] || fail "Gradle wrapper is missing: $GRADLEW"
[[ -f "$ROOT/manual.txt" ]] || fail "manual.txt is missing."
[[ -f "$ROOT/code.txt" ]] || fail "code.txt is missing."
[[ -f "$ROOT/dictionary.txt" ]] || fail "dictionary.txt is missing."
[[ -f "$ROOT/README.md" ]] || fail "README.md is missing."

command -v java >/dev/null 2>&1 || fail "Java was not found. Install JDK 17 or newer."
JAVA_VERSION="$(java -version 2>&1 | head -n 1)"
printf 'Java: %s\n' "$JAVA_VERSION"

# Find the Android SDK without overriding a valid user configuration.
if [[ -z "${ANDROID_SDK_ROOT:-}" && -n "${ANDROID_HOME:-}" ]]; then
    export ANDROID_SDK_ROOT="$ANDROID_HOME"
fi
if [[ -z "${ANDROID_SDK_ROOT:-}" ]]; then
    for candidate in "$HOME/android-sdk" "$HOME/Android/Sdk" "/data/data/com.termux/files/home/android-sdk"; do
        if [[ -d "$candidate/platforms" ]]; then
            export ANDROID_SDK_ROOT="$candidate"
            break
        fi
    done
fi
if [[ -n "${ANDROID_SDK_ROOT:-}" ]]; then
    export ANDROID_HOME="$ANDROID_SDK_ROOT"
    printf 'Android SDK: %s\n' "$ANDROID_SDK_ROOT"
else
    printf '%s\n' 'Android SDK: using android-app/local.properties or Gradle configuration'
fi

# Termux and desktop builds may use different NDK installation paths.
if [[ -z "${ANDROID_NDK_HOME:-}" && -n "${ANDROID_SDK_ROOT:-}" ]]; then
    if [[ -d "$ANDROID_SDK_ROOT/ndk/28.2.13676358" ]]; then
        export ANDROID_NDK_HOME="$ANDROID_SDK_ROOT/ndk/28.2.13676358"
    elif [[ -d "$ANDROID_SDK_ROOT/ndk/27.3.13750724" ]]; then
        export ANDROID_NDK_HOME="$ANDROID_SDK_ROOT/ndk/27.3.13750724"
    fi
fi
if [[ -n "${ANDROID_NDK_HOME:-}" ]]; then
    printf 'Android NDK: %s\n' "$ANDROID_NDK_HOME"
fi

chmod +x "$GRADLEW" 2>/dev/null || true
printf '\nBuilding :app:assembleDebug...\n'
(
    cd "$ANDROID_DIR"
    ./gradlew --no-daemon --stacktrace :app:assembleDebug
)

[[ -s "$APK_SOURCE" ]] || fail "Gradle finished but the APK was not created at: $APK_SOURCE"
cp -f "$APK_SOURCE" "$APK_OUTPUT"

# Put the four requested, up-to-date reference files together in Info/.
mkdir -p "$INFO_DIR"
cp -f "$ROOT/manual.txt" "$INFO_DIR/manual.txt"
cp -f "$ROOT/code.txt" "$INFO_DIR/code.txt"
cp -f "$ROOT/dictionary.txt" "$INFO_DIR/dictionary.txt"
cp -f "$ROOT/README.md" "$INFO_DIR/README.txt"

# Verify every output before reporting success.
for file in "$APK_OUTPUT" "$INFO_DIR/manual.txt" "$INFO_DIR/code.txt" "$INFO_DIR/dictionary.txt" "$INFO_DIR/README.txt"; do
    [[ -s "$file" ]] || fail "An expected output is missing or empty: $file"
done

printf '\n========================================\n'
printf '%s\n' '             BUILD SUCCESSFUL'
printf '%s\n' '========================================'
printf 'APK: %s\n' "$APK_OUTPUT"
printf 'Documentation folder: %s\n' "$INFO_DIR"
printf '  - manual.txt\n  - code.txt\n  - dictionary.txt\n  - README.txt\n'
printf '\nAPK size: '
du -h "$APK_OUTPUT" | cut -f1
