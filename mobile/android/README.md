# Open Print Studio Mobile — Android build scaffold

**Status: temporary CI/build scaffold only. This is not the OrcaSlicer-based mobile app.**

The Kotlin / Jetpack Compose project in this directory was created to prove that an Android build lane can compile and upload a debug APK. It does not include the OrcaSlicer slicing engine, Orca Mobile React Native app, preset/profile system, model slicing or G-code viewport.

The product direction is documented in [the mobile README](../README.md) and [the Android port plan](../ANDROID_PORT_PLAN.md): adopt and validate the upstream Orca Mobile React Native application and native C++ slicing core, then integrate Open Print Studio branding and Farm Manager into that same product.

## Build this scaffold (CI diagnostic only)

Requirements: JDK 17 and Android SDK platform 35 / build tools installed.

From this directory:

```sh
gradle assembleDebug
```

The APK is written to `app/build/outputs/apk/debug/app-debug.apk`.

## Scope

- Minimal native Android launcher and Compose shell
- Placeholder Farm / Printers / Files / Alerts screens
- No OrcaSlicer core or mobile slicer functionality
- No Hub pairing, live telemetry, camera streams, file transfer or printer commands

Do not describe this APK as the Open Print Studio OrcaSlicer mobile app or as a production release.
