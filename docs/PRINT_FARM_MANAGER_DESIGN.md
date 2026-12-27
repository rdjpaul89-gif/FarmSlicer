# Print Farm Manager — Integration Design

Status: compatibility-engine foundation implemented; printer discovery UI and multi-printer sending are not implemented yet. The current code adds an explicit execution fingerprint, fail-closed compatibility decisions, and unit tests. It does not send jobs.

## Product goal

Add a Print Farm Manager inside Open Print Studio. Keep the existing single-printer Prepare, Preview, Device and Print workflows intact. The farm feature is an additional way to select multiple printers and dispatch a compatible sliced job.

Initial printer targets:
- Bambu Lab X1 Carbon
- Bambu Lab H2D
- RatRig V-Core 4.1 Hybrid (300 / 400 / 500 variants, subject to profile and connection support)

Bambu LAN-only support is the initial connection target. The app must explain any printer-side LAN / Developer Mode prerequisites; it must not silently change printer settings.

## Existing code points inspected

- `src/slic3r/GUI/DeviceManager.hpp` and `DeviceManager.cpp`
  - Own the existing `MachineObject` printer representation and printer state.
  - `MachineObject` exposes model identity, connection type (including LAN vs cloud), online / connected state, print state, firmware information, printer capabilities and thumbnail lookup.
  - Each machine records `printer_agent_id`. This matters because the process-wide network agent can be switched; a machine's original agent identity cannot safely be inferred from the current agent pointer.
- `src/slic3r/GUI/Jobs/SendJob.hpp` and `SendJob.cpp`
  - Existing background worker for sending a sliced file to one target device.
  - `SendJob` is constructed with one device ID.
  - Its current preparation path obtains `PrintPrepareData` from the active Plater.
  - Its processing path obtains the current application network agent and uses the existing network upload / print API.
  - It already reports progress, cancellation, errors and lifecycle events for a single send.
- `src/slic3r/GUI/Plater.hpp`
  - Existing slicing / plate workflow remains the source of the sliced print data.

## Key architectural decision

Do not implement farm sending as a loop that blindly starts several existing `SendJob` instances.

The current send worker is single-target and depends on active application state (Plater print data and the current network agent). DeviceManager also documents that the network agent is shared and may be repointed when the selected printer agent changes. A naive parallel loop could therefore send through the wrong agent or use the wrong target-specific credentials / settings.

Instead, introduce a farm dispatch layer with explicit, immutable per-target input:

1. Capture the completed sliced output and its metadata once from the active plate.
2. Snapshot each selected target's identity, printer agent, connection mode, model, firmware, nozzle, build volume and required device-specific send settings.
3. Run compatibility checks before any upload starts.
4. Create a target-specific send request / worker that does not depend on a mutable selected-printer UI state.
5. Dispatch with bounded concurrency (initially conservative, configurable later).
6. Track each printer independently: queued, checking, uploading, sent / printing, failed, cancelled.
7. Allow retry of a failed target without resending to printers that succeeded.

The existing single-printer path must remain unchanged until the new target-specific dispatch path is proven.

## Slice compatibility policy

“Slice once, send to many” is safe only when the generated G-code and its execution assumptions are valid for every selected printer.

A farm compatibility fingerprint should include, at minimum:

- Printer model / machine profile and relevant firmware capability
- Build volume and coordinate / origin assumptions
- Nozzle diameter and nozzle / tool configuration
- Filament and material assumptions, including temperature and flow constraints
- Build plate type and any plate-specific commands
- Process profile and machine start / end G-code
- Extruder / AMS mapping and tool-change assumptions
- Any device-specific G-code substitutions or send-time transformations

Rules:
- If all selected targets have an identical execution fingerprint, allow one sliced artifact to be sent to all.
- If fingerprints differ, do not pretend one G-code file is universally compatible. Explain which targets differ and either split them into compatible groups for separate slicing or require the user to select a compatible subset.
- A matching build volume alone is not sufficient evidence of compatibility.
- Never silently rewrite machine-specific G-code during a multi-target send.

## Initial compatibility result states

- Compatible — safe to use the same sliced artifact under the current fingerprint rules.
- Needs separate slice — target can be used, but its execution fingerprint differs.
- Unsupported — no validated send adapter / protocol for this printer.
- Offline — cannot currently contact the printer.
- Missing information — firmware / nozzle / profile information is not available, so compatibility cannot be established.
- Busy — printer is already printing, preparing, paused or otherwise unavailable for a new job.

Unknown information must not be treated as a pass.

## Bambu LAN-first scope

- Reuse the existing Bambu LAN connection and send infrastructure where possible.
- Preserve per-device access code, IP, certificate / SSL and storage requirements.
- Do not log access codes or credentials.
- Do not require cloud access for the initial LAN workflow.
- Present a clear setup explanation for LAN-only mode and Developer Mode where required by the supported protocol / firmware.
- Verify the X1 Carbon and H2D separately; support for one does not automatically prove support for the other.

## Shared AMS sync for single-printer and farm workflows

The normal single-printer workflow must expose the same live AMS synchronisation behaviour as Farm Manager. Both interfaces must call a shared device-data synchronisation service rather than implementing separate colour / slot logic.

### Single-printer Sync behaviour
- A user-initiated Sync reads the connected printer's current material-system inventory and reported slot data.
- Update slicer filament colour swatches from the device-reported slot colours, preserving the actual reported colour values rather than substituting generic palette colours.
- Refresh filament type, material identifiers and slot occupancy when the device API provides them.
- For multi-nozzle printers such as H2D, refresh the current nozzle / tool to material-system mapping from the live synced configuration.
- Make the source and freshness of synced values clear. Missing or unsupported fields remain unknown; do not fabricate colour, material, slot or mapping values.
- Do not silently overwrite unrelated user filament presets, process settings, machine settings or manually configured values that are not part of the AMS sync contract.
- Report partial sync failures clearly and retain last-known values only when marked stale; a failed sync must not present old values as newly synced.

### Shared implementation
- Use one shared synchronisation/data model for the single-printer UI and Farm Manager.
- Keep device-reported AMS slot colours and metadata distinct from slicer preset definitions. Map device data into the UI without mutating unrelated preset data.
- Verify behaviour against the supported Bambu models independently, including X1 Carbon and H2D.
- The single-printer Sync action remains available and useful even when Farm Manager multi-printer dispatch is not yet implemented.

## Filament profile catalogue audit (PR branch snapshot)

An audit of the recursive Git tree at commit `044fc5713efe1677c243a522419ab2cde3ad4a7f` found 9,078 filament JSON profile files across 55 top-level printer/profile vendor directories. These are file counts, not unique material counts: they include printer-specific copies, nozzle variants and inherited profile variants.

The tree also contains an `OrcaFilamentLibrary` collection with 1,441 filament JSON files, including nested manufacturer collections for Polymaker, SUNLU, eSUN, Overture and other brands. This is an important existing source of manufacturer coverage; it should be audited and reused rather than duplicated blindly.

### Brand coverage found in the repository

Approximate distinct product-name groups below are obtained by grouping profile filenames before their printer / nozzle suffix. File totals include copies for different printers and nozzle sizes.

| Manufacturer | Profile files | Product-name groups |
|---|---:|---:|
| Polymaker | 486 | 67 |
| Prusament | 130 | 8 |
| SUNLU | 104 | 8 |
| eSUN | 42 | 17 |
| Overture | 203 | 12 |
| Hatchbox | 111 | 3 |
| Eryone | 44 | 29 |
| FormFutura | 24 | 8 |
| JAYO | 15 | 3 |
| Fillamentum | 1 | 1 |
| Extrudr | 5 | 1 |

Other manufacturer profile families are also present, including Bambu, Creality, Elegoo, Anycubic, Flashforge, Qidi, Prusa and many more. The repository has 55 top-level printer/profile vendor directories; this is not a count of filament brands.

### Relevant Bambu printer coverage

The following counts are profile JSON files whose filenames target the named Bambu printer. They include nozzle variants and should not be read as counts of unique material recipes.

| Brand | H2D profile files | X1 Carbon (X1C) profile files |
|---|---:|---:|
| Bambu | 259 | 114 |
| Polymaker | 7 | 45 |
| SUNLU | 0 | 13 |
| eSUN | 4 | 2 |
| Overture | 8 | 20 |
| Prusament | 0 | 0 |
| Hatchbox | 0 | 0 |

The Polymaker H2D profiles cover Fiberon PA12-CF, PA6-CF, PA6-GF, PA612-CF, PET-CF, PETG-ESD and PETG-rCF. X1C has a wider Polymaker set including Fiberon and Panchroma / PolyLite / HT-PLA families.

The H2D branch has a Bambu PLA+ profile and two Overture product families (Matte PLA and PLA), but no SUNLU-specific H2D profile was found in this snapshot. X1C has seven SUNLU product-name groups and one eSUN product family (PLA+). Prusament profiles are present in the Prusa profile collection, but no H2D- or X1C-targeted Prusament profile was found. Hatchbox profiles are present elsewhere in the tree, but none target these two Bambu printers in this snapshot.

### Audit conclusions and next work

1. Do not treat the catalogue as missing broad brand support: Polymaker, Prusament, SUNLU, eSUN and Overture already have profiles in the repository.
2. Prioritise filling the specific Bambu H2D / X1C gaps above, especially SUNLU on H2D and Prusament on both Bambu machines, subject to trustworthy source data and validation.
3. Preserve the upstream profile's printer, nozzle, filament and process compatibility constraints. A profile for a Prusa or Qidi machine is not automatically a validated Bambu profile.
4. Reuse the Orca filament library and existing manufacturer profiles where their inheritance and compatibility are correct. Avoid adding duplicate presets with slightly different names.
5. Distinguish profile availability from hardware validation. Presence in the tree does not prove that a profile has been tested on the user's printer, nozzle, AMS path or actual spool.
6. Before importing or updating large profile sets, verify upstream provenance, licence / attribution requirements, profile inheritance and update process. Never overwrite user-edited presets silently.

This audit is a repository inventory only. It does not claim that every listed profile is enabled in the UI, is suitable for every printer, or has been physically test-printed.
 
## Filament manufacturer and profile coverage

Open Print Studio should support a broad, practical catalogue of reputable filament manufacturers, prioritising commonly used brands rather than limiting the application to Bambu-branded material. The catalogue should be extensible and should reuse validated upstream profiles where licensing and maintenance allow.

### Initial manufacturer priorities
- Bambu Lab: retain device/RFID-aware identification and the existing Bambu material workflow.
- Polymaker.
- Prusament / Prusa Polymers.
- SUNLU.
- eSUN.
- Overture.
- Hatchbox.
- Other established manufacturers can be added as their profiles are available and validated.

This is a prioritisation list, not a claim that every brand-specific preset is already bundled or validated in this branch.

### Profile and sync behaviour
- Audit the actual bundled profile catalogue before adding profiles; distinguish generic material presets from manufacturer-specific presets and from RFID metadata reported by a printer.
- Prefer importing or synchronising maintained upstream manufacturer profiles over hand-authoring large collections of unverified settings.
- Keep brand, product line, material family, colour and optional spool metadata distinct. A brand name alone must never determine print temperatures or other process settings.
- Provide a sensible generic material fallback when a manufacturer/product preset is unavailable, while allowing users to import, clone and customise profiles.
- Do not overwrite user-edited profiles when updating bundled or upstream presets. Preserve provenance and make profile updates reviewable.
- RFID data should populate the device-reported spool identity and slot colour where available; it must not silently replace the user's selected process profile or unrelated filament settings.
- Third-party spools without RFID must remain first-class: allow manual brand/product selection or a user-defined spool, and keep device-reported facts separate from user-entered metadata.
- Do not infer a spool's exact formulation from its colour, brand, or broad material family. Missing product-specific data remains unknown or uses an explicitly selected generic preset.
- Validate manufacturer profiles against supported printer/nozzle/material limits before presenting them as recommended for a particular machine.

## Dynamic printer and material-system topology

Farm Manager must model printers and their attached material systems independently. An AMS is equipment attached to a printer; it is not itself a printer and must not be permanently bound to a nozzle by a hard-coded left/right rule.

### H2D requirements
- Represent the H2D as one printer with two independently configurable nozzles.
- Track its AMS 2 Pro and AMS HT as distinct material systems, including their own filament-slot and capability information where the connected printer exposes it.
- Resolve the current nozzle-to-material-system mapping from the live printer configuration after each successful sync.
- Treat the synced printer configuration as authoritative. If the user changes nozzle assignments in the slicer and re-syncs, refresh the mapping rather than preserving an old assignment.
- Never assume the AMS 2 Pro is permanently on the left or right nozzle, or that the AMS HT is permanently on either side.
- If the live mapping is unavailable or stale, show it as unknown / awaiting sync; do not infer it.

### X1 Carbon requirements
- Represent the X1 Carbon's attached AMS 2 Pro as a separate material-system accessory.
- Preserve AMS 2 Pro capabilities such as filament drying and its additional power connection as equipment capabilities / connection details, not as extra printers.
- Only display live drying state, power state or filament details when those values are actually available from the supported device interface; distinguish unavailable telemetry from an inactive feature.

### Extensible equipment model
- Use stable accessory identity and type/capability records, with relationships to the owning printer and live nozzle/tool assignments kept as refreshable configuration data.
- Do not encode a fixed nozzle-to-AMS relationship in printer model definitions or UI labels.
- Refresh accessory inventory, capabilities, slot data and tool mappings on sync; preserve last-known values only when clearly marked stale and timestamped.
- Keep device-reported facts separate from user-entered labels and inferred compatibility.
- The same model should accommodate future material systems and accessories without treating every accessory as an AMS or assuming a fixed nozzle count.

## RatRig scope

RatRig V-Core 4.1 Hybrid profiles exist in the branch, but they were provisionally derived from V-Core 4 Hybrid profiles and still need hardware-spec validation. Do not advertise RatRig farm sending as supported until a real connection / upload adapter and validated machine profile are available.

## UI outline

Add a Print Farm entry alongside the existing app workflows, not as a separate application.

Initial screen:
- Printer cards with printer image, model, connection / online state, current activity and selection.
- Group / select compatible printers.
- One sliced-job summary and a compatibility report.
- Per-printer send progress and result.
- Retry failed targets and retain successful results.
- Clear indication when separate slicing is required.

## Implementation sequence

1. **Adapter audit:** trace how DeviceManager selects / switches printer agents and how SendJob obtains target-specific credentials, upload parameters and print options.
2. **Data contracts:** define immutable target snapshot, sliced-artifact metadata, compatibility fingerprint and per-target result types.
3. **Compatibility engine:** implement deterministic checks with unit tests before enabling multi-target sending.
4. **Single-target adapter extraction:** isolate the existing send operation behind an explicit target-specific interface while keeping the current UI behavior unchanged.
5. **Farm dispatch coordinator:** bounded queue, cancellation, independent progress / retry and no cross-target state leakage.
6. **UI integration:** add the Print Farm view and selection flow.
7. **Hardware validation:** test X1 Carbon and H2D over LAN, including wrong credentials, offline / busy printers, upload failure, cancellation and retry.
8. **Regression validation:** verify ordinary single-printer slicing and printing still works unchanged.

## Acceptance criteria

- Existing single-printer workflow continues to work.
- No job is sent before all selected targets have a compatibility result.
- Unknown compatibility data blocks a shared-artifact send.
- A failure on one printer does not mark other printers failed or trigger duplicate sends.
- Credentials and network-agent selection remain target-scoped.
- Users can identify which printers received the job and retry only failed targets.
- Bambu X1 Carbon and H2D are tested independently before being marked supported.
- RatRig is marked unsupported for sending until its adapter and profile are validated.

## Deeper send-path audit

Additional interfaces inspected after the initial draft:

- `src/slic3r/Utils/NetworkAgent.hpp` exposes `get_printer_agent()` and `set_printer_agent(...)`; the active printer agent is mutable.
- `src/slic3r/Utils/IPrinterAgent.hpp` defines the printer-agent abstraction and the actual upload / print methods (`start_send_gcode_to_sdcard`, `start_local_print`, etc.).
- `src/slic3r/GUI/Jobs/PrintJob.hpp` shows that `PrintPrepareData` is currently a small Plater-origin descriptor (plate index and temporary / project paths), not a complete immutable, target-independent job package.
- `PrintJob.cpp` and `SendJob.cpp` construct around the active Plater and read the active agent / selected profile while preparing or processing.

This confirms two required refactor boundaries:

1. **Freeze the sliced artifact first.** Farm dispatch must not ask a worker to re-read the active plate or selected preset after the user has started dispatch. Capture the exact output file(s), plate identity, relevant config snapshot and metadata on the UI thread, then pass immutable values to workers.
2. **Bind the protocol adapter to the target agent.** Do not call `NetworkAgent::set_printer_agent()` from concurrent per-printer workers. The shared mutable agent selection is a race hazard. The farm layer needs an explicit agent-bound adapter / session (or a deliberately serialized agent-switching queue until a proper independent-session design exists), with the target device ID and credentials passed explicitly.

The existing `IPrinterAgent` interface is a promising seam for the adapter, but its implementations and lifecycle / callback ownership still need tracing before choosing the final ownership model. No concurrent-send implementation should be enabled until that is resolved and tested.
