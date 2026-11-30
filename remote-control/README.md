# TRG Remote

TRG Remote is a visible, user-started remote screen-sharing and touch-control app for devices you own or are authorised to administer.

## Implemented

- Android Gradle app module and native Windows desktop app.
- Two-way screen sharing: Android can host the phone screen; Windows can host the PC desktop.
- LAN and manually entered direct-IP TCP connections on port **47821**.
- Android uses the system MediaProjection confirmation before sharing its display.
- Windows host displays an Allow / Deny prompt for each incoming connection.
- Android remote touch uses an Accessibility service which the device owner must explicitly enable.
- Shared-secret challenge authentication, PBKDF2-HMAC-SHA256 key derivation, and AES-256-GCM encrypted packets.
- No pairing password is hard-coded or stored in the repository.

## Android phone controlling a Windows desktop

Connect the phone to the PC's host IP address. Once connected, the phone app switches to landscape and shows a **Keyboard** button.

The remote-screen preview uses the space above the Android software keyboard. The activity uses `adjustResize`, so opening the keyboard reduces the preview area and moves it upward without changing the landscape orientation. Tap **Hide** to close the phone keyboard.

Touch gestures on the remote screen are mapped as follows:

| Phone gesture | Windows action |
|---|---|
| One-finger tap | Right click |
| Two-finger tap | Left click |
| Three-finger tap | Middle / wheel click |
| Two-finger swipe | Mouse-wheel scrolling |

The Keyboard button opens the phone's normal on-screen keyboard. Text is sent to the connected Windows host as Unicode keystrokes. Backspace and Enter are also forwarded. The text field is an input surface, not a remote terminal or command runner.

## Current limitations

Bluetooth transport, internet relay / NAT traversal, persistent trusted-device pairing, mouse dragging, and release signing are not included in this LAN/direct-IP version. A direct IP connection works only when the target address and TCP port are reachable from the other device. Do not expose port 47821 to the public internet.

The Android host accepts one peer during a user-started screen-sharing session. The user must start Share Phone and approve Android's MediaProjection prompt. It does not show a second in-app Allow / Deny dialog for each incoming peer. The shared secret must be entered on both devices.

## Security and consent

Use a randomly generated, unique secret with at least 16 characters. Do not reuse account passwords. A password posted in a chat or source file is public and must not be used.

Android requires device-owner approval for each screen-capture session. Enabling the Accessibility service is a separate, explicit system setting. Stop sharing from the app when finished.

Windows hosting begins only after the local user presses **Host PC**. Every incoming Windows session displays an Allow / Deny prompt. The Windows application has no background service, hidden mode, startup persistence, or remote file execution.

## Build on Windows

Install:
- MinGW-w64 with `g++.exe` and Windows system headers (the build script checks `C:\\mingw64\\bin`).
- Android SDK Platform 35 and Android Build Tools 36.0.0.
- JDK 17 (the repository Gradle wrapper downloads Gradle 9.6.0).

Run `build-remote-control.bat` from the repository root.

Expected output:
- `dist\\TRG-Remote.exe`
- `dist\\TRG-Remote.apk`

The APK and EXE must be compiled and tested on a Windows machine with the toolchains installed. This repository change is source code and build configuration, not a precompiled release.

## LAN setup

1. Start TRG Remote on the Android phone and choose **Share phone**, then approve Android's screen-capture dialog.
2. On the Windows PC, press **Connect to phone** and enter the phone's private IP address and the same long secret.
3. For the reverse direction, press **Host PC** on Windows and approve the incoming connection prompt. On Android, enter the PC's private IP address and connect.
4. Allow the executable on Windows private networks only if Windows Firewall asks.
