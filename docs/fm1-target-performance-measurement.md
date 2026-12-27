# FM-1 target performance measurement

This is the formal bench protocol for Foundation. The normal Foundation build
does not enable the diagnostic counters. Run the Foundation workflow manually
with `target_measurement` enabled to produce a diagnostic-only package with
the pinned `fm1-base` setting `debug_stats = true`.

The platform records the measurements that matter to the FM-1 audio deadline:
audio-half lateness, longest render, timer gaps, longest interrupts-off time,
longest main-loop pass, second-core state, and stack headroom. The records are
read over USB MIDI with the pinned Foundation checkout's
`tools/fm1_remote.py stats` command. The debug statistics are kept in the
update staging sector and are reset by installation, so collect them before
flashing another package.

## Procedure

1. Run `.github/workflows/foundation-native-build.yml` manually with
   `target_measurement` set to `true`.
2. Download the resulting `foundation-native-build-<run>-candidate` artifact.
   This is a diagnostic package, not a release candidate.
3. Flash it to an FM-1 with stable power and no other MIDI application using
   the normal development install path.
4. Connect the FM-1 over USB MIDI and run, from the matching pinned
   `fm1-base` checkout:

   ```sh
   python3 tools/fm1_remote.py stats
   ```

   Save the complete output as the raw measurement record. Do not interpret a
   single mean as proof of safety: the peak render and late-half counters are
   the important deadline evidence.
5. Exercise the Foundation probe for at least five minutes, including:

   - idle UI and display redraws;
   - sustained notes and repeated note presses/releases;
   - the full octave range and MIDI input;
   - the MIDI, FX, Credits, standard family, and LFO pages;
   - both LFOs enabled at their highest visible settings;
   - ARP running while notes and UI controls are active; and
   - PLAY panic and rapid page/control changes.

6. Run `stats` again and save the newest snapshot. Record the device model,
   flash JEDEC ID, Foundation build ID, workflow URL, package SHA-256, test
   duration, and any visible audio dropouts or UI faults.
7. Compare the peak render/late-half results and stack headroom with the
   static `docs/foundation-resource-budget.json` report. A clean result is
   evidence for the tested device and scenario, not a mathematical proof for
   every future product.

## Acceptance record

The measurement is complete only when the raw `fm1_remote.py stats` output and
the test metadata are retained together. Use this compact record format:

```text
product: FM1 Foundation
fm1_base_revision: 4860f8cd8ae671a8f69cccf279fbc1c2dc475680
workflow_run:
package_sha256:
foundation_build_id:
flash_jedec_id:
device_model:
duration_minutes:
audio_dropouts: none
ui_faults: none
raw_stats_file:
operator:
date:
```

This protocol intentionally does not add app-level timers or change the audio
callback. If a later product needs stage-by-stage timing, add it as a separate
product diagnostic and keep the Foundation measurement contract unchanged.

The latest retained result is [the 2026-12-23 Foundation measurement](foundation-target-performance-2026-12-23.md).
