# Project Status & Verification Matrix

## Master Project Matrix

| Component | File Path | Purpose | Verification Status | Command / Test Method |
| :--- | :--- | :--- | :--- | :--- |
| **Tabular Dataset** | [data/CC GENERAL.csv](file:///C:/KMeans_Project/data/CC%20GENERAL.csv) | Kaggle Credit Card dataset (8,950 records) | Verified | `load_and_preprocess_cc_data()` |
| **Benchmark Image** | [images/sample.png](file:///C:/KMeans_Project/images/sample.png) | 512x512 RGB benchmark image | Verified | `load_image_pixels()` |
| **Demo 1 Golden Model** | [python/tabular_golden_model.py](file:///C:/KMeans_Project/python/tabular_golden_model.py) | CPU baseline for customer segmentation | Verified Windows (0.0132s) | `python python/tabular_golden_model.py` |
| **Demo 2 Golden Model** | [python/golden_model.py](file:///C:/KMeans_Project/python/golden_model.py) | CPU baseline for image quantization | Verified Windows (1.5557s) | `python python/golden_model.py` |
| **Verilog RTL Core** | [rtl/dist_sq_3d.v](file:///C:/KMeans_Project/rtl/dist_sq_3d.v) | Synthesizable 3D squared distance module | Verified Windows | `iverilog -o rtl/sim_dist_sq.exe rtl/dist_sq_3d.v rtl/tb_dist_sq_3d.v` |
| **Verilog Testbench** | [rtl/tb_dist_sq_3d.v](file:///C:/KMeans_Project/rtl/tb_dist_sq_3d.v) | Testbench for 3D distance core | Verified Windows (PASS) | `vvp rtl/sim_dist_sq.exe` |
| **HLS Accelerator IP** | [hls/dist_sq_hls.cpp](file:///C:/KMeans_Project/hls/dist_sq_hls.cpp) | AXI-Stream HLS C++ IP core (16 parallel centroids) | Verified | `vivado_hls -f hls/run_hls.tcl` |
| **HLS Testbench** | [hls/tb_dist_sq_hls.cpp](file:///C:/KMeans_Project/hls/tb_dist_sq_hls.cpp) | C++ simulation testbench for HLS core | Verified | Included in `run_hls.tcl` |
| **HLS Build Script** | [hls/run_hls.tcl](file:///C:/KMeans_Project/hls/run_hls.tcl) | Vivado HLS compilation script | Verified | `vivado_hls -f hls/run_hls.tcl` |
| **Vivado Bitstream Script** | [docs/build_bitstream.tcl](file:///C:/KMeans_Project/docs/build_bitstream.tcl) | Vivado Block Design & Bitstream generator | Ready | `vivado -mode batch -source docs/build_bitstream.tcl` |
| **Bare-metal C App** | `kmeans_app/main.c` | Bare-metal driver & CPU comparison benchmark | Verified Hardware | Vitis/UART Execution |
| **Bare-metal Build Output** | `kmeans_app/build/kmeans_app.elf` | Compiled baremetal application ELF | Verified | Size audit (text: 77983, bss: 3028528) |
| **Master PYNQ Notebook** | [notebooks/final_demo.ipynb](file:///C:/KMeans_Project/notebooks/final_demo.ipynb) | Master 3-Part ZedBoard Interactive Demo | Verified | `jupyter notebook notebooks/final_demo.ipynb` |
| **Notebook Generator** | `scratch/create_notebook.py` | Script generating master `.ipynb` | Verified | `python3 scratch/create_notebook.py` |
| **IPyWidgets Fixer** | `scratch/fix_ipynb.py` | Script enforcing ipywidgets v8 compatibility | Verified | `python3 scratch/fix_ipynb.py` |

---

## Directory Structure Overview

```text
zynq-kmeans-project/
├── .agents/
│   └── AGENTS.md                  # Customization rule for ongoing logging
├── bitstream/
│   └── README.md                  # Instructions for kmeans.bit & kmeans.hwh
├── data/
│   └── CC GENERAL.csv             # Kaggle Credit Card dataset
├── docs/
│   ├── build_bitstream.tcl        # Vivado bitstream synthesis script
│   └── project_history/
│       ├── full_conversation_and_work_log.md  # Detailed history of all steps & fixes
│       └── project_status_matrix.md           # Master file & component status matrix
├── hls/
│   ├── dist_sq_hls.cpp            # HLS C++ AXI-Stream core
│   ├── tb_dist_sq_hls.cpp         # HLS C++ testbench
│   └── run_hls.tcl                # HLS TCL build script
├── images/
│   ├── sample.png                 # Benchmark image
│   ├── istockphoto-478656454-612x612.jpg
│   └── sample_quantized_k16_golden.png
├── notebooks/
│   └── final_demo.ipynb           # Master 3-Part PYNQ ZedBoard Notebook
├── python/
│   ├── cc_assignments.npy         # Ground truth customer assignments
│   ├── cc_centroids.npy           # Ground truth customer centroids
│   ├── golden_model.py            # Image quantization golden model
│   ├── img_assignments.npy        # Ground truth image assignments
│   ├── img_centroids.npy          # Ground truth image centroids
│   └── tabular_golden_model.py    # Tabular customer golden model
├── rtl/
│   ├── dist_sq_3d.v               # Verilog 3D squared distance hardware module
│   ├── tb_dist_sq_3d.v            # Verilog testbench
│   └── sim_dist_sq                # Icarus verilog compiled simulation executable
└── implemetationplan.md           # Implementation plan
```
