# Hardware-Accelerated K-Means Clustering on Xilinx Zynq-7000 (Zybo Z7-10 & ZedBoard)

This repository implements an end-to-end FPGA hardware acceleration system for the **assignment stage of K-Means clustering** targeting the Xilinx Zynq-7000 SoC (`xc7z010clg400-1`). It delivers **~192× acceleration** over an ARM Cortex-A9 CPU baseline while achieving **zero assignment mismatches**.

---

## 🚀 Key Highlights & Performance

- **Target Platform**: Digilent Zybo Z7-10 (Xilinx Zynq-7000 `xc7z010clg400-1`), compatible with ZedBoard.
- **Hardware Architecture**:
  - **16-way Parallel Distance Evaluators**: Computes Euclidean squared distance $D_k^2 = \sum_{i=0}^2 (f_i - c_{k,i})^2$ simultaneously for 16 centroids per clock cycle ($II = 1$).
  - **AXI DMA Engine**: High-throughput streaming via dedicated AXI High-Performance ports:
    - `MM2S` (Memory-Mapped to Stream) on `HP0` for input feature vectors.
    - `S2MM` (Stream to Memory-Mapped) on `HP1` for cluster assignments.
  - **AXI-Lite Slave Interface**: Control registers and centroid coordinate configuration at base address `0x40000000`.
- **Clock & Timing**: Operating at **100 MHz** with all constraints met ($WNS = +1.039\text{ ns}$, $WHS = +0.015\text{ ns}$).
- **Measured Hardware Results** (8,950 Customer Vectors):
  - **CPU Baseline Time**: $17,824\ \mu\text{s}$
  - **FPGA DMA Accelerator Time**: $93\ \mu\text{s}$
  - **Speedup**: **$191.6\times$**
  - **Assignment Errors**: $0\text{ mismatches}$

---

## 📊 FPGA Resource Utilization (xc7z010clg400-1)

| Resource | Used | Available | Utilization (%) |
| :--- | :---: | :---: | :---: |
| **LUTs (Slice Logic)** | 4,128 | 17,600 | **23.45%** |
| **Slice Registers (FFs)** | 5,219 | 35,200 | **14.83%** |
| **DSP48E1 Blocks** | 48 | 80 | **60.00%** |
| **Block RAM Tiles** | 2 | 60 | **3.33%** |

---

## 📂 Repository Structure

```text
├── .gitignore                      # Clean git exclusion rules for build caches
├── bitstream/
│   ├── kmeans.bit                  # Compiled FPGA bitstream
│   ├── kmeans.hwh                  # Hardware handoff description (XML/memory map)
│   └── README.md                   # Bitstream deployment instructions
├── baremetal/
│   └── sdcard/                     # Bootable SD files (BOOT.BIN, points.bin, cent.bin)
├── data/
│   └── CC GENERAL.csv              # Customer credit dataset for clustering
├── docs/
│   ├── build_bitstream.tcl         # Vivado block design & synthesis automation script
│   └── project_history/            # Trajectory & documentation logs
├── hls/
│   ├── dist_sq_hls.cpp             # Synthesizable Vitis HLS C++ kernel (II=1)
│   ├── tb_dist_sq_hls.cpp          # HLS simulation testbench
│   └── run_hls.tcl                 # Vitis HLS compilation script
├── images/                         # Input and quantized color palette benchmark images
├── kmeans_app/
│   └── main.c                      # Standalone bare-metal Cortex-A9 application driver
├── notebooks/
│   └── final_demo.ipynb            # Interactive 3-Part PYNQ Jupyter notebook suite
├── python/
│   ├── golden_model.py             # CPU reference verification script for images
│   └── tabular_golden_model.py     # CPU reference verification script for tabular data
└── rtl/
    ├── dist_sq_3d.v                # Synthesizable Verilog RTL distance core
    └── tb_dist_sq_3d.v             # Icarus Verilog testbench
```

---

## 🛠️ Data & Processing Flow

```mermaid
flowchart TD
    SD["FAT32 SD Card: points.bin & cent.bin"] --> ARM["ARM Cortex-A9 Bare-Metal Driver"]
    ARM --> DDR["DDR3 Memory: Packed Input Buffers"]
    DDR --> MM2S["AXI DMA (MM2S on HP0)"]
    MM2S --> HLS["HLS Core: 16 Parallel Centroid Engines"]
    HLS --> S2MM["AXI DMA (S2MM on HP1)"]
    S2MM --> DDR
    DDR --> ARM
    ARM --> OUT["SD Card: assign.bin & quant.bin"]
    ARM <--> UART["UART Console (115200 baud)"]
```

---

## 💻 How to Build & Run

### 1. High-Level Synthesis (HLS)
```bash
vivado_hls -f hls/run_hls.tcl
```

### 2. Vivado Bitstream Generation
```bash
vivado -mode batch -source docs/build_bitstream.tcl
```

### 3. Bare-Metal Application (Vitis)
1. Launch Vitis 2026.1 and open the workspace.
2. Build the application using `kmeans_app/main.c`.
3. Format an SD card (FAT32) and copy `BOOT.BIN`, `points.bin`, and `cent.bin` to the root directory.
4. Insert into the Zybo Z7-10 or ZedBoard, set boot mode to SD, and open a serial terminal at `115200` baud.

---

## 📜 License
This project is released under the [MIT License](LICENSE).
