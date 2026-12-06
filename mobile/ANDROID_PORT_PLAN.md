# Android implementation plan

## Current milestone: native Android foundation

A separate implementation branch, `open-print-studio/android-native-foundation`, now contains a Kotlin / Jetpack Compose Android project under `mobile/android`. It includes the launcher, branded shell, Farm and Printers views, and placeholder Files and Alerts views. The four planned printer models are listed as unpaired. No sample telemetry is presented as live data.

A GitHub Actions workflow builds a debug APK. The first CI result must be checked before claiming the project builds. Even after CI succeeds, a physical-device install and smoke test are still required.

This milestone does not include Hub pairing, live printer monitoring, camera streaming, file transfer or printer control.

## Upstream audit

The community Orca Mobile repository is a potential reference, not an adopted dependency. Before copying or adapting code:
- Pin and review the exact upstream commit.
- Review its Android build workflow, app config, dependencies and native module.
- Confirm license notices, attribution and source-distribution obligations.
- Keep the Open Print Studio mobile companion distinct from any mobile slicer effort.

The upstream project documents Moonraker and OctoPrint printer connections, but Bambu Lab network control is not supported there. It does not establish that the Creality K1 Max works with this integration; that must be tested against the printer's firmware/API.

## Proposed implementation sequence

1. **Foundation and compliance**
   - Complete the native Android build and verify it on a physical phone.
   - Pin any upstream components before adapting them; do not copy isolated files without their history and notices.
2. **Open Print Studio identity**
   - App display name: Open Print Studio.
   - Brand orange: `#FF7A1A`; charcoal surfaces; neutral greys; high-contrast text.
   - Add adaptive Android icon and splash assets.
   - Keep upstream attribution and required license notices in About / open-source notices.
3. **Desktop Hub and pairing**
   - Define a narrow, versioned API in the desktop application.
   - Implement authenticated, encrypted local pairing; no public internet exposure of printer ports.
   - Store credentials using Android Keystore-backed storage.
4. **Printer monitoring**
   - Implement Moonraker adapter first for a confirmed Klipper printer.
   - Validate the Creality K1 Max separately.
   - Show only capabilities the adapter reports.
5. **Print actions and Bambu**
   - Add pause/resume/cancel and file upload/start only after monitoring is stable.
   - Design separate Bambu integrations for H2D and X1 Carbon without changing Bambu Handy or printer network settings.
6. **Security and release**
   - Require confirmation for destructive actions.
   - Test disconnects, stale telemetry, reconnects, unsupported commands and authentication failures.
   - Sign and test a release build before describing it as production-ready.

## Printer list in the first UI

- Creality K1 Max
- RatRig V-Core 4.1 Hybrid
- Bambu Lab H2D
- Bambu Lab X1 Carbon

Listing a model in the UI does not mean its integration is implemented or supported yet.
