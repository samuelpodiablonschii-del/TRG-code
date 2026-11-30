# TRG Remote

TRG Remote is a visible, user-started remote screen-sharing and touch-control prototype for devices you own or are authorised to administer.

## Implemented in this source drop

- Android Gradle app module.
- Android can share its screen after the system MediaProjection confirmation.
- Android can connect to a Windows host using a manually entered private LAN IP address.
- Windows native host/viewer source using Win32, Winsock, GDI+, and MinGW.
- Windows hosting begins only after the user presses Host PC; the host displays an approval prompt for each peer.
- Windows viewer displays the phone screen and sends pointer taps. Android host can inject taps only when the owner has enabled the TRG Remote Touch Accessibility service.
- Shared-secret challenge authentication, PBKDF2-HMAC-SHA256 key derivation, and AES-256-GCM encrypted packets.
- No secret is hard-coded or stored in the repository.

## Limitations

This version supports LAN and manually entered direct-IP TCP connections. Bluetooth transport, internet relay, persistent device pairing, keyboard injection, and release signing are not included. Test the app on your own devices before relying on it.

## Security and consent

Use a randomly generated, unique secret with at least 16 characters. Do not reuse account passwords. A password posted in a chat or source file is public and must not be used.

Android requires device-owner approval for each screen-capture session. Enabling the Accessibility service is a separate, explicit system setting. Stop sharing from the app when finished. Do not expose TCP port 47821 to the public internet.

Windows hosting starts only after the local user presses Host PC. Every incoming Windows session displays an Allow / Deny prompt. The Windows application has no background service, hidden mode, startup persistence, or remote file execution.

## Build on Windows

Install:
- MinGW-w64 with g++.exe (the build script checks C:\\mingw64\\bin).
- Android SDK Platform 35 and Android Build Tools 36.0.0.
- JDK 17 (the repository Gradle wrapper downloads Gradle 9.6.0).

Run build-remote-control.bat from the repository root.

Expected output:
- dist\\TRG-Remote.exe
- dist\\TRG-Remote.apk

The APK and EXE must be compiled and tested on a Windows machine with the toolchains installed. This repository change is source code and build configuration, not a precompiled release.

## LAN connection

1. Start TRG Remote on the Android phone and choose Share this phone, then approve Android's screen capture dialog.
2. On the Windows PC, press Connect to phone and enter the phone's private IP address and the same long secret.
3. For the reverse direction, press Host PC on Windows and approve the incoming connection prompt. On Android, enter the PC's private IP and connect.
4. Allow the executable on Windows private networks only if Windows Firewall asks.
