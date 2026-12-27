# __PRODUCT_DISPLAY_NAME__ Foundation conformance

This product was generated from the Foundation native-product starter.

## Foundation snapshot

- Source: `__FOUNDATION_REPOSITORY__`
- Commit: `__FOUNDATION_COMMIT__`

## Adopted Foundation services

List the shared Foundation services used by this product and the tests that
cover them.

For audio-producing products, explicitly record whether `framework/output.h`
is adopted. If adopted, apply MAIN attenuation after voice/FX processing and
before writing the stereo `lr` buffer; preserve the −24 dB safe boot default.

Development and candidate builds inherit Foundation's screen-mirror contract:
the generated `fm1.toml` must contain `mirror = true`, and the product must
remain compatible with exact PNG capture through `tools/fm1_mirror.py`.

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
