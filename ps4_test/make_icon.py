#!/usr/bin/env python3
import struct
import sys
import zlib
from pathlib import Path


SIZE = 512
BACKGROUND = (21, 54, 82)
FOREGROUND = (235, 190, 75)


def chunk(kind: bytes, data: bytes) -> bytes:
    body = kind + data
    return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body))


pixels = bytearray()
for y in range(SIZE):
    pixels.append(0)
    for x in range(SIZE):
        cx = x - SIZE // 2
        cy = y - SIZE // 2
        in_ring = 112 * 112 <= cx * cx + cy * cy <= 174 * 174
        color = FOREGROUND if in_ring else BACKGROUND
        pixels.extend(color)

png = (
    b"\x89PNG\r\n\x1a\n"
    + chunk(b"IHDR", struct.pack(">IIBBBBB", SIZE, SIZE, 8, 2, 0, 0, 0))
    + chunk(b"IDAT", zlib.compress(bytes(pixels), 9))
    + chunk(b"IEND", b"")
)

output = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("icon0.png")
output.write_bytes(png)
