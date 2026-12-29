#!/usr/bin/env python3
"""Collect a failure-safe, reusable native-build evidence bundle."""

from __future__ import annotations

import argparse
import hashlib
import json
import shutil
import subprocess
from pathlib import Path


def copy_if_present(source: Path, destination: Path) -> None:
    if not source.is_file():
        return
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, destination)


def git_value(root: Path, *args: str) -> str:
    try:
        return subprocess.check_output(
            ["git", "-C", str(root), *args], text=True,
            stderr=subprocess.DEVNULL).strip()
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--product-dir", required=True)
    parser.add_argument("--build-root", type=Path, required=True)
    parser.add_argument("--source-root", type=Path, default=Path("."))
    parser.add_argument("--base-ref", default="unknown")
    parser.add_argument("--run-url", default="unknown")
    parser.add_argument("--run-number", default="unknown")
    parser.add_argument("--build-id", default="unknown")
    parser.add_argument("--package-id", default="unknown")
    parser.add_argument("--version", default="unknown")
    parser.add_argument("--target-measurement", default="false")
    parser.add_argument("--measurement-provenance", default="unknown")
    args = parser.parse_args()

    output = args.output
    output.mkdir(parents=True, exist_ok=True)
    build_root = args.build_root
    product_root = build_root.parent

    for path in sorted(build_root.glob("*.fwsc")):
        copy_if_present(path, output / "packages" / path.name)
    for pattern in ("*.json", "*.sha256", "*.txt"):
        for path in sorted(build_root.glob(pattern)):
            copy_if_present(path, output / "build" / path.name)
    for path in sorted((build_root / "host").glob("*.wav")):
        copy_if_present(path, output / "host" / path.name)
    copy_if_present(product_root / "tests" / "basic.txt", output / "tests" / "basic.txt")

    packages = []
    for path in sorted((output / "packages").glob("*.fwsc")):
        packages.append({
            "name": path.name,
            "bytes": path.stat().st_size,
            "sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
        })

    manifest = {}
    manifest_path = build_root / "firmware.json"
    if manifest_path.is_file():
        try:
            parsed = json.loads(manifest_path.read_text())
            if isinstance(parsed, dict):
                manifest = parsed
        except (OSError, json.JSONDecodeError):
            manifest = {"parse_error": True}

    summary = {
        "product_dir": args.product_dir,
        "base_ref": args.base_ref,
        "source_commit": git_value(args.source_root, "rev-parse", "HEAD"),
        "workflow_run": args.run_url,
        "run_number": args.run_number,
        "build_id": args.build_id,
        "package_id": args.package_id,
        "version": args.version,
        "target_measurement": args.target_measurement.lower() == "true",
        "measurement_provenance": args.measurement_provenance,
        "package_sha256": packages[0]["sha256"] if len(packages) == 1 else "",
        "manifest": manifest,
        "packages": packages,
        "host_wav_files": sorted(path.name for path in (output / "host").glob("*.wav")),
    }
    (output / "summary.json").write_text(json.dumps(summary, indent=2, sort_keys=True) + "\n")
    lines = [
        "FM-1 native build evidence",
        f"product_dir {args.product_dir}",
        f"base_ref {args.base_ref}",
        f"source_commit {summary['source_commit']}",
        f"workflow_run {args.run_url}",
        f"run_number {args.run_number}",
        f"build_id {args.build_id}",
        f"package_id {args.package_id}",
        f"version {args.version}",
        f"target_measurement_diagnostic {summary['target_measurement']}",
        f"measurement_provenance {args.measurement_provenance}",
        f"package_sha256 {summary['package_sha256']}",
        f"package_count {len(packages)}",
        f"host_wav_count {len(summary['host_wav_files'])}",
    ]
    for package in packages:
        lines.append(f"package {package['name']} {package['bytes']} {package['sha256']}")
    (output / "SUMMARY.txt").write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
