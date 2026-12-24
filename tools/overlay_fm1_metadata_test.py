#!/usr/bin/env python3
"""Host tests for the fm1.toml metadata overlay contract."""

from __future__ import annotations

import tempfile
from pathlib import Path

from overlay_fm1_metadata import apply_metadata, validate_https_url


VALUES = {
    "name": "CHECK",
    "title": "Metadata Check",
    "id_prefix": "FM-1_7270",
    "usb_manufacturer": "BridgeTech Dynamics",
    "usb_product": "Metadata Check",
    "repo": "https://github.com/example/metadata-check",
    "site": "https://github.com/example/metadata-check",
    "licence": "MPL-2.0",
}


def main() -> None:
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / "fm1.toml"
        path.write_text(
            'name = "OLD"\n'
            'id_prefix = "FM-1_0000"\n'
            'usb_manufacturer = "Old"\n'
            'usb_product = "Old"\n'
            'repo = "https://example.com/old"\n'
            'site = "https://example.com/old"\n'
            'licence = "MPL-2.0"\n'
            'mirror = false\n')
        apply_metadata(path, VALUES)
        text = path.read_text()
        assert 'title = "Metadata Check"' in text
        assert 'mirror = true' in text
        assert text.count("title =") == 1
        assert text.count("mirror =") == 1

        apply_metadata(path, {**VALUES, "title": "Metadata Check 2"})
        text = path.read_text()
        assert 'title = "Metadata Check 2"' in text
        assert text.count("title =") == 1

    try:
        validate_https_url("BridgeTech-Agent-Lab/metadata-check")
    except SystemExit:
        pass
    else:
        raise AssertionError("repository slugs must not pass URL validation")

    print("fm1 metadata overlay: OK")


if __name__ == "__main__":
    main()
