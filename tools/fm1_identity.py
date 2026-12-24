#!/usr/bin/env python3
"""Encode and decode the FM-1 Firmware Hub package identity."""

from __future__ import annotations

import re


IDENTITY_OFFSET = 0x2F
IDENTITY_STRIDE = 0x30
IDENTITY_LENGTH = 20
VERSION_RE = re.compile(r"^(\d+)\.(\d+)\.(\d+)(?:-.+)?$")
PREFIX_RE = re.compile(r"^FM-1_[0-9A-Fa-f]{4,}$")


def expected_identity(prefix: str, version: str) -> str:
    """Return the compact identity expected for a DEV or release package.

    Release identities use one digit each for major and minor and two digits
    for patch, matching the Firmware Hub convention used by current products.
    """
    if not PREFIX_RE.fullmatch(prefix):
        raise ValueError(f"invalid identity prefix: {prefix}")
    if version == "DEV":
        return prefix + "00"
    match = VERSION_RE.fullmatch(version)
    if not match:
        raise ValueError(f"version must be DEV or MAJOR.MINOR.PATCH: {version}")
    major, minor, patch = (int(value) for value in match.groups())
    if major > 9 or minor > 9 or patch > 99:
        raise ValueError(
            "FM-1 release identity requires major/minor <= 9 and patch <= 99: "
            f"{version}"
        )
    return f"{prefix}{major}{minor}{patch:02d}"


def package_identity(package: bytes) -> str:
    """Decode the identity bytes embedded in an FM-1 package."""
    required = (IDENTITY_LENGTH - 1) * IDENTITY_STRIDE + IDENTITY_OFFSET + 1
    if len(package) < required:
        raise ValueError("package is too small to contain an FM-1 identity")
    return "".join(
        chr((package[index * IDENTITY_STRIDE + IDENTITY_OFFSET] - index - 1) & 0xFF)
        for index in range(IDENTITY_LENGTH)
        if package[index * IDENTITY_STRIDE + IDENTITY_OFFSET] != 0x7D
    )


def main() -> None:
    import argparse

    parser = argparse.ArgumentParser()
    parser.add_argument("--prefix", required=True)
    parser.add_argument("--version", required=True)
    args = parser.parse_args()
    print(expected_identity(args.prefix, args.version))


if __name__ == "__main__":
    main()
