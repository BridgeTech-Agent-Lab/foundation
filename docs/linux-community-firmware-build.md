# Historical Linux community FM-1 Dinghy build

The proof-of-concept workflow described by this document has been retired
from the Foundation repository. It is retained here as historical project
documentation; it is not part of the active Foundation build or release
pipeline.

The retired workflow was a proof-of-concept GitHub Actions workflow that
built the documented community example firmware, Dinghy, on an Ubuntu-hosted
runner.

## Pinned sources

- `mvave-fm1` reference revision: `5607a600be7184f566dee46f0e53afb5595d0d48`
- Dinghy source revision: `14cda7a85d867d9fce7fdc1359b811866cad360e`
- Dinghy repository: `https://github.com/zvenson/dinghy`

## Build flow

It used the same container/build flow documented by `maxfridbe/mvave-fm1`:

1. `./mvave-build.sh fetch-vendor`
2. `./mvave-build.sh image`
3. `./mvave-build.sh clone dinghy`
4. `git -C src/dinghy fetch --depth 1 origin 14cda7a85d867d9fce7fdc1359b811866cad360e`
5. `git -C src/dinghy checkout --detach 14cda7a85d867d9fce7fdc1359b811866cad360e`
6. `./mvave-build.sh build dinghy`

It recorded the source revisions, vendor SHA-256 hashes, and the resulting
`.fwsc` SHA-256 in the GitHub Actions step summary. It uploaded the `.fwsc`
and its SHA-256 file only if the build succeeded.

## Constraints

- Uses an Ubuntu GitHub-hosted runner.
- Downloads vendor toolchain files only during the workflow run.
- Does not commit vendor toolchains, SDK binaries, or proprietary firmware.
- Does not use the BoarO code, the official `fm1_open` Windows toolchain, or M-Flasher.
- Does not access or flash hardware.
- Does not modify repository settings, secrets, or environments.
