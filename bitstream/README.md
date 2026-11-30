# Bitstream Directory for Zybo Z7-10 PYNQ Overlay

This directory stores the synthesized Xilinx Vivado hardware files for the Digilent Zybo Z7-10 FPGA:

1. `kmeans.bit`: The compiled binary hardware bitstream for the Zybo Z7-10 (`xc7z010clg400-1`) Programmable Logic fabric.
2. `kmeans.hwh`: The Hardware Handoff XML file containing memory map addresses for AXI DMA and `kmeans_accel_0` IP core registers.

## How to generate these files:
Run Vivado batch mode using the provided script:
```bash
vivado -mode batch -source docs/build_bitstream.tcl
```
Once generated, `kmeans.bit` and `kmeans.hwh` will be automatically placed in this folder and loaded by `notebooks/final_demo.ipynb` on the Zybo Z7-10.

The project includes the required Zybo board definition under `vivado_board_files/`, so the build does not require a separate global board-file installation.
