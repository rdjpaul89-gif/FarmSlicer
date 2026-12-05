# Open Print Studio Mobile

Open Print Studio Mobile is an Android-first companion for monitoring and controlling printers configured in the Open Print Studio desktop app. It is a companion, not a second slicer: slicing, printer setup and profile management remain in the desktop application.

## Brand and visual direction

The mobile UI follows the Open Print Studio identity:
- Brand orange: `#FF7A1A`
- Charcoal backgrounds and neutral grey panels
- White primary text and muted grey secondary text
- No teal or turquoise accents
- Clear, high-contrast status indicators and large touch targets

The responsive concept in [`prototype.html`](./prototype.html) includes Home, Printer details, Files, Printer Farm and Notifications views. Its printer names, progress, temperatures and file names are illustrative sample data. Controls are demo-only and do not send commands to printers.

See [ANDROID_PORT_PLAN.md](./ANDROID_PORT_PLAN.md) for the upstream audit, Android build requirements, licensing considerations and staged implementation plan.

## Android-first implementation

The first installable target is Android. The intended first release is a native companion app focused on:
- One dashboard for multiple printers
- Online/offline state, print progress, temperatures and estimated time remaining
- Camera preview when the printer integration exposes a supported stream
- Pause, resume and stop/cancel, with confirmation for stopping
- Start a print from files already available through the desktop hub, subject to the printer's capabilities

The app should not reproduce the full desktop slicer interface or add mobile slicing in the first release.

## Desktop connection and printer integrations

The planned architecture is an authenticated local connection to an Open Print Studio Hub running on the Windows PC. The Hub will expose only the printer capabilities supported by each configured integration; the mobile app must not assume that all printers share one protocol.

Initial integration investigation:
- Klipper/Moonraker is a candidate foundation for compatible machines such as a RatRig running Klipper. The Creality K1 Max integration must be validated against its actual firmware/API before promising support.
- Bambu Lab H2D and X1 Carbon require a separate integration path. Do not change their network modes or disrupt Bambu Handy as part of initial development.
- The existing community Orca Mobile project documents Moonraker and OctoPrint device support, but its current project description is iPhone/iPad-focused. Its Android build instructions and native dependencies need to be evaluated before adopting any of its code.

## Security and safety

- Local network only for the first release; no public internet exposure of printer ports.
- Require explicit pairing and authenticated, encrypted connections between the phone and desktop Hub.
- Do not store printer passwords or tokens in plaintext.
- Only show controls supported by the relevant printer/firmware adapter.
- Require confirmation for destructive actions such as stopping a print.
- Do not alter printer network settings or Bambu cloud/Handy settings without explicit approval.

## Build status

This branch currently contains a branded HTML concept and this implementation plan. It does **not** yet contain a native Android project, APK, desktop Hub, or working printer connections. An APK will only be described as installable after it has been built and tested on an Android device.

## Upstream project and licensing review

The community [Orca Mobile project](https://github.com/angelo-hub/orcaslicer) is a possible reference for printer integrations and shared Orca concepts, but it is not an official OrcaSlicer mobile release. Review its current source layout, Android build path and AGPL-3.0-or-later obligations before copying or adapting code. Keep required notices and make corresponding source available if distributing a derivative under the applicable license.
