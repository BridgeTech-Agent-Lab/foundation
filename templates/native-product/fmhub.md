# Firmware Hub project note

Complete `fmhub.json`, add the square card image, and obtain the Hub-issued
`verify` token before the first release. The project release contract is
documented at `docs/firmware-hub-product-release-contract.md` and enforced by
`tools/check_fmhub_metadata.py`.

Do not add a `license` property to `fmhub.json`. The root `LICENSE` file is the
license source used by the Hub.
