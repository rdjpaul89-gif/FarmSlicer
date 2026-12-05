# Android implementation plan

## What the upstream audit confirms

The community Orca Mobile repository is not iOS-only: its current mobile README marks Android as **in progress**. It documents:
- Expo / React Native app in `mobile/apps/orca`.
- A Nitro native module in `mobile/packages/orca-core` wrapping the Orca slicing core.
- Android core build via `scripts/build_android_core.sh -x`.
- Android SDK, NDK 27.1 and JDK 17+ prerequisites.
- Android prebuild/run commands using Expo.
- A current Android limitation: the core builds and the app runs, but the 3D viewport is a placeholder while the Vulkan viewport and remaining port are tracked upstream.

The same README documents Moonraker and OctoPrint printer connections, but explicitly says Bambu Lab network control is not supported. It does not establish that the Creality K1 Max works with this integration; that must be tested against the printer's firmware/API.

The upstream mobile package declares `AGPL-3.0-or-later`. Any direct fork or derivative distribution needs a proper license and copyright-notice review, and the corresponding source obligations must be met. Do not copy upstream code into this repository until the license notices and required source files are brought across correctly.

## Proposed implementation sequence

1. **Foundation and compliance**
   - Pin the exact upstream commit to adapt from.
   - Review its Android build workflow, app config, dependencies, native module and license notices.
   - Decide whether to maintain a clearly attributed fork/subtree or a separate upstream-based mobile repository. Avoid manually copying isolated files without their history and notices.
2. **Open Print Studio identity**
   - App display name: Open Print Studio.
   - Brand orange: `#FF7A1A`; charcoal surfaces; neutral greys; high-contrast text.
   - Replace app icon, splash assets, adaptive Android icon, application ID and visible product strings.
   - Keep upstream attribution and required license notices in About / open-source notices.
3. **Android build lane**
   - Build the upstream Android core and Expo app on a Linux or macOS runner with the documented SDK/NDK/JDK versions.
   - Produce a debug APK first; install and smoke-test on a real Android phone.
   - Do not call it a release APK until signing, reproducibility and device tests pass.
4. **Printer monitoring**
   - Implement authenticated local pairing to the Open Print Studio desktop Hub.
   - Add Moonraker adapter first for a confirmed Klipper printer; validate the Creality K1 Max separately.
   - Show only capabilities the adapter reports.
5. **Print actions and Bambu**
   - Add pause/resume/cancel and file upload/start only after monitoring is stable.
   - Design a separate Bambu integration for H2D and X1 Carbon without changing Bambu Handy or printer network settings.
6. **Security and release**
   - Keep the first version LAN-only; never expose printer ports publicly.
   - Use encrypted authenticated pairing, secure token storage and explicit stop confirmation.
   - Test disconnects, stale telemetry, reconnects and unsupported commands before wider release.

## Current status

This document records an audit and implementation plan, not an Android app implementation. The Open Print Studio branch still contains the HTML concept and documentation only; no native Android project, APK, desktop Hub or working printer connection has been produced yet.
