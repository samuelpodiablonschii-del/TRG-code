#!/usr/bin/env bash
# Build TRG Studio + TRG Workspace from private Termux source checkouts.
# Only finished APKs and documentation are exported to shared storage.
set -Eeuo pipefail

OUTPUT="${HOME}/storage/shared/Download/TRG-code"
SOURCE_PARENT="${HOME}/TRG-code-source"
SOURCE="${SOURCE_PARENT}/TRG-code"
WORKSPACE_PARENT="${HOME}/TRG-workspace-source"
WORKSPACE="${WORKSPACE_PARENT}/TRG-workspace"
STUDIO_PROJECT="${SOURCE}/android-app"
INFO="${OUTPUT}/Info"
STUDIO_REPO="https://github.com/samuelpodiablonschii-del/TRG-code.git"
WORKSPACE_REPO="https://github.com/samuelpodiablonschii-del/TRG-workspace.git"

fail() { printf '\nERROR: %s\n' "$*" >&2; exit 1; }
need() { command -v "$1" >/dev/null 2>&1 || fail "Required command not found: $1"; }

printf '%s\n' '============================================'
printf '%s\n' '       TRG STUDIO + WORKSPACE BUILDER'
printf '%s\n' '============================================'

need git
need studio
need java
mkdir -p "$OUTPUT" "$SOURCE_PARENT" "$WORKSPACE_PARENT" "$INFO"

sync_repo() {
    local url="$1" dir="$2" label="$3"
    if [[ -d "$dir/.git" ]]; then
        printf '\nUpdating %s source...\n' "$label"
        git -C "$dir" fetch --prune origin
        git -C "$dir" pull --ff-only origin main
    elif [[ -e "$dir" ]]; then
        fail "$dir exists but is not a Git checkout. Move it aside before building."
    else
        printf '\nCloning %s source into private Termux storage...\n' "$label"
        git clone --depth 1 --branch main "$url" "$dir"
    fi
}

sync_repo "$STUDIO_REPO" "$SOURCE" "TRG"
sync_repo "$WORKSPACE_REPO" "$WORKSPACE" "TRG Workspace"

[[ -d "$STUDIO_PROJECT" ]] || fail "TRG Studio Android project missing: $STUDIO_PROJECT"
[[ -f "$STUDIO_PROJECT/settings.gradle" ]] || fail "TRG Studio settings.gradle missing."
[[ -f "$WORKSPACE/settings.gradle.kts" ]] || fail "TRG Workspace settings.gradle.kts missing."
[[ -f "$WORKSPACE/app/src/main/cpp/CMakeLists.txt" ]] || fail "TRG Workspace native runtime project is incomplete."

command -v java >/dev/null 2>&1 || fail "JDK 17+ is required."
printf '\nJava: %s\n' "$(java -version 2>&1 | head -n 1)"

if [[ -z "${ANDROID_SDK_ROOT:-}" && -d "$HOME/android-sdk/platforms" ]]; then
    export ANDROID_SDK_ROOT="$HOME/android-sdk"
fi
if [[ -n "${ANDROID_SDK_ROOT:-}" ]]; then
    export ANDROID_HOME="$ANDROID_SDK_ROOT"
    printf 'Android SDK: %s\n' "$ANDROID_SDK_ROOT"
fi

# Studio uses NDK 28.2; Workspace pins NDK 27.2 for its portable C/C++ runtime.
if [[ -n "${ANDROID_SDK_ROOT:-}" ]]; then
    [[ -d "$ANDROID_SDK_ROOT/ndk/28.2.13676358" ]] || studio ndk install 28.2.13676358
    [[ -d "$ANDROID_SDK_ROOT/ndk/27.2.12479018" ]] || studio ndk install 27.2.12479018
fi

build_android() {
    local project="$1" label="$2" output_name="$3"
    printf '\n============================================\n'
    printf 'Building %s...\n' "$label"
    printf 'Project: %s\n' "$project"
    studio build "$project" :app:assembleDebug
    local apk=""
    apk="$(find "$project/app/build/outputs/apk" -type f -name '*debug*.apk' -print -quit 2>/dev/null || true)"
    [[ -n "$apk" && -s "$apk" ]] || fail "$label build finished without producing a debug APK."
    cp -f "$apk" "$OUTPUT/$output_name"
    printf 'Created: %s\n' "$OUTPUT/$output_name"
}

build_android "$STUDIO_PROJECT" "TRG Studio" "TRG-Studio.apk"
build_android "$WORKSPACE" "TRG Workspace" "TRG-Workspace.apk"

# Export current documentation from the same private checkout used to build Studio.
for file in manual.txt code.txt dictionary.txt; do
    [[ -s "$SOURCE/$file" ]] || fail "Missing TRG documentation: $SOURCE/$file"
    cp -f "$SOURCE/$file" "$INFO/$file"
done
[[ -s "$SOURCE/README.md" ]] || fail "Missing TRG README.md"
cp -f "$SOURCE/README.md" "$INFO/README.txt"

for file in "$OUTPUT/TRG-Studio.apk" "$OUTPUT/TRG-Workspace.apk" \
            "$INFO/manual.txt" "$INFO/code.txt" "$INFO/dictionary.txt" "$INFO/README.txt"; do
    [[ -s "$file" ]] || fail "Expected output missing or empty: $file"
done

printf '\n============================================\n'
printf '%s\n' '              BOTH BUILDS SUCCESSFUL'
printf '%s\n' '============================================'
printf 'TRG Studio:    %s\n' "$OUTPUT/TRG-Studio.apk"
printf 'TRG Workspace: %s\n' "$OUTPUT/TRG-Workspace.apk"
printf 'Documentation: %s\n' "$INFO"
printf '\nAPK sizes:\n'
du -h "$OUTPUT/TRG-Studio.apk" "$OUTPUT/TRG-Workspace.apk"
