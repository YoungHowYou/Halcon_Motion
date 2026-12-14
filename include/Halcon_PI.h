// Halcon_Motion — PI GCS2 模块算子声明
// 句柄 TAG 从公司共用池领号（登记于 Halcon_SoftwarePackage/README.md「句柄 TAG 分配表」）
#ifndef HALCON_PI_H
#define HALCON_PI_H

#include "Halcon.h"

#if defined(_WIN32) || defined(_WIN64)
#define EXPORTS_API __declspec(dllexport)
#else
#define EXPORTS_API __attribute__((visibility("default")))
#endif

#define H_PiController_TAG 0xC0FFEF11
#define H_PiController_SEM_TYPE "PiController"

#ifdef __cplusplus
extern "C" {
#endif

EXPORTS_API Herror HPi_EnumerateUsb(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_OpenUsb(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Close(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_OpenRs232(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_OpenTcp(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_IsConnected(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Svo(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Mov(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Mvr(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Goh(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Hlt(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Fnl(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Fpl(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Frf(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_QFrf(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_IsControllerReady(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_Vel(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_QVel(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_IsMoving(Hproc_handle proc_handle);
EXPORTS_API Herror HPi_QPos(Hproc_handle proc_handle);

#ifdef __cplusplus
}
#endif

#endif // HALCON_PI_H
