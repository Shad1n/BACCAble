# BACCAble – Contents and Development History

**Current development version:** v3.12.3.0
**Current verified release:** v3.10.7.0 VEHICLE VERIFIED (2026-12-22; tested scope)
**Previous verified reference:** v3.9.5.0 VERIFIED (Menu Restructure)
**Upstream:** [Gaucho BACCAble](https://github.com/gaucho1978/BACCAble) and [Netzmark BACCAble](https://github.com/netzmark/BACCAble)  
**Custom modifications:** `@Shadin` (own changes only; upstream attribution retained)  
**Last updated:** 2027-01-02

## Project overview

This branch builds on Netzmark's merge of Gaucho v3.7.4 with Netzmark's changes, then incorporates selected later Gaucho improvements and `@Shadin` development. The existing Gaucho project layout is preserved. Features are evaluated by working behavior, regardless of their origin.

The firmware supports C1, C2 and BH Canable targets, petrol and diesel configurations, and both 18-character and extended 30-byte (28 visible characters) display paths. The supplied personal `user_config.h` remains part of the project. **Pump Force remains disabled.**

## Historical integration decisions

The following are historical decisions, not a complete inventory of either upstream repository.

**Retained from Netzmark:** extended display and UDS parameter handling (`uds_parameters_large.c`), PDC / Front Park Mute, park mirror delay, selected menu improvements and the ACC Autostart2 ISC fix.

**Retained from Gaucho:** the original firmware organization and compatible vehicle features, Sniffer, ELM327 and configuration support. Later Gaucho changes were reviewed for functional compatibility.

**Added or refined by `@Shadin`:** ECM/BCM/ABS diagnostics, DTC logging, DNA Memory, Reverse Mute, menu and display consistency, RAM optimizations, ignition-guarded display operation and first-boot FAT initialization.

**Not integrated or deliberately left unchanged:** Netzmark IBS hack (unreliable in tests), unevaluated HSE changes, Gaucho's alternative PDC/Park Mute implementation (Netzmark's works; only Gaucho's P-position condition was added in v3.12.2.1), optional brake-pedal forwarding and Park Mute control additions (the read-only brake travel display was integrated later), the reviewed 4WD improvement (not needed for this RWD configuration), and Gaucho's individual Sniffer debug trace points (the extended Sniffer itself was integrated in v3.12.2.1). These decisions do not imply that every historical upstream feature is absent from the present firmware.

## Current functionality

### Diagnostics and USB files

- **Read faults** and **Clear faults** support ECM, BCM and ABS, including multiple DTCs and status information.
- Manual Read/Clear actions are written to `DTC_LOG.TXT` using `1.`, `2.`, ... event numbering, with the car's date and time below the header and a blank line between entries.
- **Clear DTC logs** requires long OK; `VERSION.TXT` is retained.
- On C2/BH, an erased FAT12 volume is initialized at startup. Existing compatible volumes are preserved; unknown or damaged volumes are not automatically formatted. TXT writes require verified reserved-cluster protection. C1 does not use USB mass storage.

### Settings and vehicle features

- **DNA Memory** restores the selected driving mode, including Race transitions.
- **Reverse Mute** uses Boolean Flash storage (`0` OFF, `1` ON); the `user_config.h` default follows the defined/commented `#define` convention.
- Features setup and Parameters setup selections persist in Flash; unnecessary writes and inconsistent parameter handling were corrected.
- **Smart Disable Start/Stop** acts once after the first engine start in a genuine ignition cycle. Subsequent manual Start/Stop choices are respected until the next ignition cycle.
- **Oil alert** warns of low oil pressure at a selectable threshold (OFF / 1.0 / 1.5 / 2.0 bar; default OFF).
- **4WD disabler** has OFF / ON / R modes; R follows manual D/R drive-mode changes.
- Existing Netzmark Front Park Mute, ACC-related behavior, HU Text Restore and other previously accepted functions are retained.

### UDS parameters and communication (v3.10.7.0)

- Both display variants use a single UDS parameter table in `uds_parameters_large.c`, with separate menu page definitions.
- Signed UDS values, read-only brake pedal percentage, Max Hold and consistent Misfire and DPF regeneration displays are supported. GPF/DPF clogging (55) and rail pressure (83) are confirmed to work on the gasoline test vehicle.
- Selected Gaucho communication fixes are integrated while retaining the existing local diagnostic and vehicle feature logic. Vehicle verification passed for the tested scope; negative UDS values, the small-display hardware path and diesel-specific displays remain host-tested only.

### Menus, display and power

- The 18/30 display paths, UDS parameter navigation and menu labels are retained and corrected where necessary.
- **Sniffer** and **ELM327** always remain the last two entries in Features setup; new entries are inserted above them.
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

### v3.10.7.1 – Parameter Memory (PREBUILD, @Shadin)

- Remembers the last manually selected parameter page across restarts using a separate C1 two-page Flash journal; saves after 20 seconds of stable selection or earlier on parameter-view exit/confirmed ignition non-RUN. Validates the index against visible pages without cross-version ID migration. Automatic Launch Assist page changes do not replace the saved selection.
- Existing DNA Memory, Config Store and both parameter source files are retained unchanged. STM32 builds and vehicle verification pending.
- Front Park Mute: retain Netzmark pressure input and button simulation; add fresh wheel standstill gating, Gaucho LED mask and reverse restoration. Local vehicle validation pending.

# BACCAble v3.10.7.3 – Front Park Mute candidate

Front Park Mute has been simplified by restoring the current upstream-style implementation used by the Gaucho/Netzmark code base:

- brake pedal state comes from CAN 0x107 on C1 and is forwarded to C2 over UART;
- the upstream 14.5% brake threshold is retained;
- C2 evaluates brake state, front PDC beeping, reverse gear and PDC LED state;
- no custom 0x1F5 brake-pressure path remains in Park Mute;
- no custom wheel/standstill qualification remains;
- no custom 300 ms standstill delay remains;
- no custom CAN freshness timers or PM pending/attempt state machine remains;
- the upstream PDC button push/release handling remains;
- the current Netzmark upstream Park Mute logic is used for the C2 decision block (the current Gaucho source differs only in its P-position branch).

### v3.12.2.1 – Selective Gaucho V.3.12.2 integration

- Reviewed Gaucho commit `b5d0474` (V.3.12.2) and integrated the applicable changes while retaining existing Netzmark and `@Shadin` solutions.
- **Oil alert** (Gaucho, adapted by `@Shadin`): BH chime and dashboard low oil pressure warning after four consecutive low readings (about 2 s) with the engine running, at most once per minute. Gaucho's fixed 2.0 bar limit is replaced by OFF / 1.0 / 1.5 / 2.0 bar in Features setup, between DNA memory and Sniffer.
- **4WD disabler R** (Gaucho, adapted by `@Shadin`): D->R disables 4WD once the vehicle has been stationary for 1 s; R->D enables it again. Race restored automatically by DNA Memory does not trigger it.
- Turning the 4WD disabler OFF now also resets the 4WD state. Combined `0x5AE` warnings are sent in a single frame.
- **Extended Sniffer** (Gaucho `430a2b5`): transmitted CAN frames are logged next to received ones, the debug frame type and macros are available, the buffer grows from 16 to 64 frames and USB throughput is improved. The received-frame format is unchanged. Gaucho's own debug trace points are not included.
- Config Store extended with the Oil alert setting; existing saved settings remain valid.
- **Park Mute in P** (Gaucho): with the lever in P (`0x5A9` on C2) the front sensors stay muted after the brake is released, and beeping sensors are muted without braking. They are re-enabled on leaving P (D: brake released; R: after 500 ms). If `0x5A9` is not received, behavior is unchanged.
- **SchizzaForte USB gateway fix** (Gaucho): bytes are sent to USB from the main loop instead of the UART interrupt, and noise-flagged bytes are kept. Affects only builds with `ACT_AS_SCHIZZAFORTE_SERIAL_CONTROLLER` (disabled by default).

### v3.12.2.2 – Selective Netzmark integration

- Reviewed Netzmark commit `e4b8dd0` and integrated the applicable changes while retaining existing `@Shadin` solutions.
- **ACC Autostart with ISC** (Netzmark): ACC states 3 (brake only) and 6 (ISC intervention) now also count as engaged; the RES distance function uses the same state.
- **UDS reply check** (Netzmark, adapted by `@Shadin`): a value is accepted only from a positive reply to the requested DID, so late or negative replies no longer appear as another parameter.
- **Faster group pages** (Netzmark): 120 ms polling for multi-parameter pages on fast ECUs; 250 ms elsewhere.
- **New gasoline pages** (Netzmark): requested/actual boost, fuel consumption (l/h standing, l/100km driving), fuel level (L based on a 64 L tank, and %), cooling (water, thermostat, raw fan status) and knock corrections C1-C4. They are placed next to the related combined pages.
- **Parameter page order** (`@Shadin`): the large display list is regrouped and the small display list follows the same order, for petrol and diesel. Page visibility is stored by position, so check it in Parameters setup after updating.
- **DNA Memory after a quick restart** (`@Shadin`): without a power loss, the last mode is now restored however long the engine start follows ignition ON, after a very short ignition OFF, and after a short engine run. The car's default mode no longer overwrites the saved one before a new ignition cycle is recognized. Smart Disable Start/Stop uses the same recognition and benefits too.
- Not integrated: Quick Actions / Service submenus, engine cooling control (private module, source not published), gasoline build default (engine type is selected in Features setup and saved) and battery/IBS test pages.

### v3.12.2.3 – Bug fixes and cleanup

- **Exhaust valve double click** (Gaucho): the shift lever release button now uses the same function as the menu, so valves opened from the menu or by the DR mode can be closed with it.
- **Sniffer on C1** (`@Shadin`): frames handled by the early CAN read are now logged too.
- **Clear DTC logs** (`@Shadin`): leaving Read faults before BCM/ECM finish (also by the launch assist jump) no longer blocks clearing the log.
- **Best times** (`@Shadin`): only a completed 0-100 or 100-200 km/h run can be saved as a best time.
- **Setup menus** (`@Shadin`): no leftover characters after Save&Exit in Parameters setup and after short Pedal Power values.
- **Front Park Mute** (Gaucho, adapted by `@Shadin`): the brake state is sent to C2 again when the function is switched and after a wake-up, and is retried if the UART queue is busy.
- `LAUNCH_ASSIST_THRESHOLD` in `user_config.h` is now used as the default value; outdated comments, repeated includes and unused items were cleaned up.

### v3.12.2.4 – Date and time in the DTC log

- **Date and time in the DTC log** (`@Shadin`): each Read/Clear entry in `DTC_LOG.TXT` shows when it was started, taken from the car's clock (`0x73A` on C1), or `no clock` if it is not received. This is not the time the fault occurred. C1 and BH must be updated together.
- **Immobilizer switch with the engine warning light on** (Gaucho, corrected by `@Shadin`): the wheel button sequence now also works when the car reports no valid gear, with the engine running and the car stationary for 2 s.
- **Exhaust valve position memory** (`@Shadin`): with the function set to on (not DR), the chosen open or closed position is saved and applied again after a restart or power loss, once the engine runs. It is written only while the car is stationary.

### v3.12.3.0 – Gaucho V.3.12.3 integration

- **Oil alert** (Gaucho `4e5da77`): the alert now needs eight consecutive low readings (about 4 s) instead of four (about 2 s), so a short pressure drop does not trigger it.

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
- Keep BUILD PASS and VEHICLE VERIFIED separate; report host tests separately and provide a complete STM32CubeIDE ZIP and patch/diff for firmware changes.
- Maintain a single shared UDS parameter definition in `uds_parameters_large.c`; keep display-specific page definitions separate and check ID mappings, grouped parameters, cache, Max Hold and Flash compatibility when adding or changing parameters.
- Version numbering: the first three components follow the Gaucho base version, the fourth is the `@Shadin` subversion; development iterations are marked v1, v2, v3 in archive names only.
- Record future release changes in this file rather than creating additional version-specific Markdown documents.

