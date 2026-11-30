#include "xaxidma.h"
#include "xil_cache.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "xparameters.h"
#include "xtime_l.h"
#include "ff.h"
#include <stdint.h>

#define KMEANS_BASEADDR 0x40000000U
#define DMA_BASEADDR 0x41E00000U
#define MAX_POINTS 300000U
#define MAX_CLUSTERS 16U
#define VECTOR_BYTES 3U
#define INPUT_WORD_BYTES 4U

#define KMEANS_CTRL 0x00U
#define KMEANS_NUM_POINTS 0x10U
#define KMEANS_C0 0x20U
#define KMEANS_C1 0x30U
#define KMEANS_C2 0x40U

static u32 input_words[MAX_POINTS] __attribute__((aligned(64)));
static u32 output_words[MAX_POINTS] __attribute__((aligned(64)));
static u8 assignments[MAX_POINTS];
static u8 cpu_assignments[MAX_POINTS];
static u8 centroids[MAX_CLUSTERS][VECTOR_BYTES];
static u8 padded_centroids[MAX_CLUSTERS][VECTOR_BYTES];
static XAxiDma dma;
static FATFS fatfs;

static u32 read_u32_le(const u8 *bytes) {
    return ((u32)bytes[0]) | ((u32)bytes[1] << 8) |
           ((u32)bytes[2] << 16) | ((u32)bytes[3] << 24);
}

static int read_points(FIL *file, u32 *point_count) {
    u8 header[4];
    u8 vector[VECTOR_BYTES];
    UINT bytes_read;

    if (f_read(file, header, sizeof(header), &bytes_read) != FR_OK || bytes_read != sizeof(header)) {
        return XST_FAILURE;
    }

    *point_count = read_u32_le(header);
    if (*point_count == 0U || *point_count > MAX_POINTS) {
        return XST_INVALID_PARAM;
    }

    for (u32 index = 0; index < *point_count; ++index) {
        if (f_read(file, vector, sizeof(vector), &bytes_read) != FR_OK || bytes_read != sizeof(vector)) {
            return XST_FAILURE;
        }
        input_words[index] = (u32)vector[0] |
                             ((u32)vector[1] << 8) |
                             ((u32)vector[2] << 16);
    }

    return XST_SUCCESS;
}

static int read_centroids(FIL *file, u32 *cluster_count) {
    u8 header[1];
    UINT bytes_read;

    if (f_read(file, header, sizeof(header), &bytes_read) != FR_OK || bytes_read != sizeof(header)) {
        return XST_FAILURE;
    }

    *cluster_count = header[0];
    if (*cluster_count == 0U || *cluster_count > MAX_CLUSTERS) {
        return XST_INVALID_PARAM;
    }

    for (u32 index = 0; index < MAX_CLUSTERS; ++index) {
        if (f_read(file, padded_centroids[index], VECTOR_BYTES, &bytes_read) != FR_OK || bytes_read != VECTOR_BYTES) {
            return XST_FAILURE;
        }
    }

    for (u32 index = 0; index < MAX_CLUSTERS; ++index) {
        centroids[index][0] = padded_centroids[index][0];
        centroids[index][1] = padded_centroids[index][1];
        centroids[index][2] = padded_centroids[index][2];
    }

    return XST_SUCCESS;
}

static void configure_accelerator(u32 point_count) {
    for (u32 word = 0; word < 4U; ++word) {
        u32 c0 = (u32)padded_centroids[word * 4U][0] |
                 ((u32)padded_centroids[word * 4U + 1U][0] << 8) |
                 ((u32)padded_centroids[word * 4U + 2U][0] << 16) |
                 ((u32)padded_centroids[word * 4U + 3U][0] << 24);
        u32 c1 = (u32)padded_centroids[word * 4U][1] |
                 ((u32)padded_centroids[word * 4U + 1U][1] << 8) |
                 ((u32)padded_centroids[word * 4U + 2U][1] << 16) |
                 ((u32)padded_centroids[word * 4U + 3U][1] << 24);
        u32 c2 = (u32)padded_centroids[word * 4U][2] |
                 ((u32)padded_centroids[word * 4U + 1U][2] << 8) |
                 ((u32)padded_centroids[word * 4U + 2U][2] << 16) |
                 ((u32)padded_centroids[word * 4U + 3U][2] << 24);
        Xil_Out32(KMEANS_BASEADDR + KMEANS_C0 + word * 4U, c0);
        Xil_Out32(KMEANS_BASEADDR + KMEANS_C1 + word * 4U, c1);
        Xil_Out32(KMEANS_BASEADDR + KMEANS_C2 + word * 4U, c2);
    }
    Xil_Out32(KMEANS_BASEADDR + KMEANS_NUM_POINTS, point_count);
}

static u32 squared_distance(u32 point, u32 cluster) {
    int diff0 = (int)(point & 0xffU) - (int)centroids[cluster][0];
    int diff1 = (int)((point >> 8) & 0xffU) - (int)centroids[cluster][1];
    int diff2 = (int)((point >> 16) & 0xffU) - (int)centroids[cluster][2];
    return (u32)(diff0 * diff0 + diff1 * diff1 + diff2 * diff2);
}

static void run_cpu_reference(u32 point_count, u32 cluster_count) {
    for (u32 point = 0; point < point_count; ++point) {
        u32 best_cluster = 0U;
        u32 best_distance = 0xffffffffU;
        for (u32 cluster = 0; cluster < cluster_count; ++cluster) {
            u32 distance = squared_distance(input_words[point], cluster);
            if (distance < best_distance) {
                best_distance = distance;
                best_cluster = cluster;
            }
        }
        cpu_assignments[point] = (u8)best_cluster;
    }
}

static int run_fpga(u32 point_count, u32 *elapsed_us) {
    XAxiDma_Config *config = XAxiDma_LookupConfigBaseAddr(DMA_BASEADDR);
    XTime start;
    XTime end;
    int status;

    if (config == NULL) {
        return XST_FAILURE;
    }
    status = XAxiDma_CfgInitialize(&dma, config);
    if (status != XST_SUCCESS) {
        return status;
    }
    if (XAxiDma_HasSg(&dma)) {
        return XST_FAILURE;
    }

    XAxiDma_IntrDisable(&dma, XAXIDMA_IRQ_ALL_MASK, XAXIDMA_DMA_TO_DEVICE);
    XAxiDma_IntrDisable(&dma, XAXIDMA_IRQ_ALL_MASK, XAXIDMA_DEVICE_TO_DMA);
    configure_accelerator(point_count);

    Xil_DCacheFlushRange((UINTPTR)input_words, point_count * INPUT_WORD_BYTES);
    Xil_DCacheInvalidateRange((UINTPTR)output_words, point_count * INPUT_WORD_BYTES);

    XTime_GetTime(&start);
    status = XAxiDma_SimpleTransfer(&dma, (UINTPTR)output_words,
                                    point_count * INPUT_WORD_BYTES,
                                    XAXIDMA_DEVICE_TO_DMA);
    if (status != XST_SUCCESS) {
        return status;
    }
    status = XAxiDma_SimpleTransfer(&dma, (UINTPTR)input_words,
                                    point_count * INPUT_WORD_BYTES,
                                    XAXIDMA_DMA_TO_DEVICE);
    if (status != XST_SUCCESS) {
        return status;
    }
    Xil_Out32(KMEANS_BASEADDR + KMEANS_CTRL, 0x01U);

    while (XAxiDma_Busy(&dma, XAXIDMA_DMA_TO_DEVICE)) {
    }
    while (XAxiDma_Busy(&dma, XAXIDMA_DEVICE_TO_DMA)) {
    }
    XTime_GetTime(&end);

    Xil_DCacheInvalidateRange((UINTPTR)output_words, point_count * INPUT_WORD_BYTES);
    *elapsed_us = (u32)(((end - start) * 1000000ULL) / COUNTS_PER_SECOND);
    for (u32 index = 0; index < point_count; ++index) {
        assignments[index] = (u8)(output_words[index] & 0xffU);
    }
    return XST_SUCCESS;
}

static int write_assignments(u32 point_count) {
    FIL file;
    UINT bytes_written;
    u8 header[4] = {
        (u8)(point_count & 0xffU),
        (u8)((point_count >> 8) & 0xffU),
        (u8)((point_count >> 16) & 0xffU),
        (u8)((point_count >> 24) & 0xffU)
    };
    FRESULT result = f_open(&file, "0:/assignments.bin", FA_CREATE_ALWAYS | FA_WRITE);
    if (result != FR_OK) {
        return result;
    }
    result = f_write(&file, header, sizeof(header), &bytes_written);
    if (result == FR_OK) {
        result = f_write(&file, assignments, point_count, &bytes_written);
    }
    f_close(&file);
    return result;
}

static int write_quantized_points(u32 point_count) {
    FIL file;
    UINT bytes_written;
    u8 header[4] = {
        (u8)(point_count & 0xffU),
        (u8)((point_count >> 8) & 0xffU),
        (u8)((point_count >> 16) & 0xffU),
        (u8)((point_count >> 24) & 0xffU)
    };
    FRESULT result = f_open(&file, "0:/quantized.bin", FA_CREATE_ALWAYS | FA_WRITE);
    if (result != FR_OK) {
        return result;
    }
    result = f_write(&file, header, sizeof(header), &bytes_written);
    for (u32 index = 0; result == FR_OK && index < point_count; ++index) {
        result = f_write(&file, centroids[assignments[index]], VECTOR_BYTES, &bytes_written);
    }
    f_close(&file);
    return result;
}

static u32 count_mismatches(u32 point_count) {
    u32 mismatches = 0U;
    for (u32 index = 0; index < point_count; ++index) {
        if (cpu_assignments[index] != assignments[index]) {
            ++mismatches;
        }
    }
    return mismatches;
}

int main(void) {
    FIL points_file;
    FIL centroids_file;
    u32 point_count;
    u32 cluster_count;
    u32 fpga_time_us;
    XTime cpu_start;
    XTime cpu_end;
    u32 cpu_time_us;
    int status;

    xil_printf("\r\nZybo Z7-10 bare-metal K-Means accelerator\r\n");
    status = f_mount(&fatfs, "0:/", 1);
    if (status != FR_OK) {
        xil_printf("SD mount failed: %d\r\n", status);
        return XST_FAILURE;
    }

    status = f_open(&points_file, "0:/points.bin", FA_READ);
    if (status != FR_OK) {
        xil_printf("points.bin open failed: %d\r\n", status);
        return XST_FAILURE;
    }
    status = read_points(&points_file, &point_count);
    f_close(&points_file);
    if (status != XST_SUCCESS) {
        xil_printf("points.bin read failed: %d\r\n", status);
        return status;
    }

    status = f_open(&centroids_file, "0:/centroids.bin", FA_READ);
    if (status != FR_OK) {
        xil_printf("centroids.bin open failed: %d\r\n", status);
        return XST_FAILURE;
    }
    status = read_centroids(&centroids_file, &cluster_count);
    f_close(&centroids_file);
    if (status != XST_SUCCESS) {
        xil_printf("centroids.bin read failed: %d\r\n", status);
        return status;
    }

    XTime_GetTime(&cpu_start);
    run_cpu_reference(point_count, cluster_count);
    XTime_GetTime(&cpu_end);
    cpu_time_us = (u32)(((cpu_end - cpu_start) * 1000000ULL) / COUNTS_PER_SECOND);

    status = run_fpga(point_count, &fpga_time_us);
    if (status != XST_SUCCESS) {
        xil_printf("FPGA DMA run failed: %d\r\n", status);
        return status;
    }

    status = write_assignments(point_count);
    if (status != FR_OK) {
        xil_printf("assignments.bin write failed: %d\r\n", status);
        return status;
    }
    status = write_quantized_points(point_count);
    if (status != FR_OK) {
        xil_printf("quantized.bin write failed: %d\r\n", status);
        return status;
    }

    xil_printf("Points: %u, clusters: %u\r\n", point_count, cluster_count);
    xil_printf("Assignment mismatches: %u\r\n", count_mismatches(point_count));
    xil_printf("CPU time: %u us\r\n", cpu_time_us);
    xil_printf("FPGA DMA time: %u us\r\n", fpga_time_us);
    if (fpga_time_us != 0U) {
        xil_printf("Speedup: %u.%ux\r\n", (cpu_time_us * 10U) / fpga_time_us,
                   ((cpu_time_us * 100U) / fpga_time_us) % 10U);
    }
    xil_printf("Saved assignments.bin and quantized.bin\r\n");
    return XST_SUCCESS;
}
