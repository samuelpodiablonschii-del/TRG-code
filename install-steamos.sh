#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
for file in trg-linux libtrg.so install-linux.sh; do
    [[ -f "$ROOT/$file" ]] || {
        echo "Missing $file. Run ./build-steamos.sh first." >&2
        exit 1
    }
done

bash "$ROOT/install-linux.sh"

APP_DIR="${HOME}/.local/share/applications"
DESKTOP_DIR="${HOME}/Desktop"
mkdir -p "$DESKTOP_DIR"

if [[ -f "$APP_DIR/trg-studio.desktop" ]]; then
    install -m 755 "$APP_DIR/trg-studio.desktop" "$DESKTOP_DIR/TRG-Studio.desktop"
fi

if command -v kbuildsycoca6 >/dev/null 2>&1; then
    kbuildsycoca6 --noincremental >/dev/null 2>&1 || true
fi

echo
echo "TRG Studio is installed."
echo "Open it from the application menu or the Desktop shortcut."
echo "To use it in Gaming Mode, add trg-linux as a non-Steam game from Desktop Mode."
