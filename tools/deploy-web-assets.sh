#!/usr/bin/env bash
set -euo pipefail

usage() {
    cat >&2 <<'EOF'
Usage: tools/deploy-web-assets.sh WEB_ARCHIVE user@host:/remote/site/path
       tools/deploy-web-assets.sh --check WEB_ARCHIVE

WEB_ARCHIVE may be a .tar.gz/.tgz release archive or a .zip workflow artifact.

Deploys the release-owned web payload:
  install.html  installer page
  <product>-manual.html  optional product manual
  downloads/    firmware package
  web/          installer and vendor JavaScript
  emu/          optional playable browser emulator
  fonts/        emulator fonts when emu/ is present
  SHA256SUMS    package checksum
EOF
}

check_only=0
if [[ $# -eq 2 && "$1" == "--check" ]]; then
    check_only=1
    archive=$2
    destination=""
elif [[ $# -eq 2 ]]; then
    archive=$1
    destination=$2
else
    usage
    exit 2
fi

if [[ ! -s "$archive" ]]; then
    echo "archive not found or empty: $archive" >&2
    echo "Pass the archive's full or relative path, for example:" >&2
    echo "  ~/Downloads/<product>-web-<run>-candidate.zip" >&2
    exit 1
fi

work_dir="$(mktemp -d "${TMPDIR:-/tmp}/fm1-web-deploy.XXXXXX")"
cleanup() {
    rm -rf "$work_dir"
}
trap cleanup EXIT

case "$archive" in
    *.tar.gz|*.tgz) tar -xzf "$archive" -C "$work_dir" ;;
    *.zip) unzip -q "$archive" -d "$work_dir" ;;
    *)
        echo "unsupported archive type: $archive" >&2
        echo "Use a .tar.gz, .tgz, or .zip archive." >&2
        exit 1
        ;;
esac

shopt -s nullglob
top_level=("$work_dir"/*)
payload_dir="$work_dir"
if [[ ! -f "$payload_dir/install.html" && ${#top_level[@]} -eq 1 && -d "${top_level[0]}" ]]; then
    payload_dir="${top_level[0]}"
fi

test -s "$payload_dir/install.html"
test -s "$payload_dir/SHA256SUMS"

manual_path=""
for candidate in "$payload_dir"/*-manual.html; do
    if [[ -s "$candidate" ]]; then
        manual_path="$candidate"
        break
    fi
done

package_paths=("$payload_dir"/downloads/*.fwsc)
installer_path="$(find "$payload_dir/web" -maxdepth 1 -type f -name '*-installer.js' -print -quit)"
test "${#package_paths[@]}" -eq 1
package_path="${package_paths[0]}"
test -s "$package_path"
test -n "$installer_path"
test -s "$installer_path"

emu_path=""
if [[ -e "$payload_dir/emu" || -e "$payload_dir/fonts" ]]; then
    test -d "$payload_dir/emu"
    test -s "$payload_dir/emu/index.html"
    test -s "$payload_dir/emu/worklet.js"
    test -s "$payload_dir/emu/app.wasm"
    test -s "$payload_dir/fonts/fonts.css"
    emu_path="$payload_dir/emu"
fi

package_name="$(basename "$package_path")"
installer_name="$(basename "$installer_path")"
case "$installer_name" in
    *-installer.js) product_slug="${installer_name%-installer.js}" ;;
    *)
        echo "installer filename must end in -installer.js: $installer_name" >&2
        exit 1
        ;;
esac
release_version_count="$(grep -Ec '^const RELEASE_VERSION = \"[^\"]+\";$' \
    "$installer_path")"
test "$release_version_count" -eq 1
release_version="$(sed -n \
    's/^const RELEASE_VERSION = "\([^"]*\)";$/\1/p' \
    "$installer_path")"
test -n "$release_version"
if [[ ! "$release_version" =~ ^[0-9]+\.[0-9]+\.[0-9]+([-.+][0-9A-Za-z.-]+)?$ ]]; then
    echo "installer RELEASE_VERSION is not a release version: $release_version" >&2
    exit 1
fi
expected_package_name="${product_slug}-${release_version}.fwsc"
if [[ "$package_name" != "$expected_package_name" ]]; then
    echo "package must be release-versioned as $expected_package_name: $package_name" >&2
    echo "mutable or mismatched package names are not deployable" >&2
    exit 1
fi

grep -Fq "data-package-url=\"./downloads/$package_name\"" \
    "$payload_dir/install.html"
grep -Fq "const PACKAGE_URL = \"./downloads/$package_name\";" \
    "$installer_path"
grep -Fq "v$release_version" "$payload_dir/install.html"

if command -v sha256sum >/dev/null 2>&1; then
    (cd "$payload_dir" && sha256sum -c SHA256SUMS)
else
    (cd "$payload_dir" && shasum -a 256 -c SHA256SUMS)
fi

echo "Verified $package_name"
if [[ "$check_only" == 1 ]]; then
    echo "Archive validation complete; no upload performed."
    exit 0
fi
deploy_paths=(
    "$payload_dir/install.html"
    "$payload_dir/downloads"
    "$payload_dir/web"
    "$payload_dir/SHA256SUMS"
)
if [[ -n "$manual_path" ]]; then
    deploy_paths+=("$manual_path")
fi
if [[ -n "$emu_path" ]]; then
    deploy_paths+=("$payload_dir/emu" "$payload_dir/fonts")
fi
echo "Deploying release web payload to $destination"
scp -r "${deploy_paths[@]}" "$destination/"
echo "Deployment complete; other website files were not modified."
