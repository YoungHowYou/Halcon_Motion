// Halcon_Motion — Thorlabs Kinesis（KDC101 直流伺服 CC_* 最小单元）模块算子声明
// 句柄 TAG 从公司共用池领号（登记于 Halcon_SoftwarePackage/README.md「句柄 TAG 分配表」）
#ifndef HALCON_KINESIS_H
#define HALCON_KINESIS_H

#include "Halcon.h"

#if defined(_WIN32) || defined(_WIN64)
#define EXPORTS_API __declspec(dllexport)
#else
#define EXPORTS_API __attribute__((visibility("default")))
#endif

#define H_KinesisController_TAG 0xC0FFEF12
#define H_KinesisController_SEM_TYPE "KinesisController"

#ifdef __cplusplus
extern "C" {
#endif

EXPORTS_API Herror HKinesis_SetSimulations(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_EnumerateDevices(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_GetDeviceInfo(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_Open(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_Close(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_CheckConnection(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_GetHardwareInfo(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_StartPolling(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_StopPolling(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_EnableChannel(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_Home(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_SetVelParams(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_GetVelParams(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_MoveToPosition(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_MoveRelative(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_Stop(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_GetPosition(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_GetStatusBits(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_GetNextMessage(Hproc_handle proc_handle);
EXPORTS_API Herror HKinesis_ClearMessageQueue(Hproc_handle proc_handle);

#ifdef __cplusplus
}
#endif

#endif // HALCON_KINESIS_H
