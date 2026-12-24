#!/usr/bin/env python3
"""Apply product metadata to an fm1.toml template safely."""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path
from urllib.parse import urlparse


def toml_string(value: str) -> str:
    return json.dumps(value, ensure_ascii=False)


def replace_or_append(text: str, key: str, value: str) -> str:
    pattern = re.compile(rf"(?m)^{re.escape(key)}\s*=.*$")
    matches = list(pattern.finditer(text))
    if len(matches) > 1:
        raise SystemExit(f"metadata field {key!r} appears more than once")
    line = f"{key} = {value}"
    if matches:
        match = matches[0]
        return text[:match.start()] + line + text[match.end():]
    return text.rstrip() + "\n" + line + "\n"


def validate_https_url(value: str) -> None:
    parsed = urlparse(value)
    if parsed.scheme != "https" or not parsed.netloc or any(
        character.isspace() for character in value
    ):
        raise SystemExit(
            f"repository must be a full https:// URL, got {value!r}")


def apply_metadata(path: Path, values: dict[str, str]) -> None:
    text = path.read_text()
    for key, value in values.items():
        text = replace_or_append(text, key, toml_string(value))
    text = replace_or_append(text, "mirror", "true")
    path.write_text(text)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--path", type=Path, required=True)
    parser.add_argument("--name", required=True)
    parser.add_argument("--title", required=True)
    parser.add_argument("--id-prefix", required=True)
    parser.add_argument("--usb-manufacturer", required=True)
    parser.add_argument("--usb-product", required=True)
    parser.add_argument("--repository", required=True)
    parser.add_argument("--license", required=True)
    args = parser.parse_args()

    validate_https_url(args.repository)
    if not args.path.is_file():
        raise SystemExit(f"missing fm1.toml: {args.path}")
    apply_metadata(args.path, {
        "name": args.name,
        "title": args.title,
        "id_prefix": args.id_prefix,
        "usb_manufacturer": args.usb_manufacturer,
        "usb_product": args.usb_product,
        "repo": args.repository,
        "site": args.repository,
        "licence": args.license,
    })


if __name__ == "__main__":
    main()
