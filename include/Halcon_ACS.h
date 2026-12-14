// Halcon_Motion — ACS SPiiPlus 模块算子声明
// 句柄 TAG 从公司共用池领号（登记于 Halcon_SoftwarePackage/README.md「句柄 TAG 分配表」）
#ifndef HALCON_ACS_H
#define HALCON_ACS_H

#include "Halcon.h"

#if defined(_WIN32) || defined(_WIN64)
#define EXPORTS_API __declspec(dllexport)
#else
#define EXPORTS_API __attribute__((visibility("default")))
#endif

#define H_AcsController_TAG 0xC0FFEF10
#define H_AcsController_SEM_TYPE "AcsController"

#ifdef __cplusplus
extern "C" {
#endif

EXPORTS_API Herror HAcs_GetLibraryVersion(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_Open(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_Close(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_ToPoint(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_ToPointM(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_WaitMotionEnd(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_Halt(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_HaltM(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_SetVelocity(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_GetVelocity(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_Enable(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_EnableM(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_Disable(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_DisableM(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_DisableAll(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_WaitMotorEnabled(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_GetFPosition(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_GetAxisState(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_GetMotorState(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_GetTimeout(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_SysInfo(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_ReadReal(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_ReadInteger(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_WriteReal(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_RunBuffer(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_StopBuffer(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_WaitProgramEnd(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_FaultClearM(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_RegisterEmergencyStop(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_UnregisterEmergencyStop(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_Command(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_Transaction(Hproc_handle proc_handle);
EXPORTS_API Herror HAcs_GetErrorString(Hproc_handle proc_handle);

#ifdef __cplusplus
}
#endif

#endif // HALCON_ACS_H
