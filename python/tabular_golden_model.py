import time
import pandas as pd
import numpy as np

def load_and_preprocess_cc_data(csv_path):
    print("Loading Credit Card dataset...")
    df = pd.read_csv(csv_path)
    
    # 1. Select 3 key customer features
    features = ['BALANCE', 'PURCHASES', 'CREDIT_LIMIT']
    
    # 2. Fill missing values with column median
    df[features] = df[features].fillna(df[features].median())
    
    raw_data = df[features].values.astype(np.float64)
    
    # 3. Normalize values to 0..255 (uint8) to match hardware inputs
    min_vals = raw_data.min(axis=0)
    max_vals = raw_data.max(axis=0)
    scaled_data = ((raw_data - min_vals) / (max_vals - min_vals) * 255.0).astype(np.uint8)
    
    return scaled_data, features

def kmeans_quantize(points, k=4, iters=10, seed=0):
    rng = np.random.default_rng(seed)
    centroids = points[rng.choice(len(points), k, replace=False)].astype(np.float64)

    for _ in range(iters):
        # Assignment step: Squared distance math (matching FPGA hardware)
        diffs = points[:, None, :] - centroids[None, :, :]
        dist_sq = (diffs ** 2).sum(axis=2)
        assignments = dist_sq.argmin(axis=1)

        # Update step: Mean calculation
        new_centroids = np.array([
            points[assignments == c].mean(axis=0) if np.any(assignments == c)
            else centroids[c]
            for c in range(k)
        ])
        if np.allclose(new_centroids, centroids, atol=0.5):
            break
        centroids = new_centroids

    return assignments, centroids.astype(np.uint8)

if __name__ == "__main__":
    csv_path = "data/CC GENERAL.csv"
    points, feature_names = load_and_preprocess_cc_data(csv_path)
    print(f"Dataset ready: {len(points)} customer records across features {feature_names}")

    # Benchmark CPU baseline execution time
    t0 = time.perf_counter()
    assignments, centroids = kmeans_quantize(points, k=4, iters=10)
    elapsed = time.perf_counter() - t0

    print(f"\n--- Demo 1 Benchmark ---")
    print(f"Software Baseline Time (Mac CPU): {elapsed:.4f} seconds for {len(points)} customers")
    print(f"Customer Cluster Centroids (Scaled 0-255):\n{centroids}")

    # Save exact numerical outputs for FPGA hardware verification
    np.save("python/cc_assignments.npy", assignments)
    np.save("python/cc_centroids.npy", centroids)
    print("Saved numerical golden outputs to python/cc_*.npy")
