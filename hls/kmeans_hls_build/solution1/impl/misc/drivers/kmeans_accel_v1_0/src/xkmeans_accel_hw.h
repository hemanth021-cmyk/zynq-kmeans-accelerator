// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
// control
// 0x00 : Control signals
//        bit 0  - ap_start (Read/Write/COH)
//        bit 1  - ap_done (Read/COR)
//        bit 2  - ap_idle (Read)
//        bit 3  - ap_ready (Read/COR)
//        bit 7  - auto_restart (Read/Write)
//        bit 9  - interrupt (Read)
//        others - reserved
// 0x04 : Global Interrupt Enable Register
//        bit 0  - Global Interrupt Enable (Read/Write)
//        others - reserved
// 0x08 : IP Interrupt Enable Register (Read/Write)
//        bit 0 - enable ap_done interrupt (Read/Write)
//        bit 1 - enable ap_ready interrupt (Read/Write)
//        others - reserved
// 0x0c : IP Interrupt Status Register (Read/TOW)
//        bit 0 - ap_done (Read/TOW)
//        bit 1 - ap_ready (Read/TOW)
//        others - reserved
// 0x10 : Data signal of num_points
//        bit 31~0 - num_points[31:0] (Read/Write)
// 0x14 : reserved
// 0x20 ~
// 0x2f : Memory 'centroids_c0' (16 * 8b)
//        Word n : bit [ 7: 0] - centroids_c0[4n]
//                 bit [15: 8] - centroids_c0[4n+1]
//                 bit [23:16] - centroids_c0[4n+2]
//                 bit [31:24] - centroids_c0[4n+3]
// 0x30 ~
// 0x3f : Memory 'centroids_c1' (16 * 8b)
//        Word n : bit [ 7: 0] - centroids_c1[4n]
//                 bit [15: 8] - centroids_c1[4n+1]
//                 bit [23:16] - centroids_c1[4n+2]
//                 bit [31:24] - centroids_c1[4n+3]
// 0x40 ~
// 0x4f : Memory 'centroids_c2' (16 * 8b)
//        Word n : bit [ 7: 0] - centroids_c2[4n]
//                 bit [15: 8] - centroids_c2[4n+1]
//                 bit [23:16] - centroids_c2[4n+2]
//                 bit [31:24] - centroids_c2[4n+3]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL           0x00
#define XKMEANS_ACCEL_CONTROL_ADDR_GIE               0x04
#define XKMEANS_ACCEL_CONTROL_ADDR_IER               0x08
#define XKMEANS_ACCEL_CONTROL_ADDR_ISR               0x0c
#define XKMEANS_ACCEL_CONTROL_ADDR_NUM_POINTS_DATA   0x10
#define XKMEANS_ACCEL_CONTROL_BITS_NUM_POINTS_DATA   32
#define XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE 0x20
#define XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_HIGH 0x2f
#define XKMEANS_ACCEL_CONTROL_WIDTH_CENTROIDS_C0     8
#define XKMEANS_ACCEL_CONTROL_DEPTH_CENTROIDS_C0     16
#define XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE 0x30
#define XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_HIGH 0x3f
#define XKMEANS_ACCEL_CONTROL_WIDTH_CENTROIDS_C1     8
#define XKMEANS_ACCEL_CONTROL_DEPTH_CENTROIDS_C1     16
#define XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE 0x40
#define XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_HIGH 0x4f
#define XKMEANS_ACCEL_CONTROL_WIDTH_CENTROIDS_C2     8
#define XKMEANS_ACCEL_CONTROL_DEPTH_CENTROIDS_C2     16

