# TRG on SteamOS (Steam Deck)

TRG's Linux desktop editor uses SDL2 and builds as a native x86-64 ELF application. SteamOS is Arch-based, so use this setup instead of the Ubuntu/WSL instructions.

## What the build produces

- `trg-linux` — native 64-bit Linux ELF executable for TRG Studio.
- `libtrg.so` — TRG shared runtime, also an ELF shared object.

Keep both files in the same directory. The executable uses an origin-relative library path, so it can find `libtrg.so` beside itself.

## Recommended: build in SteamOS Desktop Mode

1. Switch the Steam Deck to **Desktop Mode** and open Konsole.
2. Enable Developer Mode in Steam Settings if it is not already enabled.
3. Check whether the required tools are present:

```bash
g++ --version
pkg-config --modversion sdl2 SDL2_ttf
```

4. If they are missing, SteamOS's system image is read-only by default. The following installs packages into the host system and may need to be repeated after a SteamOS system update:

```bash
sudo steamos-readonly disable
sudo pacman -Syu --needed base-devel pkgconf sdl2 sdl2_ttf ttf-dejavu
sudo steamos-readonly enable
```

If package installation fails, do not force it or remove system protections. Use the Distrobox alternative below.

5. Open the TRG repository directory in Konsole and run:

```bash
chmod +x build-steamos.sh install-steamos.sh
./build-steamos.sh
./install-steamos.sh
```

The build script checks the architecture, required source files, compiler, SDL2 development libraries, and verifies both outputs with `readelf`.

## Distrobox alternative

Distrobox keeps development packages inside a container rather than installing them into the immutable SteamOS host. If Distrobox is available, create an Arch container and install the toolchain there:

```bash
distrobox create --name trg-build --image archlinux:latest
distrobox enter trg-build
sudo pacman -Syu --needed base-devel pkgconf sdl2 sdl2_ttf ttf-dejavu
```

Then enter the container with the TRG repository directory mounted/accessible and run `./build-steamos.sh`. The resulting ELF files can be launched from SteamOS because they link against the system SDL2 libraries; if the host does not provide the required SDL2 runtime libraries, install compatible runtime libraries on the host or package the runtime dependencies before launching.

## Launching TRG

- Desktop Mode: launch **TRG Studio** from the application menu or Desktop shortcut.
- Gaming Mode: in Desktop Mode, open Steam → **Add a Game** → **Add a Non-Steam Game**, select the installed TRG launcher at `~/.local/lib/trg/trg-linux.bin` (or use the `trg-linux` wrapper in `~/.local/bin`), then add it to Steam.
- For controller-friendly use, the editor still primarily expects keyboard and mouse input. Steam Input can map controller controls, but this does not add native gamepad editing controls.

## Troubleshooting

- **No window / SDL error:** launch `trg-linux --studio` from Konsole to see the error output. Confirm the SDL2 and SDL2_ttf runtime libraries are available.
- **Missing font:** install or make the DejaVu Sans fonts available to the system.
- **Black screen in Gaming Mode:** first verify that TRG opens in Desktop Mode. Then add the launcher as a non-Steam game and try the Desktop Mode session before changing Steam launch options.
- **SteamOS update removed build tools:** reinstall the packages or use Distrobox; do not permanently disable SteamOS read-only protections.
