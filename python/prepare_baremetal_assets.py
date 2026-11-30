"""Create compact FAT32 assets for the Zybo bare-metal application."""

import argparse
import struct
from pathlib import Path

import numpy as np
from PIL import Image


def write_assets(points: np.ndarray, centroids: np.ndarray, output_dir: Path) -> None:
    points = np.asarray(points, dtype=np.uint8).reshape(-1, 3)
    centroids = np.asarray(centroids, dtype=np.uint8).reshape(-1, 3)
    if not 1 <= len(centroids) <= 16:
        raise ValueError("The accelerator supports 1 to 16 centroids")

    output_dir.mkdir(parents=True, exist_ok=True)
    padded = np.repeat(centroids[:1], 16, axis=0)
    padded[: len(centroids)] = centroids

    with (output_dir / "points.bin").open("wb") as file:
        file.write(struct.pack("<I", len(points)))
        file.write(points.tobytes())

    with (output_dir / "cent.bin").open("wb") as file:
        # The current bare-metal app requires exactly 16 centroid slots.
        file.write(bytes([16]))
        file.write(padded.tobytes())

    print(f"Wrote {len(points):,} vectors to {output_dir / 'points.bin'}")
    print(f"Wrote {len(centroids)} active centroids to {output_dir / 'cent.bin'}")


def build_customer_assets(csv_path: Path, output_dir: Path) -> None:
    import pandas as pd

    frame = pd.read_csv(csv_path)
    features = ["BALANCE", "PURCHASES", "CREDIT_LIMIT"]
    frame[features] = frame[features].fillna(frame[features].median())
    raw = frame[features].to_numpy(dtype=np.float64)
    scaled = ((raw - raw.min(axis=0)) / (raw.max(axis=0) - raw.min(axis=0)) * 255.0).astype(np.uint8)
    centroids = scaled[:4]
    write_assets(scaled, centroids, output_dir)


def build_image_assets(image_path: Path, output_dir: Path) -> None:
    image = Image.open(image_path).convert("RGB")
    pixels = np.asarray(image, dtype=np.uint8).reshape(-1, 3)
    rng = np.random.default_rng(0)
    centroids = pixels[rng.choice(len(pixels), 16, replace=False)]
    write_assets(pixels, centroids, output_dir)
    (output_dir / "image_shape.txt").write_text(
        f"{image.height} {image.width}\n", encoding="ascii"
    )
    print(f"Image shape saved to {output_dir / 'image_shape.txt'}")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--demo", choices=("customer", "image"), required=True)
    parser.add_argument("--input", type=Path, required=True)
    parser.add_argument("--output", type=Path, default=Path("baremetal/sdcard"))
    args = parser.parse_args()

    if args.demo == "customer":
        build_customer_assets(args.input, args.output)
    else:
        build_image_assets(args.input, args.output)


if __name__ == "__main__":
    main()
