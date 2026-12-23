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

## Intentionally omitted Foundation services

List the available Foundation services that this product does not currently
use. Omission is a product decision, not permission to delete the shared
framework snapshot.

## Product-owned extensions

List product-specific audio, UI, input, persistence, or measurement services
that are not part of Foundation.
