# Zybo Z7-10 Bare-Metal SD Deployment

This flow replaces the PYNQ/Jupyter runtime with a small standalone Vitis application. The 4 GB FAT32 card only needs `BOOT.BIN`, `points.bin`, and `cent.bin`.

## 1. Export hardware

From the Vivado Tcl Shell at `C:/KMeans_Project`:

```powershell
C:\AMDDesignTools\2026.1\Vivado\bin\vivado.bat -mode batch -source docs\export_xsa.tcl
```

This produces `export/system_wrapper.xsa` with the Zybo bitstream included.

## 2. Create the Vitis application

In Vitis 2026.1:

1. Create a platform from `export/system_wrapper.xsa`.
2. Select processor `ps7_cortexa9_0`.
3. Select the standalone domain.
4. Create an application project named `kmeans_app`.
5. Add `baremetal/kmeans_app/src/main.c` as the application source.
6. Enable the `axidma` and `xilffs` libraries in the platform/BSP.
7. Build the platform and application.

The generated application must provide `zynq_fsbl.elf` and `kmeans_app.elf`.

## 3. Prepare compact SD assets

Customer demo:

```powershell
python python\prepare_baremetal_assets.py --demo customer --input "data\CC GENERAL.csv" --output baremetal\sdcard
```

Image demo:

```powershell
python python\prepare_baremetal_assets.py --demo image --input images\sample.png --output baremetal\sdcard
```

The asset format is:

- `points.bin`: 4-byte little-endian vector count, followed by 3 bytes per vector.
- `cent.bin`: one-byte count `16`, followed by 16 padded RGB/feature centroids. The short 8.3 name is required when FatFs long-file-name support is disabled.

## 4. Create BOOT.BIN

Copy these files into one packaging directory:

```text
baremetal/boot.bif
zynq_fsbl.elf
system_wrapper.bit
kmeans_app.elf
```

Edit `baremetal/boot.bif` paths if needed, then run:

```powershell
C:\AMDDesignTools\2026.1\Vitis\bin\bootgen.bat -arch zynq -image baremetal\boot.bif -w -o i baremetal\sdcard\BOOT.BIN
```

Copy `points.bin`, `centroids.bin`, and `BOOT.BIN` to the root of a FAT32 SD card.

## 5. Run on Zybo

1. Set the Zybo boot mode to SD.
2. Connect USB-UART at 115200 baud, 8-N-1.
3. Insert the SD card and power on.
4. The application prints CPU time, FPGA DMA time, and speedup.
5. It writes `assign.bin` and `quant.bin` to the SD card.

For an image demo, copy `quant.bin` back to the laptop and rebuild the image using the original image dimensions:

```powershell
python python\reconstruct_baremetal_image.py --input baremetal\sdcard\quant.bin --width 512 --height 512 --output baremetal_quantized.png
```

The current application uses the generated hardware map:

```text
kmeans_accel_0 control base: 0x40000000
axi_dma_0 base:              0x41E00000
```
