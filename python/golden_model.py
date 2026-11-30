import time
import numpy as np
from PIL import Image

def load_image_pixels(path):
    img = Image.open(path).convert("RGB")
    arr = np.array(img)                      # (H, W, 3)
    pixels = arr.reshape(-1, 3).astype(np.int32)
    return pixels, arr.shape

def kmeans_quantize(pixels, k=16, iters=10, seed=0):
    rng = np.random.default_rng(seed)
    centroids = pixels[rng.choice(len(pixels), k, replace=False)].astype(np.float64)

    for iteration in range(iters):
        diffs = pixels[:, None, :] - centroids[None, :, :]
        dist_sq = (diffs ** 2).sum(axis=2)
        assignments = dist_sq.argmin(axis=1)

        new_centroids = np.array([
            pixels[assignments == c].mean(axis=0) if np.any(assignments == c)
            else centroids[c]
            for c in range(k)
        ])
        if np.allclose(new_centroids, centroids, atol=0.5):
            break
        centroids = new_centroids

    return assignments, centroids.astype(np.uint8)

def rebuild_image(assignments, centroids, shape):
    quantized_pixels = centroids[assignments].reshape(shape).astype(np.uint8)
    return Image.fromarray(quantized_pixels)

if __name__ == "__main__":
    import os, glob
    image_path = "images/sample.png"
    if not os.path.exists(image_path):
        img_files = glob.glob("images/*.[jJ][pP][gG]") + glob.glob("images/*.[pP][nN][gG]") + glob.glob("images/*.[jJ][pP][eE][gG]")
        if img_files:
            image_path = img_files[0]
            print(f"Using image found in images/: {image_path}")
        else:
            raise FileNotFoundError("No image file found in images/ directory.")
    pixels, shape = load_image_pixels(image_path)
    print(f"Loaded image of shape {shape} ({len(pixels)} total pixels)")

    t0 = time.perf_counter()
    assignments, centroids = kmeans_quantize(pixels, k=16, iters=10)
    elapsed_time = time.perf_counter() - t0

    print(f"\n--- Demo 2 & 3 Benchmark ---")
    print(f"Software Baseline Time (Mac CPU): {elapsed_time:.4f} seconds")
    print(f"16-Color Palette:\n{centroids}")

    out_img = rebuild_image(assignments, centroids, shape)
    out_path = "images/sample_quantized_k16_golden.png"
    out_img.save(out_path)
    print(f"Saved quantized image to {out_path}")

    np.save("python/img_assignments.npy", assignments)
    np.save("python/img_centroids.npy", centroids)
