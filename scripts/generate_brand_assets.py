#!/usr/bin/env python3
"""Regenerate every desktop application icon from the Open Print Studio SVG master.

The upstream resource filenames are intentionally retained for binary/resource
compatibility with the existing desktop build system. Their generated contents
are branded Open Print Studio artwork.
"""
from __future__ import annotations

import io
from pathlib import Path

from PIL import Image, ImageOps
import resvg_py

ROOT = Path(__file__).resolve().parents[1]
MASTER = ROOT / "resources" / "images" / "OpenPrintStudioMark.svg"
IMAGES = ROOT / "resources" / "images"


def render(size: int) -> Image.Image:
    png = resvg_py.svg_to_bytes(svg_path=str(MASTER), width=size, height=size)
    return Image.open(io.BytesIO(bytes(png))).convert("RGBA")


def write_png(name: str, size: int, *, grayscale: bool = False) -> None:
    image = render(size)
    if grayscale:
        alpha = image.getchannel("A")
        image = ImageOps.grayscale(image).convert("RGBA")
        image.putalpha(alpha)
    image.save(IMAGES / name, format="PNG", optimize=True)
    print(f"Generated {name} ({size}x{size})")


def write_ico(name: str) -> None:
    image = render(512)
    image.save(
        IMAGES / name,
        format="ICO",
        sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)],
    )
    print(f"Generated {name} (multi-resolution ICO)")


def write_icns(path: Path) -> None:
    image = render(1024)
    image.save(path, format="ICNS")
    print(f"Generated {path.relative_to(ROOT)} (ICNS)")


def main() -> None:
    if not MASTER.is_file():
        raise SystemExit(f"Missing Open Print Studio master mark: {MASTER}")
    master_svg = MASTER.read_text(encoding="utf-8")
    if "#FF7A1A" not in master_svg:
        raise SystemExit("The master mark must use the Open Print Studio orange #FF7A1A.")
    if "#009688" in master_svg.lower() or "#009789" in master_svg.lower():
        raise SystemExit("Legacy teal branding is not allowed in the master mark.")

    png_targets = {
        "OrcaSlicer.png": 154,
        "OrcaSlicerTitle.png": 154,
        "OrcaSlicer-mac_128px.png": 128,
        "OrcaSlicer_128px.png": 128,
        "OrcaSlicer_154.png": 154,
        "OrcaSlicer_154_title.png": 184,
        "OrcaSlicer_192px.png": 192,
        "OrcaSlicer_192px_transparent.png": 192,
        "OrcaSlicer_32px.png": 32,
        "OrcaSlicer_64.png": 64,
    }
    for name, size in png_targets.items():
        write_png(name, size)

    write_png("OrcaSlicer_192px_grayscale.png", 192, grayscale=True)

    # The embedded web dialogs have two legacy-named logos. Keep their paths
    # for compatibility, but render them from the same Open Print Studio marks.
    web_image_dir = ROOT / "resources" / "web" / "image"
    web_image_dir.mkdir(parents=True, exist_ok=True)
    render(154).save(web_image_dir / "logo.png", format="PNG", optimize=True)
    vertical = resvg_py.svg_to_bytes(
        svg_path=str(IMAGES / "studio_logo.svg"), width=339, height=406
    )
    Image.open(io.BytesIO(bytes(vertical))).convert("RGBA").save(
        web_image_dir / "logo2.png", format="PNG", optimize=True
    )
    print("Generated embedded web logos")

    for name in ("OrcaSlicer.ico", "OrcaSlicerTitle.ico", "OrcaSlicer-mac_256px.ico"):
        write_ico(name)

    for path in (ROOT / "resources" / "Icon.icns", IMAGES / "OrcaSlicer.icns"):
        write_icns(path)


if __name__ == "__main__":
    main()
