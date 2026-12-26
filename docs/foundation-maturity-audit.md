# Foundation and product maturity audit

Audit baseline: published Foundation firmware tag `foundation-v1.0.9`
(`ee81eb5ba30ac31037d0b1342029859b3b3e3421`), with the native
FM-1 packaging path pinned to `fm1-base` commit
`4860f8cd8ae671a8f69cccf279fbc1c2dc475680`.

This audit records whether Foundation, NRDLR, BoarO, Laboratory, Phasewalk,
and The Elk are ready for continued controlled development. It is not a claim that every
experimental feature is finished or that external services such as Firmware
Hub have completed their own indexing.

The audit was refreshed after Foundation v1.0.9 was published, its browser
install was verified, the release/deployment incidents were closed, and the
latest The Elk development milestone on 2026-12-25.

## Status legend

- **Green** — the contract or validation item is complete for the current
  scope.
- **Amber** — usable and controlled, but a known technical or external item
  remains open.
- **Deferred** — intentionally not part of this maturity gate.

## Shared Foundation baseline

| Area | Status | Evidence or boundary |
| --- | --- | --- |
| Product starter | Green | `tools/create_native_product.py` generates the shared framework, workflows, provenance files, and conformance record. |
| Inheritance contract | Green | `tools/check_foundation_inheritance.py` validates snapshot SHA, framework inventory, workflow integration, licenses, and conformance markers. |
| New-product CI enforcement | Green | The generated native workflow runs the inheritance check before target setup and build. Foundation CI validates the generated starter. |
| Existing-product retrofit | Green | NRDLR, BoarO, and Laboratory each carry a snapshot, conformance record, validator, and workflow check. |
| Target/resource safety | Green | Target arithmetic, resource-budget, and callback-safety checks are part of the Foundation/product workflows. |
| Elapsed-time ARP and note retriggering | Green | `framework/arp.h` provides elapsed-time advancement and note-trigger retriggering with deterministic host coverage. |
| 0x856014 hardware | Green | Existing Foundation target validation is recorded for the known Puya variant. |
| 0xB36014 hardware | Deferred | A separate hardware unit and validation record are still pending. |
| Bluetooth | Deferred | Reserved for a future Foundation generation. |

The inheritance rule does not require every product to consume every Foundation
service. Each product records its copied framework subset and intentional
omissions. Existing products do not silently follow Foundation `main`.

## Product snapshots and validation

| Product | Foundation snapshot | Contract check | Native validation | Hardware baseline | Browser/release baseline | Status |
| --- | --- | --- | --- | --- | --- | --- |
| Foundation | `foundation-v1.0.9` (`ee81eb5`) firmware baseline | Pass | v1.0.9 native package passed MAIN trim, LFO extension, Credits/page routing, Howlin' Wolf audio/assets, host smoke, package, and evidence checks | 0x856014 probe validation recorded; 0xB36014 remains unvalidated | v1.0.9 published and browser install passed; `main` adds post-release web/deployment documentation and workflow hardening | Green |
| NRDLR | `549c90fdc969e51080531aef29444e6c0baafdb0` | Pass | Pass, including host smoke and audio evidence | Current v1.0.3 behavior tested successfully | v1.0.3 install tested successfully | Amber |
| BoarO | `29c3edb415be40c3c9dcabfcea2a5ca187130732` | Pass | Pass after full-SHA workflow correction | Current v1.1.1 behavior tested successfully | v1.1.1 install tested successfully | Amber |
| Laboratory | `60f8551bb20d0bc7de107b0c9890a0a0b3f54b32` | Pass | Pass, including generator, USB, measurement, scope, XY, DEV, and shared output paths | Generator, USB/scope, XY, effects, and `-24 dB` MAIN output paths tested successfully | v1.0.7 published, styled web assets deployed, and web install passed | Green |
| Phasewalk | Pinned in `foundation.snapshot` | Pass | Pass, including binaural engine, DEV, XY, mirror, and release checks | Stereo headphones and USB audio evidence passed | First public release and web install passed; intentionally not submitted to Hub | Green |
| The Elk | Pinned in `foundation.snapshot` | Pass | Pass after bootstrap incident fixes, including 49-voice string, Bass/Perc, Ensemble, and MAIN trim | Initial string, MIDI, octave, split, stereo Ensemble, and safe-output checks passed | Development candidate only; no public release or Hub submission yet | Amber |

The three local inheritance validators pass against the checked-in snapshots
and workflows. The retrofit changed provenance and pre-build validation only;
it did not change product audio, controls, or page behavior, so it does not
require a new hardware flash by itself.

## Remaining product work

### NRDLR

- Diagnose the contained eighth-part stereo buzz with stereo WAV and
  oscilloscope evidence before removing the seven-part stereo containment.
- Resolve the minor display interaction issue observed when all LFOs are active
  while changing parts.
- Perform the formal target timing/resource measurement using the NRDLR-specific
  measurement contract.
- Firmware Hub indexing remains an external follow-up; repository metadata,
  release assets, identity, and browser installation are not the same as Hub
  catalog acceptance.

### BoarO

- Replace the current FX implementations with Laboratory-refined versions
  after the Library contracts and characterization work are complete.
- The reported clipping-like resonant-filter transient was not reproduced with
  the studio reference headphones or USB recordings; it was isolated to the
  unsuitable or damaged desktop headphones used for the first audition. No
  BoarO DSP change is currently justified. Continue using the studio
  headphones for future hardware audio checks and reopen only with reproducible
  evidence.
- Keep those changes grouped into a meaningful release rather than cosmetic
  micro-releases.
- Firmware Hub indexing remains an external follow-up.

### Laboratory

- Continue the function-generator and two-channel Left/Right measurement work
  as a changing workbench rather than a permanent effects product.
- Promote only characterized Library effects and preserve the current safe
  output and display contracts.
- Keep calibrated DC/CV output explicitly outside the current FM-1 scope.

### Phasewalk

- Refine the four listening presets only if hardware listening identifies a
  useful change.
- Decide whether the XY visualizer needs further polish.
- The public release, corrected splash, mirror path, XY page, and hardware
  checks are complete. Further work is optional preset or visualizer polish,
  not a current release blocker.

### The Elk

- Complete formal target CPU/RAM/resource measurement.
- Characterize fixed K4 Ensemble levels, sweep behavior, and stereo recording
  quality with repeatable evidence.
- Refine the player-facing string-machine interface and add presets.
- Decide whether the product-local Ensemble is ready to promote into Library
  and Laboratory before preparing a public release.

## Foundation work completed

- Hardened toolchain acquisition against transient upstream mirror failures with
  bounded retries, verified caching, and unchanged provenance checks across
  Foundation, BoarO, NRDLR, Laboratory, and the generated product starter.
- Adopted the shared `framework/output.h` MAIN output service in Laboratory;
  its conservative `-24 dB` boot default is now covered by native and hardware
  verification.
- The Phasewalk and The Elk bootstrap cycles validated the starter fixes for
  generated titles, HTTPS repository metadata, long-press timing, Credits LED
  affordances, explicit host MASTER levels, target-safe fixtures, unity-build
  naming, and reusable native evidence bundles.
- Foundation v1.0.9 contains the cleaned Howlin' Wolf raster frames, the
  deterministic generator checks, and the one-shot audio variation. The
  current branch additionally carries the versioned-package deployment helper,
  optional manual deployment, and the related release-incident records.

## Foundation work remaining

- Add product-owned LFO modulation-route conventions when a product requires
  them; the LFO engine itself is already reusable.

## Maturity decision

Foundation is mature enough to serve as the controlled base for current
product work. NRDLR and BoarO are mature enough for refinement releases, and
Laboratory is mature enough for measurement and effect experiments. The
overall program remains **Amber** because The Elk is still an unreleased
development candidate, the known audio-modeling work continues, 0xB36014
validation remains deferred, and NRDLR/BoarO Hub records still require
external administrator attention.

New synths may be bootstrapped from the current Foundation starter when the
remaining Amber items are explicitly accepted as product-specific deferrals.
Foundation Library is outside this inheritance contract: it is a reusable
effect catalog/library, not an FM-1 product interface. Its future maturity
gate should cover effect-module contracts, catalog metadata, and Laboratory
validation instead.
