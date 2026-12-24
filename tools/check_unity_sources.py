#!/usr/bin/env python3
"""Check that product runtime framework sources enter the unity build."""

from __future__ import annotations

import argparse
import re
from pathlib import Path


INCLUDE_RE = re.compile(
    r'^\s*#include\s+"framework/([^"/]+\.c)"\s*$', re.MULTILINE)


def runtime_sources(framework_dir: Path) -> list[str]:
    return sorted(
        path.name for path in framework_dir.glob("*.c")
        if not path.name.endswith("_test.c")
    )


def check(app_path: Path, framework_dir: Path) -> None:
    if not app_path.is_file():
        raise SystemExit(f"unity sources: missing application: {app_path}")
    if not framework_dir.is_dir():
        raise SystemExit(
            f"unity sources: missing framework directory: {framework_dir}")

    sources = runtime_sources(framework_dir)
    included = set(INCLUDE_RE.findall(app_path.read_text()))
    missing = [name for name in sources if name not in included]
    if missing:
        raise SystemExit(
            "unity sources: application does not explicitly include "
            + ", ".join(f"framework/{name}" for name in missing))
    print(f"unity sources: {len(sources)} runtime implementation(s) covered")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--app", type=Path, required=True)
    parser.add_argument("--framework-dir", type=Path, required=True)
    args = parser.parse_args()
    check(args.app, args.framework_dir)


if __name__ == "__main__":
    main()
