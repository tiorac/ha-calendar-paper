#!/usr/bin/env python3
"""
Gera headers Adafruit GFX (.h) a partir de DejaVuSans.ttf, no mesmo formato que
fontconvert.c (FreeType MONO, DPI 141, intervalo Unicode [first, last]).
"""
from __future__ import annotations

import os
import sys

try:
    import freetype as ft
except ImportError:
    print("Instale: pip install freetype-py", file=sys.stderr)
    sys.exit(1)

DPI = 141


class BitWriter:
    def __init__(self) -> None:
        self.row = 0
        self.sum = 0
        self.bit = 0x80
        self.first_call = True
        self.parts: list[str] = []

    def enbit(self, value: int) -> None:
        if value:
            self.sum |= self.bit
        self.bit >>= 1
        if self.bit == 0:
            if not self.first_call:
                if self.row >= 12:
                    self.parts.append(",\n  ")
                    self.row = 0
                else:
                    self.parts.append(", ")
            self.parts.append(f"0x{self.sum:02X}")
            self.sum = 0
            self.bit = 0x80
            self.first_call = False
            self.row += 1


def make_font(ttf_path: str, out_path: str, size_pt: int, first: int, last: int) -> None:
    face = ft.Face(ttf_path)
    interpreter_version = getattr(ft, "TT_INTERPRETER_VERSION_35", 35)
    try:
        ft.FT_Property_Set(
            face.library, "truetype", "interpreter-version", interpreter_version
        )
    except Exception:
        pass

    # Igual fontconvert.c: FT_Set_Char_Size(face, size<<6, 0, DPI, 0)
    face.set_char_size(size_pt << 6, 0, DPI, 0)

    font_name = os.path.basename(ttf_path)
    base = os.path.splitext(font_name)[0].replace(" ", "_").replace("-", "_")
    for ch in ".,;:!?":
        base = base.replace(ch, "_")
    depth = 8 if last > 127 else 7
    struct_name = f"{base}{size_pt}pt{depth}b"

    table: list[dict] = []
    bw = BitWriter()
    bitmap_offset = 0

    for i in range(first, last + 1):
        try:
            face.load_char(i, ft.FT_LOAD_TARGET_MONO)
            face.glyph.render(ft.FT_RENDER_MODE_MONO)
        except Exception:
            # glifo em falta: espaço vazio mínimo
            table.append(
                {
                    "bitmapOffset": bitmap_offset,
                    "width": 0,
                    "height": 0,
                    "xAdvance": size_pt // 2,
                    "xOffset": 0,
                    "yOffset": 0,
                }
            )
            continue

        g = face.glyph
        bitmap = g.bitmap
        left = g.bitmap_left
        top = g.bitmap_top
        adv = (g.advance.x + 32) >> 6

        rows = bitmap.rows
        pitch = bitmap.pitch
        buf = bitmap.buffer

        for y in range(rows):
            for x in range(bitmap.width):
                byte = x // 8
                bit = 0x80 >> (x & 7)
                if pitch == 0:
                    v = 0
                else:
                    v = buf[y * pitch + byte] & bit
                bw.enbit(v)

        n = (bitmap.width * rows) & 7
        if n:
            for _ in range(8 - n):
                bw.enbit(0)

        w = bitmap.width
        h = bitmap.rows
        y_off = 1 - top if h else 0

        table.append(
            {
                "bitmapOffset": bitmap_offset,
                "width": w,
                "height": h,
                "xAdvance": adv,
                "xOffset": left,
                "yOffset": y_off,
            }
        )
        bitmap_offset += (w * h + 7) // 8

    # yAdvance aproximado (fontconvert usa face->size->metrics.height >> 6)
    metrics = face.size
    if metrics.height:
        y_adv = abs(metrics.height) >> 6
    else:
        y_adv = table[0]["height"] if table else size_pt

    lines: list[str] = []
    lines.append("#pragma once")
    lines.append("#include <Adafruit_GFX.h>")
    lines.append("")
    lines.append(f"const uint8_t {struct_name}Bitmaps[] PROGMEM = {{")
    lines.append("  " + "".join(bw.parts).lstrip())
    if bw.parts:
        lines[-1] = lines[-1].rstrip()
    lines.append(" };")
    lines.append("")
    lines.append(f"const GFXglyph {struct_name}Glyphs[] PROGMEM = {{")
    for idx, i in enumerate(range(first, last + 1)):
        t = table[idx]
        comment = f"  // 0x{i:02X}"
        if 32 <= i <= 126:
            comment += f" '{chr(i)}'"
        comma = "," if i < last else ""
        lines.append(
            f"  {{ {t['bitmapOffset']:5d}, {t['width']:3d}, {t['height']:3d}, "
            f"{t['xAdvance']:4d}, {t['xOffset']:4d}, {t['yOffset']:4d} }}{comma}{comment}"
        )
    lines.append(" };")
    lines.append("")
    lines.append(f"const GFXfont {struct_name} PROGMEM = {{")
    lines.append(f"  (uint8_t  *){struct_name}Bitmaps,")
    lines.append(f"  (GFXglyph *){struct_name}Glyphs,")
    lines.append(f"  0x{first:02X}, 0x{last:02X}, {y_adv} }};")
    lines.append("")
    approx = bitmap_offset + (last - first + 1) * 7 + 7
    lines.append(f"// Approx. {approx} bytes")
    lines.append("")

    os.makedirs(os.path.dirname(out_path) or ".", exist_ok=True)
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines))

    print(f"OK {size_pt}pt -> {out_path} (~{approx} bytes)")


def main() -> None:
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ttf = os.path.join(root, "fonts", "DejaVuSans.ttf")
    out_dir = os.path.join(root, "include", "fonts")
    if not os.path.isfile(ttf):
        print(f"Nao encontrado: {ttf}", file=sys.stderr)
        sys.exit(1)

    # 9–24: Latin-1 (32–255) para texto em português. 52pt: só dígitos — fonte grande faria
    # bitmapOffset > 65535 (limite uint16_t em GFXglyph) se incluísse todos os glifos.
    jobs = [
        (9, 32, 255, "DejaVuSans9pt8b.h"),
        (12, 32, 255, "DejaVuSans12pt8b.h"),
        (18, 32, 255, "DejaVuSans18pt8b.h"),
        (24, 32, 255, "DejaVuSans24pt8b.h"),
        (52, ord("0"), ord("9"), "DejaVuSans52pt7b.h"),
    ]
    for sz, first, last, filename in jobs:
        out = os.path.join(out_dir, filename)
        make_font(ttf, out, sz, first, last)


if __name__ == "__main__":
    main()
