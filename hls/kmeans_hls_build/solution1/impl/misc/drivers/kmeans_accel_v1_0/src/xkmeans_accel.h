// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XKMEANS_ACCEL_H
#define XKMEANS_ACCEL_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xkmeans_accel_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
#ifdef SDT
    char *Name;
#else
    u16 DeviceId;
#endif
    u64 Control_BaseAddress;
} XKmeans_accel_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XKmeans_accel;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XKmeans_accel_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XKmeans_accel_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XKmeans_accel_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XKmeans_accel_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
#ifdef SDT
int XKmeans_accel_Initialize(XKmeans_accel *InstancePtr, UINTPTR BaseAddress);
XKmeans_accel_Config* XKmeans_accel_LookupConfig(UINTPTR BaseAddress);
#else
int XKmeans_accel_Initialize(XKmeans_accel *InstancePtr, u16 DeviceId);
XKmeans_accel_Config* XKmeans_accel_LookupConfig(u16 DeviceId);
#endif
int XKmeans_accel_CfgInitialize(XKmeans_accel *InstancePtr, XKmeans_accel_Config *ConfigPtr);
#else
int XKmeans_accel_Initialize(XKmeans_accel *InstancePtr, const char* InstanceName);
int XKmeans_accel_Release(XKmeans_accel *InstancePtr);
#endif

void XKmeans_accel_Start(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_IsDone(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_IsIdle(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_IsReady(XKmeans_accel *InstancePtr);
void XKmeans_accel_EnableAutoRestart(XKmeans_accel *InstancePtr);
void XKmeans_accel_DisableAutoRestart(XKmeans_accel *InstancePtr);

void XKmeans_accel_Set_num_points(XKmeans_accel *InstancePtr, u32 Data);
u32 XKmeans_accel_Get_num_points(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c0_BaseAddress(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c0_HighAddress(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c0_TotalBytes(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c0_BitWidth(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c0_Depth(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Write_centroids_c0_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length);
u32 XKmeans_accel_Read_centroids_c0_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length);
u32 XKmeans_accel_Write_centroids_c0_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length);
u32 XKmeans_accel_Read_centroids_c0_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length);
u32 XKmeans_accel_Get_centroids_c1_BaseAddress(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c1_HighAddress(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c1_TotalBytes(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c1_BitWidth(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c1_Depth(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Write_centroids_c1_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length);
u32 XKmeans_accel_Read_centroids_c1_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length);
u32 XKmeans_accel_Write_centroids_c1_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length);
u32 XKmeans_accel_Read_centroids_c1_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length);
u32 XKmeans_accel_Get_centroids_c2_BaseAddress(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c2_HighAddress(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c2_TotalBytes(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c2_BitWidth(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Get_centroids_c2_Depth(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_Write_centroids_c2_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length);
u32 XKmeans_accel_Read_centroids_c2_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length);
u32 XKmeans_accel_Write_centroids_c2_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length);
u32 XKmeans_accel_Read_centroids_c2_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length);

void XKmeans_accel_InterruptGlobalEnable(XKmeans_accel *InstancePtr);
void XKmeans_accel_InterruptGlobalDisable(XKmeans_accel *InstancePtr);
void XKmeans_accel_InterruptEnable(XKmeans_accel *InstancePtr, u32 Mask);
void XKmeans_accel_InterruptDisable(XKmeans_accel *InstancePtr, u32 Mask);
void XKmeans_accel_InterruptClear(XKmeans_accel *InstancePtr, u32 Mask);
u32 XKmeans_accel_InterruptGetEnabled(XKmeans_accel *InstancePtr);
u32 XKmeans_accel_InterruptGetStatus(XKmeans_accel *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
