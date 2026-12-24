#!/usr/bin/env python3
"""Small deterministic contract test for FM-1 identity encoding."""

from fm1_identity import (
    IDENTITY_OFFSET,
    IDENTITY_STRIDE,
    expected_identity,
    package_identity,
)


def encoded_package(identity: str) -> bytes:
    raw = bytearray([0x7D] * (20 * IDENTITY_STRIDE))
    for index, character in enumerate(identity):
        raw[index * IDENTITY_STRIDE + IDENTITY_OFFSET] = (
            ord(character) + index + 1
        ) & 0xFF
    return bytes(raw)


assert expected_identity("FM-1_8314", "DEV") == "FM-1_831400"
assert expected_identity("FM-1_8314", "1.0.8") == "FM-1_83141008"
assert expected_identity("FM-1_7268", "2.3.14-beta") == "FM-1_72682314"
for identity in ("FM-1_831400", "FM-1_83141008", "FM-1_72682314"):
    assert package_identity(encoded_package(identity)) == identity
print("FM-1 identity contract: PASS")
