# __PRODUCT_DISPLAY_NAME__ Foundation conformance

This product was generated from the Foundation native-product starter.

## Foundation snapshot

- Source: `__FOUNDATION_REPOSITORY__`
- Commit: `__FOUNDATION_COMMIT__`

## Adopted Foundation services

The generated starter adopts the complete standard Foundation shell by
default. This includes the page controller and descriptors for GLO/MIDI and
MAIN Output, FX and calibration, EDIT, ENV, LFO, SAVE, REC, and SEQ; the
shared renderers; Credits and DEV; input/MIDI; ARP; LFO state; encoder
routing; LEDs; and MAIN-output state. The starter audio path is deliberately
silent, so product DSP is the only intentionally unfinished part.

When product work begins, replace this paragraph with the product's concrete
DSP and control bindings and name the host tests that cover each adopted
service. Do not remove a standard family because its initial content is
generic. If the product genuinely does not need a Foundation feature, record
the explicit prompter-approved exception under the omission section below.

For audio-producing products, explicitly record whether `framework/output.h`
is adopted. If adopted, apply MAIN attenuation after voice/FX processing and
before writing the stereo `lr` buffer; preserve the −24 dB safe boot default.

Development and candidate builds inherit Foundation's screen-mirror contract:
the generated `fm1.toml` must contain `mirror = true`, and the product must
remain compatible with exact PNG capture through `tools/fm1_mirror.py`.

The registered short-page descriptors are also the navigation capability
manifest. HOME and every active standard short page illuminate all available
short-page entry buttons; modal Credits/DEV and product-specific exceptions
retain their own LED policies.

Standard family models expose an optional `FmRenderDecoration` callback for
product-owned raster decoration. The generated starter leaves it unset; any
product that adopts it must keep the shared renderer authoritative and gate
the corresponding assets out of builds that do not use them.

HOME uses the Foundation-owned `FmHomeDescriptor` and
`fm_standard_render_home()` renderer. The product supplies control labels and
live values through the model; any product-owned keybed or other graphic is an
optional decoration, not a replacement HOME page renderer.

## Target-performance diagnostic contract

The generated native workflow exposes an opt-in manual `target_measurement`
input. Enabling it creates a diagnostic-only package with the pinned
`fm1-base` `debug_stats = true` setting. The starter enables the platform
counters only under `FM1B_DBGSTATS`; normal push builds and release builds
remain stats-free, and the diagnostic path is rejected for release tags.

The native evidence bundle records the diagnostic flag, build identity,
package identity, package SHA-256, and measurement provenance. Use the shared
[FM-1 target performance measurement protocol](fm1-target-performance-measurement.md)
for hardware testing. A diagnostic package is never a release candidate.

## Standard DEV contract

This starter adopts the shared DEV state and renderer from
`framework/dev.h` and `framework/render.h`. The generated two-page DEV
diagnostic must retain:

- the standard identity page and current-input page;
- SEL page navigation and HOME exit;
- current note name/MIDI number, source, gate, held count, and octave
  feedback;
- the Foundation diagnostic octave range and unrestricted MIDI `0…127`
  behavior, separate from the product's normal performance limits; and
- deterministic cross-source note release and redraw behavior.

Product-specific diagnostics may extend this contract, but must not replace or
silently narrow the shared behavior. Record any intentional exception below
and add focused host coverage before hardware testing.

Declare capabilities independently with `FM_DEV_CAP_MIDI`,
`FM_DEV_CAP_KEYBED`, and `FM_DEV_CAP_OCTAVE`. NRDLR, Laboratory, and
Phasewalk are non-keybed profiles: they retain the standard DEV page while
marking keybed/octave fields unavailable unless the product explicitly adopts
an applicable capability.

## Intentionally omitted Foundation services

List the available Foundation services that this product does not currently
use. Omission is a product decision, not permission to delete the shared
framework snapshot.

## Product-owned extensions

List product-specific audio, UI, input, persistence, or measurement services
that are not part of Foundation.

Before adding a product-owned extension, confirm its behavior with the
prompter when it is not directly rooted in a Foundation service or contract.
Record that decision here and add focused host coverage before hardware
validation.
