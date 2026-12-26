# BACCAble – Contents and Development History

**Current default development reference:** v3.10.7.2 (Immobilizer panic alarm STOP command correction; BUILD PASS; vehicle alarm-stop validation pending)
**Latest vehicle-verified release:** v3.10.7.1 VEHICLE VERIFIED (2026-12-24; Parameter Memory and Front Park Mute; ongoing Front Park Mute observation does not block VERIFIED status)
**Previous vehicle-verified release:** v3.10.7.0 VEHICLE VERIFIED (2026-12-22)
**Upstream:** [Gaucho BACCAble](https://github.com/gaucho1978/BACCAble) and [Netzmark BACCAble](https://github.com/netzmark/BACCAble)  
**Custom modifications:** `@Shadin` (own changes only; upstream attribution retained)  
**Last updated:** 2026-12-26

## Project overview

This branch builds on Netzmark's merge of Gaucho v3.7.4 with Netzmark's changes, then incorporates selected later Gaucho improvements and `@Shadin` development. The existing Gaucho project layout is preserved. Features are evaluated by working behavior, regardless of their origin.

The firmware supports C1, C2 and BH Canable targets, petrol and diesel configurations, and both 18-character and extended 30-byte (28 visible characters) display paths. The supplied personal `user_config.h` remains part of the project. **Pump Force remains disabled.**

## Historical integration decisions

The following are historical decisions, not a complete inventory of either upstream repository.

**Retained from Netzmark:** extended display and UDS parameter handling (`uds_parameters_large.c`), PDC / Front Park Mute, park mirror delay, selected menu improvements and the ACC Autostart2 ISC fix.

**Retained from Gaucho:** the original firmware organization and compatible vehicle features, Sniffer, ELM327 and configuration support. Later Gaucho changes were reviewed for functional compatibility.

**Added or refined by `@Shadin`:** ECM/BCM/ABS diagnostics, DTC logging, DNA Memory, Reverse Mute, menu and display consistency, RAM optimizations, ignition-guarded display operation and first-boot FAT initialization.

**Not integrated or deliberately left unchanged:** Netzmark IBS hack (unreliable in tests), unevaluated HSE changes, Gaucho's alternative PDC/Park Mute implementation (Netzmark's works), optional brake-pedal forwarding and Park Mute control additions (the read-only brake travel display was integrated later), the reviewed 4WD improvement (not needed for this RWD configuration), and Netzmark Full Sniffer/debug extensions (discarded; original Sniffer retained). These decisions do not imply that every historical upstream feature is absent from the present firmware.

## Current functionality

### Diagnostics and USB files

- **Read faults** and **Clear faults** support ECM, BCM and ABS, including multiple DTCs and status information.
- Manual Read/Clear actions are written to `DTC_LOG.TXT` using `1.`, `2.`, ... event numbering, with a blank line between entries and no timestamps or `END` markers.
- **Clear DTC logs** requires long OK; `VERSION.TXT` is retained.
- On C2/BH, an erased FAT12 volume is initialized at startup. Existing compatible volumes are preserved; unknown or damaged volumes are not automatically formatted. TXT writes require verified reserved-cluster protection. C1 does not use USB mass storage.

### Settings and vehicle features

- **DNA Memory** restores the selected driving mode, including Race transitions.
- **Reverse Mute** uses Boolean Flash storage (`0` OFF, `1` ON); the `user_config.h` default follows the defined/commented `#define` convention.
- Features setup and Parameters setup selections persist in Flash; unnecessary writes and inconsistent parameter handling were corrected.
- **Smart Disable Start/Stop** acts once after the first engine start in a genuine ignition cycle. Subsequent manual Start/Stop choices are respected until the next ignition cycle.
- Existing Netzmark Front Park Mute, ACC-related behavior, HU Text Restore and other previously accepted functions are retained.

### UDS parameters and communication (v3.10.7.0)

- Both display variants use a single UDS parameter table in `uds_parameters_large.c`, with separate menu page definitions.
- Signed UDS values, read-only brake pedal percentage, Max Hold and consistent Misfire and DPF regeneration displays are supported. GPF/DPF clogging (55) and rail pressure (83) are confirmed to work on the gasoline test vehicle.
- Selected Gaucho communication fixes are integrated while retaining the existing local diagnostic and vehicle feature logic. Vehicle verification passed for the tested scope; negative UDS values, the small-display hardware path and diesel-specific displays remain host-tested only.

### Menus, display and power

- The 18/30 display paths, UDS parameter navigation and menu labels are retained and corrected where necessary.
- Features setup and Parameters setup intentionally reach **Save&Exit** at both ends of ±10-page navigation.
- The LED Controller menu appears only if LED support is compiled in; LED-disabled builds omit unused buffers.
- The former RPM-triggered 39-second Audio Text clearing was removed. Dashboard/UDS periodic transmissions require fresh ignition and RFHUB RUN information, allowing Start/Stop display persistence without keeping the vehicle awake after ignition OFF.
- The USB-powered Canable configuration retains `DISABLE_LOW_CONSUME`; UCAN-specific power handling is not reused blindly.

- The previous verified v3.9.5.0 hierarchy has Parameters, Features and Settings, with Immobilizer after Seatbelt in Parameters. The current v3.10.7.0 release instead uses the preferred FLAT IMMO layout: Parameters menu, Settings menu, enabled former Features entries in their original order, and Immobilizer at the end of the main menu.
- Settings contains Exit, Parameters setup and Features setup. Long OK returns one level in Settings; within either setup menu it saves changes and preserves the selected position for re-entry. Explicit Save&Exit returns to its own position on re-entry. Settings opens at Exit. Existing parameter navigation and feature-specific button handling are retained; long OK at the main-menu banner exits BACCAble.

## Development history

### v3.9.1.2

Menu ordering, HU text restoration, early DNA Memory, diagnostic menu refinements and Reverse Mute integration.

### v3.9.2.3

Integrated Gaucho v3.9.2 parameter-display correction and simplified menu indexing.

### v3.9.2.4

Consolidated ECM/BCM/ABS diagnostics, DNA Memory, Flash configuration persistence and 18/30 display support into the existing source structure.

### v3.9.2.5

Added simplified DTC logging and protected clearing; reduced RAM usage, made the LED menu conditional, standardized Reverse Mute and corrected navigation, buffers and Flash values.

### v3.9.2.6

Reduced redundant Params Setup Flash writes, clarified `getFreeRAM()` reporting and retained the original Save&Exit behavior without LED-only error feedback.

### v3.9.2.7

Added once-per-ignition Smart Start/Stop and ignition-guarded dashboard/UDS updates. Removed the 39-second text clearing while preserving normal vehicle sleep.

### v3.9.2.8 (with fault, no longer applied. Corrected in v3.9.3.1)

Restored Gaucho's first-boot FAT12 initialization for erased C2/BH USB storage, with protection for existing data and reserved Flash regions.

### v3.9.3.0 – 4WD menu label fix

Applied Gaucho commit `3629e6a` menu-label correction: when engine RPM falls below 400 and 4WD Disable resets, the ` En` label is restored on the fixed 4WD menu entry (index 8), rather than overwriting the currently selected menu entry. No change to 4WD control behavior. The fix is retained in v3.9.3.1.

### v3.9.3.1 – Gaucho Simple FAT (VERIFIED)

Restored Gaucho-style FAT mount-or-format handling on C2/BH without the extra blank-Flash scan. Corrected FatFs `GET_SECTOR_COUNT` and `GET_BLOCK_SIZE` output types; `VERSION.TXT` is created or updated before legacy-file cleanup. Existing valid FAT volumes are reused. The last 6 KiB of Flash remains protected, so the advertised USB volume capacity must not be treated as fully writable. The user confirmed successful C1/C2/BH builds and flashing, and FAT plus `VERSION.TXT` creation on erased C2 and BH boards. DTC logging was not separately vehicle-tested with this release.

### v3.9.3.2 – Netzmark menu speed (VERIFIED)

Integrated Netzmark's faster menu timing: C1 serial reply timing 250 to 150 ms (linked C2/BH timing 200 to 100 ms) and BH dashboard frame interval 40 to 15 ms. The existing frame order and ignition-guarded display behavior are retained. User-reported C1/C2/BH builds and vehicle checks passed for menu response, text replacement, long UDS names, Setup / Params Setup, communication stability and vehicle sleep.

### v3.9.4.0 – Gaucho USB IRQ storm protection

Integrated Gaucho commit `495d72a` (upstream V.3.9.4): count consecutive USB interrupts without a SysTick and disable USB until MCU reset if the 254-interrupt threshold is reached. USB initialization and Sniffer/ELM327 USB bring-up honor the lockout. No other firmware behavior was intentionally changed. Upstream release is accepted as tested by Gaucho; local C1/C2/BH builds passed; vehicle verification remains pending. The first three version components follow Gaucho, while the fourth is the `@Shadin` subversion.

### v3.9.4.1 – FAT12 reserved-area protection (VERIFIED, @Shadin)

- Preserve the 128-sector USB geometry and physical write guard; mark clusters 114–125 as bad and verify by readback before enabling TXT writes.
- Preserve compatible existing volumes; initialize erased volumes only. Unknown or occupied layouts disable TXT writes, including DTC append and deletion, without disabling ECU diagnostics.
- Raw USB read range is unchanged. C1/C2/BH builds and targeted C2/BH storage tests passed.

### v3.9.4.2 – USB Storage Consistency (VERIFIED, @Shadin)

- Keep the 128-sector FAT12 geometry and the verified FAT12 reserved-cluster protection.
- Report the USB LUN as write-protected; set the MODE SENSE 6/10 WP bits from the storage callback, and reject any write callback with a negative status. FatFs internal TXT and DTC operations remain available.
- Preserve physical reads for sectors 0–115; return zero-filled data for sectors 116–127, including requests spanning the boundary, without exposing reserved Flash bytes.
- Replace stale `timerTest` builder paths with per-configuration project-local build paths and remove its stale project reference; align the CubeMX project name and file name with baccable.ioc. All C1/C2/BH configurations are retained.
- C1/C2/BH STM32CubeIDE builds passed on 2026-11-24 after the MODE SENSE WP-bit addition; corresponding ELF/MAP outputs are present. Targeted C2/BH VERSION.TXT, Windows write protection and DTC log tests passed. Raw reserved-sector masking was source-checked only. Source attribution comments were updated without changing executable code. The earlier physical Flash write guard is retained and marked in diskio.c.

### v3.9.5.0 – FLAT / FLAT IMMO (experimental alternatives)

The FLAT variant removes the separate Features submenu and places its enabled functions directly in the main menu in their original order. Parameters and Settings are renamed Parameters menu and Settings menu. FLAT IMMO additionally moves the complete Immobilizer item from Parameters to the end of the main menu. Disabled features remain hidden; feature-specific button handling and Settings navigation are retained by design.
FLAT IMMO main-menu order (subject to feature availability):

1. BACCAble v3.9.5.0
2. Parameters menu
3. Settings menu
4. Dyno mode
5. Front brake
6. 4WD
7. HAS
8. Toggle exhaust
9. Max hold
10. Read faults
11. Clear faults
12. Clear DTC logs
13. Reset statistics
14. Immobilizer ON / OFF

Added context-sensitive long OK navigation and retained explicit Exit and Save&Exit entries. Setup position is preserved after long OK; explicit Save&Exit returns to its own position on re-entry.
Both alternatives are retained separately. The standalone FLAT variants display v3.9.5.0 and have no separately reported build or vehicle-test results. The proposed v3.9.5.1 release was superseded by v3.10.7.0, which adopts the preferred FLAT IMMO layout and has passed vehicle verification.

### v3.10.7.0 – Selective Gaucho V.3.10.7 integration (VEHICLE VERIFIED)

- Adopted the FLAT IMMO menu layout, with Immobilizer at the end of the main menu.
- Integrated Gaucho's signed UDS value correction, UART TX storm protection, DYNO state synchronization and reverse-gear bitmask fix, preserving the existing ABS diagnostics and Netzmark Park Mute logic.
- Added Gaucho's read-only brake pedal percentage (ID 18) with Max Hold support.
- Unified UDS parameter definitions in `uds_parameters_large.c` for both display sizes (`@Shadin`), retaining display-specific menus, existing Flash selections and gasoline-compatible GPF/rail pressure parameters.
- Corrected DPF regeneration enum handling, percentage formatting and display widths; added a four-cylinder Misfire page with two characters per cylinder on the small display (`@Shadin`).
- Final Stage F3: 4/4 builds passed (24/24 across the tested cumulative stages). Vehicle verification on 2026-12-22: 20 PASS, 0 FAIL, 1 SKIP (negative UDS values). Small-display hardware and diesel-specific display behavior remain host-tested only. Accepted as the new verified reference for the tested scope.

### v3.10.7.1 – Parameter Memory & Front Park Mute (VEHICLE VERIFIED, @Shadin)

- Added Parameter Memory using a separate two-page C1 Flash journal. The last manually selected parameter page is saved after 20 seconds of stable selection, or earlier when leaving the Parameters view / on the supported ignition non-RUN save path. Hidden or invalid saved indexes are handled by selecting an available page. Automatic Launch Assist page changes do not overwrite the remembered selection. No cross-version parameter-ID migration is implemented.
- Improved Netzmark Front Park Mute with fresh wheel-motion/standstill gating, a Gaucho-style PDC LED bitmask check and reverse-gear restoration, while retaining the existing brake-pressure input and button simulation. The behavior remains under normal-use observation; the user confirmed the tested vehicle scenarios passed.
- Preserved DNA Memory, Config Store, the user's `user_config.h`, and both user-formatted UDS parameter files.
- User-reported STM32CubeIDE builds: 4/4 PASS. Vehicle verification: all reported tests passed; the hidden-parameter case was SKIP. Accepted as the vehicle-verified baseline on 2026-12-24.

### v3.10.7.2 – Immobilizer panic alarm STOP command correction (BUILD PASS; default reference)

- Fixed the Immobilizer 10-second shutdown path: it now sends the dedicated panic-alarm STOP CAN frame (message template index 3) instead of incorrectly retransmitting the START frame (index 2).
- Kept the 1-second alarm activation delay, 10-second RFHUB reset sequence, repeat-detection logic, and all unrelated firmware functions unchanged.
- User-reported STM32CubeIDE builds: 4/4 PASS. The correction is a clear source-level fix and is designated by the user as the default development reference from 2026-12-26.
- The corrected horn-stop behavior has not yet been confirmed in the vehicle. Therefore v3.10.7.2 is the default source reference, while v3.10.7.1 remains the latest vehicle-verified release until the targeted Immobilizer test is completed.

## Files in this archive

- `firmware/ledsStripController/` – STM32CubeIDE project, C1/C2/BH configurations, source files and personal `user_config.h`.
- `README.md` – original Gaucho project instructions.
- `CONTENTS.md` – this consolidated project and development summary.
- Original project `LICENSE.md` and `MAKEFILE.md` are retained under the firmware directory.

## Development principles

- Preserve verified functionality and existing Gaucho/Netzmark structure; add no parallel subsystem without a concrete need.
- Maintain C1/C2/BH, petrol/diesel, 18/30 display and personal `user_config.h` compatibility.
- Mark own changes with English `@Shadin` comments at function or block level; retain Gaucho and Netzmark attribution without claiming upstream code. Keep Pump Force disabled.
- Do not reopen closed topics without a new requirement.
- Keep firmware version strings free of `-dev`; track verification separately.
- The first three version components follow Gaucho mainstream; the fourth component is the local `@Shadin` development revision.
- Keep BUILD PASS and VEHICLE VERIFIED separate; report host tests separately and provide a complete STM32CubeIDE ZIP and patch/diff for firmware changes.
- Maintain a single shared UDS parameter definition in `uds_parameters_large.c`; keep display-specific page definitions separate and check ID mappings, grouped parameters, cache, Max Hold and Flash compatibility when adding or changing parameters.
- Record future release changes in this file rather than creating additional version-specific Markdown documents.

