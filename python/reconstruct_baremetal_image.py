"""Rebuild an RGB image from bare-metal quantized.bin output."""

import argparse
import struct
from pathlib import Path

import numpy as np
from PIL import Image


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--input", type=Path, default=Path("baremetal/sdcard/quant.bin"))
    parser.add_argument("--width", type=int, required=True)
    parser.add_argument("--height", type=int, required=True)
    parser.add_argument("--output", type=Path, default=Path("baremetal_quantized.png"))
    args = parser.parse_args()

    raw = args.input.read_bytes()
    count = struct.unpack_from("<I", raw, 0)[0]
    pixels = np.frombuffer(raw, dtype=np.uint8, offset=4, count=count * 3)
    if count != args.width * args.height or pixels.size != count * 3:
        raise ValueError("quantized.bin dimensions do not match the requested image shape")
    Image.fromarray(pixels.reshape(args.height, args.width, 3), mode="RGB").save(args.output)
    print(f"Wrote {args.output}")


if __name__ == "__main__":
    main()
