// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#ifdef SDT
#include "xparameters.h"
#endif
#include "xkmeans_accel.h"

extern XKmeans_accel_Config XKmeans_accel_ConfigTable[];

#ifdef SDT
XKmeans_accel_Config *XKmeans_accel_LookupConfig(UINTPTR BaseAddress) {
	XKmeans_accel_Config *ConfigPtr = NULL;

	int Index;

	for (Index = (u32)0x0; XKmeans_accel_ConfigTable[Index].Name != NULL; Index++) {
		if (!BaseAddress || XKmeans_accel_ConfigTable[Index].Control_BaseAddress == BaseAddress) {
			ConfigPtr = &XKmeans_accel_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XKmeans_accel_Initialize(XKmeans_accel *InstancePtr, UINTPTR BaseAddress) {
	XKmeans_accel_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XKmeans_accel_LookupConfig(BaseAddress);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XKmeans_accel_CfgInitialize(InstancePtr, ConfigPtr);
}
#else
XKmeans_accel_Config *XKmeans_accel_LookupConfig(u16 DeviceId) {
	XKmeans_accel_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XKMEANS_ACCEL_NUM_INSTANCES; Index++) {
		if (XKmeans_accel_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XKmeans_accel_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XKmeans_accel_Initialize(XKmeans_accel *InstancePtr, u16 DeviceId) {
	XKmeans_accel_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XKmeans_accel_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XKmeans_accel_CfgInitialize(InstancePtr, ConfigPtr);
}
#endif

#endif

