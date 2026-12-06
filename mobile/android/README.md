# Open Print Studio Mobile — Android

This is the first native Android application foundation, built with Kotlin and Jetpack Compose.

## Build a debug APK

Requirements: JDK 17 and Android SDK platform 35 / build tools installed.

From this directory:

```sh
gradle assembleDebug
```

The APK is written to `app/build/outputs/apk/debug/app-debug.apk`.

The GitHub Actions workflow `Android Mobile` builds and uploads the debug APK on pushes to the Android foundation branch.

## Current scope

- Native Android launcher and Compose UI
- Open Print Studio charcoal/orange identity
- Farm and printer views listing the four planned machines
- Files and alerts placeholders
- Honest unpaired state; no simulated telemetry or operational controls

This is a UI/build foundation only. It does not yet pair with the Windows desktop Hub, retrieve live printer data, stream cameras, or send printer commands. Do not treat the debug APK as a production release.
