# Windows MSIX identity and compatibility

Open Print Studio is the visible product name in the MSIX package, Windows app
entry, publisher display label, protocol registration, and artifact filename.

## Identity retained for compatibility

The default MSIX package identity remains `OrcaSlicer.OrcaSlicer`, with the
existing publisher certificate subject. The application ID also remains
`OrcaSlicer`. These are package/signing and application-registration
identifiers, not the user-facing product name. Changing the package identity
or publisher without the matching certificate and a planned Store/package
migration can prevent Windows from treating a new package as an upgrade to an
existing installation.

The friendly `PublisherDisplayName` defaults to `Open Print Studio`. If the
actual publisher uses a different friendly/legal display name, configure
`OPEN_PRINT_STUDIO_MSIX_PUBLISHER_DISPLAY_NAME`. This value does not replace
the signing publisher subject.

## Existing user data and integration preserved

- Settings and profiles continue to use `%APPDATA%\\OrcaSlicer`.
- The existing `Orca.Slicer.1` file-association ProgID remains in
  `rescap3:MigrationProgIds`.
- The `orcaslicer:` URI protocol remains registered; `openprintstudio:`
  is added as the branded scheme.
- The `orca-slicer.exe` execution alias remains; the branded
  `open-print-studio.exe` alias is added.
- Existing third-party protocol handlers (`prusaslicer:`,
  `bambustudio:`, and `cura:`) remain registered.

## Requirements before changing the package identity

A future change from the legacy package identity must be treated as a separate
migration. Before doing so, verify the existing Store registration and signing
certificate, decide whether upgrades or side-by-side installation are required,
and test upgrades from a real installed legacy package with existing profiles,
file associations, shortcuts, and URI links. Do not change the publisher
subject by guesswork.

## Release validation

The MSIX staging script validates the visible Open Print Studio names and
checks that the legacy settings, file-association migration, and URI protocol
hooks remain present. A release still requires a successful Windows package
build, package inspection, installation/upgrade tests, and visual inspection
on Windows.
