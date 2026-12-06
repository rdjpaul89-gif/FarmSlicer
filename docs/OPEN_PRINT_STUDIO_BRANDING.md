# Open Print Studio desktop brand assets

## Single source of truth

The desktop application icon and installer tile artwork are generated from:

- `resources/images/OpenPrintStudioMark.svg`

The splash screen, light/dark studio marks, horizontal wordmarks and About artwork use the same Open Print Studio visual identity. The brand accent is `#FF7A1A`; surfaces use charcoal with white/grey contrast. Brand accents must not use the inherited teal/turquoise palette.

## Regenerate raster assets locally

Install Python 3, then run:

```powershell
python -m pip install resvg-py==0.5.0==0.5.0 pillow
python scripts/generate_brand_assets.py
```

The generator refreshes the legacy-named PNG, ICO and ICNS resources in place. Their filenames are retained because the existing CMake/resource and platform packaging definitions still refer to them; the artwork inside them is Open Print Studio.

The desktop build workflow runs the generator automatically before compiling. The MSIX packaging script separately regenerates its exact-size package tile PNGs from the same SVG master before staging the package.

## Compatibility boundaries

- The OrcaSlicer slicing engine, profiles, configuration keys and existing user-data location are not renamed as part of visual branding.
- The MSIX package identity, publisher certificate subject, application ID, legacy URI scheme and file-association migration ProgID are retained to protect existing package continuity. The visible package and application display names are Open Print Studio.
- Upstream OrcaSlicer attribution and licence notices remain in the source and distribution where required.
- Printer, filament and material colour data are not brand accents and must retain their real semantic colours. Only generic application UI accents are re-themed.

Before a commercial Store submission, set `OPEN_PRINT_STUDIO_MSIX_PUBLISHER_DISPLAY_NAME` to the actual publisher name associated with the signing/Store account. Do not change the MSIX identity or publisher certificate subject without a deliberate migration and signing plan.
