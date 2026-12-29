#!/usr/bin/env python3
"""Stage a product application in a pinned fm1-base checkout for --web."""

from __future__ import annotations

import argparse
import shutil
import subprocess
from pathlib import Path

from fm1_identity import expected_identity


def write_headers(destination: Path, macro_prefix: str, build_id: str,
                  version: str, package_id: str) -> None:
    (destination / "build_id.h").write_text(
        "/* Generated for the browser emulator; do not edit. */\n"
        "#pragma once\n"
        f'#define {macro_prefix}_BUILD_ID "{build_id}"\n'
        f'#define {macro_prefix}_BUILD_LABEL "DEV " {macro_prefix}_BUILD_ID\n'
    )
    (destination / "version.h").write_text(
        "/* Generated for the browser emulator; do not edit. */\n"
        "#pragma once\n"
        f'#define {macro_prefix}_VERSION "{version}"\n'
        f'#define {macro_prefix}_VERSION_DISPLAY {macro_prefix}_VERSION\n'
        f'#define {macro_prefix}_VERSION_LABEL "VERSION: " {macro_prefix}_VERSION_DISPLAY\n'
    )
    (destination / "identity.h").write_text(
        "/* Generated for the browser emulator; do not edit. */\n"
        "#pragma once\n"
        f'#define {macro_prefix}_PACKAGE_ID "{package_id}"\n'
    )


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--source-root", type=Path, default=Path("."))
    parser.add_argument("--base-dir", type=Path, required=True)
    parser.add_argument("--product-dir", required=True)
    parser.add_argument("--slug", required=True)
    parser.add_argument("--display-name", required=True)
    parser.add_argument("--id-prefix", required=True)
    parser.add_argument("--release-version", required=True)
    parser.add_argument("--repository", required=True)
    parser.add_argument("--license", required=True)
    parser.add_argument("--macro-prefix", default="PRODUCT")
    parser.add_argument("--build-id")
    args = parser.parse_args()

    source_root = args.source_root.resolve()
    base_dir = args.base_dir.resolve()
    product_source = source_root / args.product_dir
    product_destination = base_dir / args.product_dir
    template = base_dir / "template"
    if not product_source.is_dir():
        raise SystemExit(f"missing product directory: {product_source}")
    if not template.is_dir():
        raise SystemExit(f"missing fm1-base template: {template}")
    if product_destination.exists():
        raise SystemExit(f"refusing to overwrite staged product: {product_destination}")

    shutil.copytree(template, product_destination)
    for name in ("app.c", "app.h"):
        source = product_source / name
        if not source.is_file():
            raise SystemExit(f"missing product source: {source}")
        shutil.copy2(source, product_destination / name)

    for name in ("build_id.h", "version.h", "identity.h"):
        source = product_source / name
        if source.is_file():
            shutil.copy2(source, product_destination / name)

    framework_source = source_root / "framework"
    framework_destination = product_destination / "framework"
    framework_destination.mkdir(parents=True, exist_ok=True)
    for source in framework_source.iterdir():
        if source.suffix in {".h", ".c"}:
            shutil.copy2(source, framework_destination / source.name)

    ui_source = product_source / "ui"
    if ui_source.is_dir():
        ui_destination = product_destination / "ui"
        ui_destination.mkdir(parents=True, exist_ok=True)
        for source in ui_source.glob("*.h"):
            shutil.copy2(source, ui_destination / source.name)

    try:
        short_sha = subprocess.check_output(
            ["git", "rev-parse", "--short=8", "HEAD"],
            cwd=source_root,
            text=True,
        ).strip()
    except (OSError, subprocess.CalledProcessError) as error:
        raise SystemExit("could not determine the product build ID") from error
    build_id = args.build_id or f"g{short_sha}"
    if not build_id.startswith("g"):
        raise SystemExit("--build-id must begin with g")
    package_id = expected_identity(args.id_prefix, args.release_version)
    write_headers(product_destination, args.macro_prefix, build_id,
                  args.release_version, package_id)

    overlay = source_root / "tools" / "overlay_fm1_metadata.py"
    if not overlay.is_file():
        raise SystemExit(f"missing metadata overlay tool: {overlay}")
    subprocess.run([
        "python3", str(overlay),
        "--path", str(product_destination / "fm1.toml"),
        "--name", args.slug.upper(),
        "--title", args.display_name,
        "--id-prefix", args.id_prefix,
        "--usb-manufacturer", "BridgeTech Dynamics",
        "--usb-product", args.display_name,
        "--repository", args.repository,
        "--license", args.license,
    ], check=True)
    print(f"staged {product_destination} for browser build")


if __name__ == "__main__":
    main()
