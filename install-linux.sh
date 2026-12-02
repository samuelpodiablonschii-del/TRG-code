#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
BIN_DIR="${HOME}/.local/bin"
LIB_DIR="${HOME}/.local/lib/trg"
APP_DIR="${HOME}/.local/share/applications"
STUDIO_DESKTOP="${APP_DIR}/trg-studio.desktop"
MIME_DIR="${HOME}/.local/share/mime/packages"

for file in trg-linux libtrg.so; do
    if [[ ! -f "${ROOT}/${file}" ]]; then
        echo "Missing ${file}. Run bash build-linux.sh or compile-linux.bat (WSL) first." >&2
        exit 1
    fi
done

install -d "${BIN_DIR}" "${LIB_DIR}" "${APP_DIR}" "${MIME_DIR}"
install -m 755 "${ROOT}/trg-linux" "${LIB_DIR}/trg-linux.bin"
install -m 755 "${ROOT}/libtrg.so" "${LIB_DIR}/libtrg.so"

cat > "${BIN_DIR}/trg-linux" <<'WRAPPER'
#!/usr/bin/env bash
HERE="${HOME}/.local/lib/trg"
export LD_LIBRARY_PATH="${HERE}${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}"
exec "${HERE}/trg-linux.bin" "$@"
WRAPPER
chmod 755 "${BIN_DIR}/trg-linux"

cat > "${MIME_DIR}/trg.xml" <<'MIME'
<?xml version="1.0" encoding="UTF-8"?>
<mime-info xmlns="http://www.freedesktop.org/standards/shared-mime-info">
  <mime-type type="application/x-trg">
    <comment>TRG program</comment>
    <glob pattern="*.trg"/>
  </mime-type>
</mime-info>
MIME

{
    printf '[Desktop Entry]\nType=Application\nName=TRG\nGenericName=TRG Program\nComment=Run a TRG program\n'
    printf 'Exec=%s/trg-linux %%f\n' "${BIN_DIR}"
    printf 'Terminal=true\nCategories=Development;Education;\nMimeType=application/x-trg;\nStartupNotify=true\nActions=Edit;\n\n[Desktop Action Edit]\nName=Edit in TRG Studio\nExec=%s/trg-linux edit %%f\nTerminal=false\n' "${BIN_DIR}"
} > "${APP_DIR}/trg.desktop"

{
    printf '[Desktop Entry]\nType=Application\nName=TRG Studio\nGenericName=TRG IDE\nComment=Edit and run TRG programs\n'
    printf 'Exec=%s/trg-linux --studio\n' "${BIN_DIR}"
    printf 'Terminal=false\nCategories=Development;Education;\nStartupNotify=true\n'
} > "${STUDIO_DESKTOP}"

chmod 644 "${MIME_DIR}/trg.xml" "${APP_DIR}/trg.desktop" "${STUDIO_DESKTOP}"
if command -v update-mime-database >/dev/null 2>&1; then
    update-mime-database "${HOME}/.local/share/mime"
fi
if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database "${APP_DIR}"
fi
if command -v xdg-mime >/dev/null 2>&1; then
    xdg-mime default trg.desktop application/x-trg || true
fi

case ":${PATH}:" in
    *":${BIN_DIR}:"*) ;;
    *) echo "Add ${BIN_DIR} to PATH to use trg-linux from a terminal." ;;
esac

echo "TRG installed for this Linux user."
echo "Double-click .trg files to run them (your desktop environment may need a refresh)."
echo "Launch TRG Studio from your applications menu or run: trg-linux --studio"
