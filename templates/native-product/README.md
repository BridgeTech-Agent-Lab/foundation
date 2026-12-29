# FM-1 native product starter

This directory is a small, copyable starting point for a new native FM-1
instrument. It is deliberately a product skeleton, not a finished voice.

## Required Foundation inheritance

Every new FM-1 synth must be created from this Foundation starter. Before
adding product-specific voice or UI code, record the exact Foundation commit
used and create a conformance note that lists the shared services adopted,
the services intentionally omitted, and any product-owned extensions.

The complete rule is defined in the Foundation repository's
[`foundation-inheritance.md`](https://github.com/BridgeTech-Agent-Lab/foundation/blob/main/docs/policies/foundation-inheritance.md).
The Foundation snapshot and conformance record are source-provenance files;
keep them with the product for every release. Existing products update their
snapshot deliberately when they need a Foundation correction or capability;
they do not silently follow Foundation `main`.

If a behavior, helper, page, diagnostic, input mapping, range, split, or
hardware convention is not clearly rooted in Foundation, stop and ask the
prompter before implementing it. Do not guess or import a convention from
another product; record the answer in the product contract and tests. When in
doubt, ask the prompter.

Do not bootstrap a new product by copying an older synth repository or by
selectively copying helpers from another product. Use
`tools/create_native_product.py` and keep the generated shared framework,
tests, license files, asset pipeline, and workflows together.

The generated repository includes an MPL-2.0 `LICENSE` and a
`THIRD_PARTY_NOTICES.md` file documenting the pinned `fm1-base` platform,
recursive board support, and optional component obligations.

It also includes `foundation.snapshot` and
`docs/foundation-conformance.md`. Keep both files with the product: they
record the exact Foundation commit and the boundary between inherited and
product-owned behavior.

The generated application is a complete Foundation shell, not a collection
of disconnected examples. It starts with every standard Foundation family
wired and usable: GLO/MIDI (including MAIN Output), FX and calibration,
EDIT, ENV, LFO, SAVE, REC, SEQ, DEV, Credits, page navigation, performance
controls, LEDs, MIDI/input plumbing, ARP state, LFO state, and MAIN-output
state. The starter audio path is intentionally silent until the product adds
its own voice and DSP. A product may omit or replace a Foundation feature
only through an explicit, prompter-approved exception recorded in its
conformance document and host tests.

All registered short-page entry buttons glow on HOME and remain illuminated
while any standard short page is active, so the available navigation graph is
always visible. The generated descriptor list is the capability manifest for
those buttons; do not maintain a separate product-local LED list.

Standard family pages also accept an optional `FmRenderDecoration` callback.
Use it only for product-owned raster decoration; the Foundation renderer still
owns the layout, navigation, and text. Leave it unset when no decoration is
needed so unused assets stay out of the build.

The HOME page uses the shared `FmHomeDescriptor` and
`fm_standard_render_home()` contract. Foundation owns the title, note/master
status, seven encoder cells, and footer status layout; a product supplies its
labels and live values. Product-owned graphics remain optional decoration,
not a replacement HOME renderer.

Use `tools/create_native_product.py` from the Foundation repository to create
a new product repository with this starter, the shared framework headers and
tests, the touch-contract checker, and a configured native CI workflow.

The generated product owns:

- `__PRODUCT_DIR__/app.c` and `__PRODUCT_DIR__/app.h`;
- `__PRODUCT_DIR__/version.h`, with a CI-generated `DEV` or release version;
- `__PRODUCT_DIR__/tests/basic.txt`;
- product metadata and any generated raster assets;
- a shared-rendered Credits page with a lit HOME exit affordance;
- the complete Foundation standard page shell: GLO/MIDI and MAIN Output,
  FX with calibration pages, EDIT, ENV, LFO, SAVE, REC, and SEQ, all using
  the shared page controller, LEDs, performance-button policy, and standard
  renderers;
- functional Foundation ARP, LFO, FX-shell, calibration, MAIN-output, MIDI,
  encoder, and page-controller state with bounded starter controls; these
  services are audio-neutral until the product connects its DSP;
- a two-page DEV diagnostic screen using `framework/dev.h` and
  `fm_standard_render_dev()`, with SEL navigation, generated identity,
  current-note/source/gate feedback, and the full diagnostic octave/MIDI
  range;
- `framework/keyboard.h`, with one explicit keyboard/range contract and DEV
  note/octave diagnostics;
- `tools/generate_assets.py` and the shared deterministic raster generator;
- `tools/check_target_arithmetic.py`, which rejects target-unsafe wide
  division before the SDK build;
- `resource-budget.json` and `tools/check_target_budget.py`, which check the
  generated flash/RAM report and enforce the audio-callback safety contract;
- the copied `framework/` services, runtime sources, and tests;
- the opt-in `framework/output.h` MAIN-output attenuation service, with a
  conservative −24 dB default when a product adopts it;
- `foundation.snapshot` and `docs/foundation-conformance.md`, recording the
  inherited Foundation commit and conformance boundary;
- `tools/check_foundation_inheritance.py`, which validates the bootstrap
  contract before the native build;
- `tools/overlay_fm1_metadata.py`, which safely replaces or inserts product
  metadata and requires a full HTTPS repository URL;
- the native workflow under `.github/workflows/`.
- `install.html`, a browser installer page with `${version}` release
  placeholders;
- a playable browser emulator built from the same application code, published
  under `emu/` with its shared fonts;
- `web/<slug>-installer.js` and the pinned Web MIDI modules under
  `web/vendor/fm1-base/`;
- a release-triggered web workflow under `.github/workflows/`, which verifies
  the tagged firmware package, renders the release version and identity,
  builds and validates the playable emulator, validates the deployable
  payload, attaches a website archive to the release, and uploads a
  deployable candidate artifact;
- the canonical `fm1-firmware/tools/deploy-web-assets.sh` helper, which
  verifies a candidate archive and copies the release-owned website files to
  a remote site. Product starters do not carry a private copy of this shared
  deployment tool.

The starter app intentionally enables touch input and calls the Foundation
touch wrappers in the required lifecycle hooks. Replace its silent audio and
minimal host expectations with the product's voice and controls only after
the first native package builds.

The starter DEV page is part of the Foundation contract. Keep the shared
identity and current-input renderer when adding product diagnostics; do not
replace it with a product-local DEV canvas. DEV remains unrestricted for
diagnostic purposes, independently of the product's normal note range. A
product declares its available DEV inputs with `FM_DEV_CAP_MIDI`,
`FM_DEV_CAP_KEYBED`, and `FM_DEV_CAP_OCTAVE`; a non-keybed product uses the
same standard page with unavailable fields marked accordingly.

The generated workflow builds without Bluetooth (`--no-ble`). Bluetooth is an
explicit later platform choice, not an accidental dependency of a new
instrument.

Development and candidate builds also enable the `fm1-base` screen mirror.
This permits exact 240×240 PNG captures for UI validation without changing the
audio path; the capability is inactive until a mirror client requests a
session.

The generated native workflow also provides an opt-in `target_measurement`
dispatch for target-performance diagnostics. That path adds
`debug_stats = true`, enables counters only under `FM1B_DBGSTATS`, labels the
package as diagnostic-only, and records build/package/hash/provenance evidence.
Normal push and release builds remain stats-free; use the shared Foundation
measurement protocol for hardware diagnostics, never for release packaging.

The starter includes the optional timed block-render contract from
`framework/instrument.h`. Its implementation is overlaid and included in the
FM-1 unity build, so a product can use `FmInstrument` and `fm_render_block()`
without adding a second linker-specific source path.

The generated `version.h` is replaced during every CI build. Development
builds expose `PRODUCT_VERSION_LABEL` as `VERSION: DEV`; a tag such as
`__PRODUCT_SLUG__-v1.0.0` exposes `VERSION: 1.0.0`. Use that label anywhere
the product displays its version.

To add raster assets, create `docs/ui/raster-assets.json` and place source
images under `docs/ui/<product>/`. Run `tools/generate_assets.py` locally and
commit the generated headers. CI reruns the generator and fails if the
checked-in headers are stale or exceed their declared byte budgets.

When a product release is published with a tag such as
`__PRODUCT_SLUG__-v1.0.0`, the generated web workflow creates
`__PRODUCT_SLUG__-web-v1.0.0.tar.gz` as a release asset and uploads a
`__PRODUCT_SLUG__-web-<run>-candidate` artifact. Validate the artifact before
deploying it with `fm1-firmware/tools/deploy-web-assets.sh --check`; then pass
the same archive and an `scp` destination to deploy the installer page,
playable emulator, optional product manual, package, checksum, fonts, and
JavaScript assets without touching unrelated website files.
