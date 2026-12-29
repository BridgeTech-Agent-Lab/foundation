# Extending the FM-1 Native Instrument Foundation

This guide describes how to create a product firmware from the frozen
Foundation Probe without confusing the reusable platform work with a
product-specific instrument.

## Starting point

Use the current Foundation source or a tagged Foundation release as the
reference, and preserve these inputs in the product snapshot:

- `fm1-base` revision `4860f8cd8ae671a8f69cccf279fbc1c2dc475680`
- Recursive `felucca-bsp` submodule at the revision selected by that checkout
- The pinned toolchain and dependency setup in the Foundation workflow
- The native `fm1-base` `.fwsc` packaging path

The local `template/` directory is historical and is not the active target
foundation. Product work should begin from `foundation/` and the current
workflow structure.

## Product-layer responsibilities

A product application owns its:

- Audio voice and modulation model
- Encoder ranges and parameter mapping
- Product-specific parameter mappings and content supplied to shared pages;
  standard Foundation controls and routing remain inherited
- Preset/state model and persistence policy
- Product-specific labels, values, and terminology supplied through the
  Foundation render models; standard page layout remains Foundation-owned
- Explicitly approved custom pages and features, clearly marked as custom
- Host scenarios and product-specific acceptance tests
- Product metadata in `fm1.toml`

The Foundation supplies the FM-1 application lifecycle, audio callback,
keybed/touch path, MIDI plumbing, display primitives, encoder detents, host
simulator contract, native package path, and the complete standard product
shell. A generated starter wires every standard family/page, including
navigation, LEDs, controls, shared renderers, state services, and host tests.
The starter's audio path is intentionally silent until the product adds its
voice and DSP. Product work extends those contracts; it does not begin by
recreating them.

### Complete-interface bootstrap rule

Every new product starts with the complete functional Foundation interface:
every standard family/page, navigation, LED behavior, controls, shared
renderers, state services, and host coverage. These are working bootstrap
features, not empty visual stubs that require a later migration. The default
capability manifest includes them all. A product may remove or disable a
standard feature only by changing that capability manifest after an explicit
exception decision; ask the prompter first and record the decision in the
product conformance document. Product-specific pages remain clearly marked as
custom. Optional DSP, assets, and other heavy features are excluded at build
time when disabled so unused pages do not consume the product's resource
budget.

If a product does not need one of these standard Foundation features, that is
an explicit product decision: ask the prompter first, record the approved
exception in the conformance document, and add host coverage proving the
remaining shell is still intentional.

### Renderer ownership rule

Every page exposed by a Foundation-bootstrapped product must have an explicit
renderer owner before product implementation begins. A standard Foundation
family/page must dispatch through its Foundation-owned `fm_standard_render_*`
renderer; the product supplies the model, descriptors, values, and small
platform bridge, not a replacement canvas layout. If Foundation does not yet
provide a renderer for a family the product needs—such as a future standard
HOME family—the work belongs in Foundation first: add the shared descriptor,
renderer, starter wiring, and host coverage before adopting that family in a
product.

The only exception is a genuinely product-specific page. Such a page must be
explicitly approved before implementation, marked `CUSTOM` in the product
conformance record, and kept separate from the standard Foundation family.
The bootstrap audit must enumerate every exposed page and classify it as
Foundation-rendered or an approved custom exception; a missing Foundation
renderer is never permission for a product-local substitute.

Audio-producing products may also adopt `framework/output.h`. It provides the
shared MAIN attenuation contract: a volatile `-24 dB` safe boot default,
bounded `-24…0 dB` control, and signed stereo-sample scaling. Apply it after
voice, modulation, mixing, and FX, before writing the `lr` buffer. It is an
attenuator rather than a limiter and has no effect until the product calls it.

## Performance input contract

Products that want the complete shared input path should use
`framework/input.h`. `FmInputPump` owns the repetitive plumbing: it edge
detects the physical-key mask, maps a key only when it is pressed, retains the
mapped note until release, applies MIDI source/channel/range policy, tracks
ownership across keybed and MIDI sources, and dispatches CC, realtime, and
panic events. The product supplies a key-to-note callback and note/CC/
realtime/panic callbacks; it remains responsible for deciding what a musical
transition does to its voice, arpeggiator, or gate.

Initialize it with `fm_input_pump_init()`, update its MIDI policy before
draining platform MIDI packets with `fm_input_pump_set_midi_policy()`, pass
each packet to `fm_input_pump_midi()`, and pass the current touch mask once per
foreground frame to `fm_input_pump_touch()`. Call `fm_input_pump_panic()` for
the product's panic action. The helper deliberately does not poll a platform
or generate audio, which keeps those lifecycle and musical decisions in the
product layer.

### Keyboard and voice-range contract

Products with a physical keybed, transposition, splits, or layered voices
must use `framework/keyboard.h` to define one `FmKeyboardContract`. It records
the note-label convention, the MIDI note of physical key zero at octave zero,
the union player range, each voice range, production and DEV octave limits,
and the boot octave. The helper owns key-to-note arithmetic, range decisions,
voice-role checks, octave bounds, and note-name formatting. Do not duplicate
those calculations in product code.

The contract test must cover the physical low and high endpoints, one MIDI
note outside each union boundary, every split boundary, intentional layering,
DEV MIDI 0 and 127, and DEV's separation from product voice gates. If a
requested behavior is not clearly rooted in Foundation, stop and ask the
prompter before implementing it; record the answer in the product contract.

`framework/midi.h` normalizes MIDI note-on, note-off, and velocity-zero
note-on messages into `FmMidiNoteEvent` after applying the product's channel
and note-range policy. `framework/note.h` tracks ownership separately for the
physical keybed and MIDI, including repeated note-ons and the case where both
sources hold the same note. A product receives `became_held` and
`became_released` transitions and decides whether those transitions control a
gate, a pitch, an arpeggiator, or a mute state.

The tracker is source-independent: a release from one source does not close a
note that another source still owns. A long PLAY/STOP panic clears every
source and the product's downstream voice state. Starting transport while a
source is already held does not synthesize a new note event; products should
sample the tracker state when deciding whether PLAY opens or preserves a gate.

## Product bootstrap contract

Touch-enabled products must declare `APP_TOUCH` in `app.h`, include
`framework/touch.h`, call `fm_touch_enable()` once from `app_ui_init()`, call
`fm_touch_poll()` once from `app_frame()`, and read the current key mask with
`fm_touch_keys()`. The wrapper turns a missing `APP_TOUCH` declaration into a
clear compile-time error instead of a late native link failure. The Foundation
workflow also runs `tools/check_touch_contract.py` before installing the
toolchain, so a product with an incomplete lifecycle is rejected early.

The Foundation probe and its workflow are the reference implementation;
the old `foundation-probe-v1.0.1` validation record is historical, not the
recommended starting point. New products should normally be generated with
`tools/create_native_product.py`, then retain the exact Foundation commit
recorded in `foundation.snapshot`. Copy the application overlay, framework
headers, generated assets, host scenario, and native workflow together, then
change only the product-owned voice/DSP, product-specific control mappings and
content, metadata, and tests. Do not replace the Foundation UI or standard
page family with product-local rendering unless an explicit custom-page
exception has been approved. Every exposed standard page must use the
corresponding Foundation renderer. If a required standard family has no
Foundation renderer yet, stop product work and add that renderer to Foundation
first; do not work around the omission in the product repository.

The generated application already composes every standard Foundation family.
It is not a menu of unused renderer files: its page controller, descriptors,
standard render calls, state services, LEDs, and host scenario are wired at
generation time. Remove or replace one only after an explicit exception has
been approved and recorded.

The starter overlays the runtime implementation in `framework/instrument.c`
and includes it in the FM-1 unity build. Products using the timed
`FmInstrument` block-render contract therefore receive both its header and
implementation; products that render directly from `app_render()` can leave
that contract unused.

Generated repositories also include the project `LICENSE` and a
`THIRD_PARTY_NOTICES.md` file with the pinned `fm1-base` revision, recursive
board-support notice, and optional-component licensing checklist. Update that
notice before enabling Bluetooth, Ableton Link, Wi-Fi, fonts, storage, or
other optional components.

For a new repository, generate that structure from the checked starter:

```sh
python3 tools/create_native_product.py \
  --slug killerbee \
  --display-name "Killer Bee" \
  --id-prefix FM-1_7270 \
  --repository https://github.com/BridgeTech-Agent-Lab/killerbee \
  --output ../killerbee
```

The generator copies the reusable framework headers and unit tests, creates a
touch-enabled silent application, installs the early touch-contract checker,
and writes a product-specific workflow. The generated workflow pins the
Foundation base revision, creates development/release identities, runs every
shared framework test and the product host scenario, verifies the package and
identity, and uploads a root-level `README.md`, `SHA256SUMS`, and `.fwsc`
candidate. It builds with Bluetooth disabled unless the product later opts in
explicitly.

Generated product starters include `tools/generate_assets.py` and the shared
`tools/generate_raster_assets.py` implementation. Add a product-owned
`docs/ui/raster-assets.json` manifest and source images under
`docs/ui/<product>/`; run the wrapper locally to create the checked-in
headers. The starter workflow invokes the wrapper after installing Pillow and
reruns when any `docs/ui/**` file changes.

The starter also runs `tools/check_target_arithmetic.py` before installing the
target toolchain. The FM-1 target does not provide the compiler runtime helper
needed by arbitrary 64-bit division or remainder, so products should use
bounded 32-bit or fixed-point arithmetic. Wide multiplication and shifts remain
available when their bounds are explicit.

The starter also provides `version.h`. CI replaces its `DEV` fallback with
the version from a `product-vMAJOR.MINOR.PATCH` tag. Use
`PRODUCT_VERSION_LABEL` for splash and Credits displays so development and
release builds cannot silently disagree about their visible version.

## Target-performance diagnostic contract

Every generated native-product workflow must expose an opt-in manual
`target_measurement` input for producing a diagnostic-only package. When the
input is enabled, the workflow must add the pinned `fm1-base` setting
`debug_stats = true`, and the product must call `plat_stats_enable(1)` only
under `FM1B_DBGSTATS`. The workflow must record the diagnostic flag, build ID,
package identity, package SHA-256, and measurement provenance in its evidence
bundle.

Normal push builds and release builds must leave the target counters disabled;
the diagnostic package is never a release candidate. The generated workflow
must statically verify both branches, and the generated conformance record must
link to the shared [FM-1 target performance measurement
protocol](fm1-target-performance-measurement.md). Product-specific stress
scenarios may extend the protocol, but may not replace the shared counters,
provenance, or diagnostic-only boundary.

## Browser installer and release workflow

Generated products also include `install.html`, a product-named Web MIDI
installer, the pinned FM-1 browser modules, and a
`<product>-web-candidate.yml` workflow. Publishing a tag named
`<product>-vMAJOR.MINOR.PATCH` makes that workflow download the matching
versioned release package and `SHA256SUMS`, verify the package hash, render the
version and package identity into the installer, validate the browser payload, attach
`<product>-web-vMAJOR.MINOR.PATCH.tar.gz` to the release, and upload a
deployable candidate artifact.

The workflow requires the exact GitHub release asset
`<product>-<version>.fwsc`. It does not fall back to a mutable
`<product>-usb.fwsc` asset. A stable alias may remain on a deployed website for
manual convenience, but it is never the installer source of truth.

Use the canonical `fm1-firmware/tools/deploy-web-assets.sh --check <archive>`
before deployment. The deployment form copies `install.html`, any included
product manual such as `laboratory-manual.html`, `downloads/`, `web/`, and
`SHA256SUMS`, so unrelated website files and artist stylesheets are left
alone. The installer writes the application update path only; it does
not expose bootloader or factory-region operations.

The release contract treats the core deployed paths as one versioned unit.
The rendered install page, optional rendered manual, installer script,
release-versioned package path, package checksum, package identity, and
`SHA256SUMS` must all come from the same release tag. A stable `*-usb.fwsc`
alias may remain on the server, but it must not be the installer’s source of
truth. The canonical deploy helper also checks that the package filename
matches the installer’s `RELEASE_VERSION`. After copying the payload to the live site, verify the page and package
from a fresh browser context; do not use an already-open tab as evidence.

## FX management shell

`framework/fx.h` provides an audio-neutral `FmFxShell`. A product registers
static `FmFxDescriptor` records containing an effect name and up to four
`FmControlDescriptor` parameter slots. The shell owns selected-effect state,
parameter defaults, clamping, and K1–K4 adjustment routing; the product owns
the actual DSP and decides when to apply the values.

The Foundation probe exposes the reference interaction: `FX` enters and cycles
the two FX pages, `HOME` exits them, and K1–K4 edit the four parameter slots.
Its two displayed slots are intentionally audio-inert placeholders. Each slot
also exposes two inert calibration pages so the shared multi-page calibration
interaction can be exercised without claiming that Foundation contains an
effect. A product should register named effects and connect the returned values
to its own audio graph.

## FX calibration pages

`framework/calibration.h` provides the shared maintainer-facing calibration
contract. `FmCalibrationDescriptor` describes bounded calibration parameters;
`FmCalibrationState` keeps page zero as the normal FX page and uses one-based
pages for calibration; and `fm_calibration_adjust()` centralizes inclusive
bounds handling. Products retain ownership of stored values and DSP
synchronization.

`framework/render.h` provides `FmCalibrationRenderModel` and
`fm_standard_render_calibration()`. The shared renderer owns the `FX CAL`
layout and the `SEL: NEXT CALIBRATE` / `FX: NORMAL FX PAGE` presentation.
Products should enter calibration with `fm_calibration_advance()`, leave it
with `fm_calibration_exit()`, and use `fm_calibration_label()` for the
standard `TRIMPOT` suffix. Effects with no calibration parameters remain on
their normal FX page.

For bounded directional controls, `framework/led.h` provides
`fm_led_range_indicate()`. It is value-agnostic: a product may use it for
octave travel, waveform parts, register selection, or opt out and retain its
own LED policy.

## Optional MIDI CC routing

`framework/cc.h` provides `fm_midi_cc_route_value()` for products that want
absolute MIDI CC control. Declare `FmMidiCcRoute` entries that connect CC
numbers `0–119` to `FmControlDescriptor` IDs. The helper maps the incoming
`0–127` value to the control's inclusive range and returns the ID/value pair.
The input pump has already applied source and channel policy, while the
product remains responsible for applying the value to its voice, marking
settings dirty, and deciding whether it should be persisted. CC `120–127`
remain reserved for channel-mode and panic behavior.

## Short-page router

`framework/page.h` provides a fixed-size, descriptor-driven router for short
performance pages. Each descriptor declares an ID, family, entry button, exit
button, page kind, and the performance-button mask that remains active while
the page is visible. Repeated presses of the same entry button advance through
that family and wrap; another entry button jumps to its first page. The active
entry and exit buttons can be used directly by the product LED compositor.
The controller also exposes the active page's one-based family position and
family count, so a product can display a consistent `current/total` indicator
such as `2/3` without duplicating descriptor traversal logic. Single-page
families may omit the indicator.

The generated starter host scenario also covers the complete short-press graph:
GLO, FX, and SEQ each jump directly to the other two families, each destination
opens on page one, and HOME returns to root. This routing behavior is part of
the bootstrap contract, not a product-specific convenience.

### Standard short-page LED affordance

Foundation hardening must make every available short-press family visibly
reachable from every other available short-press family. On HOME, all enabled
short-page entry buttons glow. While any short-page family is active, its entry
button and every other enabled short-page entry button remain illuminated so
the complete short-press graph is discoverable. Capability manifests determine
which family buttons are available; Credits, DEV, Easter eggs, and explicitly
product-specific actions remain separate modal or exception policies. This is
currently a queued hardening item, not a requirement for the next Foundation
release unless it is intentionally included.

New products should prefer `FmPageController` and its
`fm_page_controller_*()` helpers. The controller centralizes selecting a page
from a pressed entry button, consuming the declared exit button, exposing the
active performance-button mask, and adding entry/exit buttons to the bright LED
mask. The lower-level `FmPageRouter` API remains available for compatibility
and for products that need custom routing.

`framework/render.h` provides the standard callback-driven renderers for the
Credits, MIDI, MAIN Output, LFO, FX, calibration, EDIT, ENV, SAVE, REC, and
SEQ contracts. A product supplies only the small platform bridge that maps
shared text styles and rectangles to its fonts, colors, and canvas primitives;
it does not own the standard page layout. The shared renderers fix the layout,
field positions, page numbering, navigation, and exit/help text while models
provide product-specific strings, values, effect descriptors, and optional
approved Credits decoration.

Future Foundation hardening should extend this family renderer contract with
an optional decoration/raster callback, modeled after the Credits decoration
callback. The callback must not replace the shared family layout, navigation,
or text contract: it should add an optional asset-backed visual layer while
the standard renderer remains authoritative. Raster assets must be
capability-gated and excluded at build time when unused, with host coverage
for both decorated and undecorated family pages. This remains queued for a
future Foundation release.

This renderer inventory is part of the bootstrap contract. A family used by a
new product must be present in this Foundation inventory before the product
adopts it. HOME is not yet a standard Foundation renderer; add and test a
shared HOME descriptor/renderer before a future product treats HOME pages as
standard. Until then, a product-local HOME renderer does not satisfy the
complete-interface bootstrap rule and must be recorded as an approved custom
exception if it is retained.

The EDIT, ENV, SAVE, REC, and SEQ renderers use
`FmStandardFamilyRenderModel`: Foundation supplies the family geometry and
page behavior, while the product supplies the heading, status, four control
labels and values, instruction text, and footer. Their initial Foundation
probe content is intentionally minimal, but the page contracts and renderer
entry points are functional and ready for products to populate. When adding a
page to an existing family, add or extend the shared model and renderer path
first; do not create a product-local canvas layout unless the page is
explicitly a product-specific visual exception. Product-specific pages must
be identified as custom in the product conformance document.

The Foundation probe demonstrates the contract with four GLO pages: MIDI
Management, MIDI Monitor, MIDI Input, and MAIN Output. GLO cycles them, FX
opens the two-page FX family, and HOME exits any short page. The MIDI Input
page uses SELECT for the reusable ALL/OFF/USB/TRS source policy; ALL preserves
the Foundation default of accepting both USB and TRS. OCT−/OCT+ are declared
as active performance controls on all MIDI pages and the FX page. A future
product can grow a family from one descriptor to five without changing the
router. Long-press informational pages such as Credits remain
Foundation-rendered modal pages and do not become part of the short-page cycle
accidentally.

## Credits and package identity

framework/credits.h defines the product-owned content contract for a Credits
page: product name, version/build label, package identity, author, platform,
license, footer, and exit button. The renderer remains Foundation-owned; a
product may supply only the declared content and explicitly approved
decoration. Foundation's workflow generates
the identity header from the development or release package version, giving
the page the identity that will actually be reported by the package.

## Build and review rules

1. Keep the foundation revision and recursive submodule pinned.
2. Make the product overlay explicit in the workflow.
3. Use machine-safe package IDs and executable names; human-readable display
   names belong in metadata or the UI.
4. Do not call private helpers from the upstream template unless they are
   copied deliberately and reviewed; the unity build can make private symbols
   look deceptively available.
5. Avoid unsupported target arithmetic, especially 64-bit division.
6. Add host tests before hardware testing for every control or state change.
7. Archive the exact package and SHA-256 before any flash.

## Licensing and attribution

The Foundation application files are MPL-2.0. Keep their SPDX headers and
make modified MPL-covered source available under the applicable terms.
Preserve the upstream `fm1-base` and `felucca-bsp` notices. Review
`THIRD_PARTY_NOTICES.md` before enabling optional Bluetooth, Wi-Fi, SD, font,
or Ableton Link features.

Do not imply endorsement by fm1-base contributors, Felucca contributors,
M-VAVE, JieLi, or any instrument manufacturer used as a sonic reference.

## Hardware boundary

A successful host build is not hardware authorization. The candidate must
have a package review, full-flash backup, M-Flasher preflight, and explicit
write authorization. The current validated unit has flash ID `0x856014` and
chip key `0x980F`; other flash variants require separate validation.
