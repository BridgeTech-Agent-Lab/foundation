# FM-1 product release contract

Every new FM-1 product generated from Foundation must satisfy this contract
before its first release or Firmware Hub submission.

## Repository contract

- The root `LICENSE` is the complete canonical MPL-2.0 text. A short summary,
  URL, or custom notice is not a replacement for the full license text.
- `fmhub.json` contains only fields documented by the Firmware Hub. In
  particular, it must not contain a `license` field; the repository license is
  detected from `LICENSE`.
- Foundation products use only `synth` or `other` in `kinds` until another
  value has been separately validated.
- The card image is a repository file, square, 240–1024 pixels, and no larger
  than 300 KB.
- The Hub-issued `verify` token is present for a new submission.

## Release contract

- The package has a unique `FM-1_` identity, the update loader, and the exact
  expected package name.
- The identity prefix is checked in the Hub's live identity form before the
  first release. Record the accepted prefix and version-derived identity; do
  not assume that an apparently unused numeric range is available.
- The release is built from the tagged source and includes the checksum and
  package evidence.
- The release has been installed on real hardware from stock or another
  custom firmware, and the product can start the next firmware's loader.
- Browser/install assets are generated from the same release version and pass
  their package identity and checksum checks.
- The deployed browser payload is one versioned unit: the install page's
  visible version, installer script's `RELEASE_VERSION` and cache-buster,
  release-versioned package URL, expected package size, expected SHA-256,
  package identity, and `SHA256SUMS` must all describe the same release tag. A
  stable package path may remain as a convenience alias, but it must not be
  the installer’s source of truth or be used as release evidence.
- After deployment, perform a fresh-context web-install check. Confirm the
  live page version and successful package checksum before flashing hardware;
  an old browser tab or cached script must not be accepted as release
  evidence.
- No release tag is created until native, package, web, and hardware checks
  are complete.

## Release cadence

For a given product, leave at least 24 hours between public releases. Publish
when a meaningful, validated body of work is ready rather than releasing every
small commit. If a long period passes without a release, a smaller maintenance
release is acceptable so completed work is not stranded indefinitely. This
cadence applies per product and does not delay unrelated products.

## Automated enforcement

`tools/check_fmhub_metadata.py` enforces the machine-checkable metadata rules.
The native product starter copies it into each new product and runs it in CI.
The Foundation workflow also checks that the starter contains the canonical
license, metadata scaffold, contract document, and validator.

The external source of this contract is the current [Firmware Hub submission
guide](https://thefirmwarehub.com/submit/) and [knowledge
base](https://thefirmwarehub.com/kb/). Foundation intentionally adds stricter
local rules where the Hub's behavior has been fragile.
