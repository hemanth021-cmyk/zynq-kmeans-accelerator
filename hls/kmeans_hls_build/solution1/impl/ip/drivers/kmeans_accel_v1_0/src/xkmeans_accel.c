// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xkmeans_accel.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XKmeans_accel_CfgInitialize(XKmeans_accel *InstancePtr, XKmeans_accel_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XKmeans_accel_Start(XKmeans_accel *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL) & 0x80;
    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XKmeans_accel_IsDone(XKmeans_accel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XKmeans_accel_IsIdle(XKmeans_accel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XKmeans_accel_IsReady(XKmeans_accel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XKmeans_accel_EnableAutoRestart(XKmeans_accel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XKmeans_accel_DisableAutoRestart(XKmeans_accel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_AP_CTRL, 0);
}

void XKmeans_accel_Set_num_points(XKmeans_accel *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_NUM_POINTS_DATA, Data);
}

u32 XKmeans_accel_Get_num_points(XKmeans_accel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_NUM_POINTS_DATA);
    return Data;
}

u32 XKmeans_accel_Get_centroids_c0_BaseAddress(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE);
}

u32 XKmeans_accel_Get_centroids_c0_HighAddress(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_HIGH);
}

u32 XKmeans_accel_Get_centroids_c0_TotalBytes(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + 1);
}

u32 XKmeans_accel_Get_centroids_c0_BitWidth(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKMEANS_ACCEL_CONTROL_WIDTH_CENTROIDS_C0;
}

u32 XKmeans_accel_Get_centroids_c0_Depth(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKMEANS_ACCEL_CONTROL_DEPTH_CENTROIDS_C0;
}

u32 XKmeans_accel_Write_centroids_c0_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XKmeans_accel_Read_centroids_c0_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + (offset + i)*4);
    }
    return length;
}

u32 XKmeans_accel_Write_centroids_c0_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XKmeans_accel_Read_centroids_c0_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C0_BASE + offset + i);
    }
    return length;
}

u32 XKmeans_accel_Get_centroids_c1_BaseAddress(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE);
}

u32 XKmeans_accel_Get_centroids_c1_HighAddress(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_HIGH);
}

u32 XKmeans_accel_Get_centroids_c1_TotalBytes(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + 1);
}

u32 XKmeans_accel_Get_centroids_c1_BitWidth(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKMEANS_ACCEL_CONTROL_WIDTH_CENTROIDS_C1;
}

u32 XKmeans_accel_Get_centroids_c1_Depth(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKMEANS_ACCEL_CONTROL_DEPTH_CENTROIDS_C1;
}

u32 XKmeans_accel_Write_centroids_c1_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XKmeans_accel_Read_centroids_c1_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + (offset + i)*4);
    }
    return length;
}

u32 XKmeans_accel_Write_centroids_c1_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XKmeans_accel_Read_centroids_c1_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C1_BASE + offset + i);
    }
    return length;
}

u32 XKmeans_accel_Get_centroids_c2_BaseAddress(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE);
}

u32 XKmeans_accel_Get_centroids_c2_HighAddress(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_HIGH);
}

u32 XKmeans_accel_Get_centroids_c2_TotalBytes(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + 1);
}

u32 XKmeans_accel_Get_centroids_c2_BitWidth(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKMEANS_ACCEL_CONTROL_WIDTH_CENTROIDS_C2;
}

u32 XKmeans_accel_Get_centroids_c2_Depth(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKMEANS_ACCEL_CONTROL_DEPTH_CENTROIDS_C2;
}

u32 XKmeans_accel_Write_centroids_c2_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XKmeans_accel_Read_centroids_c2_Words(XKmeans_accel *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + (offset + i)*4);
    }
    return length;
}

u32 XKmeans_accel_Write_centroids_c2_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XKmeans_accel_Read_centroids_c2_Bytes(XKmeans_accel *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_HIGH - XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XKMEANS_ACCEL_CONTROL_ADDR_CENTROIDS_C2_BASE + offset + i);
    }
    return length;
}

void XKmeans_accel_InterruptGlobalEnable(XKmeans_accel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_GIE, 1);
}

void XKmeans_accel_InterruptGlobalDisable(XKmeans_accel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_GIE, 0);
}

void XKmeans_accel_InterruptEnable(XKmeans_accel *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_IER);
    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_IER, Register | Mask);
}

void XKmeans_accel_InterruptDisable(XKmeans_accel *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_IER);
    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_IER, Register & (~Mask));
}

void XKmeans_accel_InterruptClear(XKmeans_accel *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XKmeans_accel_WriteReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_ISR, Mask);
}

u32 XKmeans_accel_InterruptGetEnabled(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_IER);
}

u32 XKmeans_accel_InterruptGetStatus(XKmeans_accel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XKmeans_accel_ReadReg(InstancePtr->Control_BaseAddress, XKMEANS_ACCEL_CONTROL_ADDR_ISR);
}

