// Halcon_Motion — CH 包装层
// DEF 物理名 CHAcs_*/CHPi_* → supply 实现 HAcs_*/HPi_*（三层命名一一对应）
#include "Halcon_ACS.h"
#include "Halcon_PI.h"
#include "Halcon_Kinesis.h"

Herror CHAcs_GetLibraryVersion(Hproc_handle proc_handle)
{
    return HAcs_GetLibraryVersion(proc_handle);
}

Herror CHAcs_Open(Hproc_handle proc_handle)
{
    return HAcs_Open(proc_handle);
}

Herror CHAcs_Close(Hproc_handle proc_handle)
{
    return HAcs_Close(proc_handle);
}

Herror CHAcs_ToPoint(Hproc_handle proc_handle)
{
    return HAcs_ToPoint(proc_handle);
}

Herror CHAcs_ToPointM(Hproc_handle proc_handle)
{
    return HAcs_ToPointM(proc_handle);
}

Herror CHAcs_WaitMotionEnd(Hproc_handle proc_handle)
{
    return HAcs_WaitMotionEnd(proc_handle);
}

Herror CHAcs_Halt(Hproc_handle proc_handle)
{
    return HAcs_Halt(proc_handle);
}

Herror CHAcs_HaltM(Hproc_handle proc_handle)
{
    return HAcs_HaltM(proc_handle);
}

Herror CHAcs_SetVelocity(Hproc_handle proc_handle)
{
    return HAcs_SetVelocity(proc_handle);
}

Herror CHAcs_GetVelocity(Hproc_handle proc_handle)
{
    return HAcs_GetVelocity(proc_handle);
}

Herror CHAcs_Enable(Hproc_handle proc_handle)
{
    return HAcs_Enable(proc_handle);
}

Herror CHAcs_EnableM(Hproc_handle proc_handle)
{
    return HAcs_EnableM(proc_handle);
}

Herror CHAcs_Disable(Hproc_handle proc_handle)
{
    return HAcs_Disable(proc_handle);
}

Herror CHAcs_DisableM(Hproc_handle proc_handle)
{
    return HAcs_DisableM(proc_handle);
}

Herror CHAcs_DisableAll(Hproc_handle proc_handle)
{
    return HAcs_DisableAll(proc_handle);
}

Herror CHAcs_WaitMotorEnabled(Hproc_handle proc_handle)
{
    return HAcs_WaitMotorEnabled(proc_handle);
}

Herror CHAcs_GetFPosition(Hproc_handle proc_handle)
{
    return HAcs_GetFPosition(proc_handle);
}

Herror CHAcs_GetAxisState(Hproc_handle proc_handle)
{
    return HAcs_GetAxisState(proc_handle);
}

Herror CHAcs_GetMotorState(Hproc_handle proc_handle)
{
    return HAcs_GetMotorState(proc_handle);
}

Herror CHAcs_GetTimeout(Hproc_handle proc_handle)
{
    return HAcs_GetTimeout(proc_handle);
}

Herror CHAcs_SysInfo(Hproc_handle proc_handle)
{
    return HAcs_SysInfo(proc_handle);
}

Herror CHAcs_ReadReal(Hproc_handle proc_handle)
{
    return HAcs_ReadReal(proc_handle);
}

Herror CHAcs_ReadInteger(Hproc_handle proc_handle)
{
    return HAcs_ReadInteger(proc_handle);
}

Herror CHAcs_WriteReal(Hproc_handle proc_handle)
{
    return HAcs_WriteReal(proc_handle);
}

Herror CHAcs_RunBuffer(Hproc_handle proc_handle)
{
    return HAcs_RunBuffer(proc_handle);
}

Herror CHAcs_StopBuffer(Hproc_handle proc_handle)
{
    return HAcs_StopBuffer(proc_handle);
}

Herror CHAcs_WaitProgramEnd(Hproc_handle proc_handle)
{
    return HAcs_WaitProgramEnd(proc_handle);
}

Herror CHAcs_FaultClearM(Hproc_handle proc_handle)
{
    return HAcs_FaultClearM(proc_handle);
}

Herror CHAcs_RegisterEmergencyStop(Hproc_handle proc_handle)
{
    return HAcs_RegisterEmergencyStop(proc_handle);
}

Herror CHAcs_UnregisterEmergencyStop(Hproc_handle proc_handle)
{
    return HAcs_UnregisterEmergencyStop(proc_handle);
}

Herror CHAcs_Command(Hproc_handle proc_handle)
{
    return HAcs_Command(proc_handle);
}

Herror CHAcs_Transaction(Hproc_handle proc_handle)
{
    return HAcs_Transaction(proc_handle);
}

Herror CHAcs_GetErrorString(Hproc_handle proc_handle)
{
    return HAcs_GetErrorString(proc_handle);
}

Herror CHPi_EnumerateUsb(Hproc_handle proc_handle)
{
    return HPi_EnumerateUsb(proc_handle);
}

Herror CHPi_OpenUsb(Hproc_handle proc_handle)
{
    return HPi_OpenUsb(proc_handle);
}

Herror CHPi_Close(Hproc_handle proc_handle)
{
    return HPi_Close(proc_handle);
}

Herror CHPi_OpenRs232(Hproc_handle proc_handle)
{
    return HPi_OpenRs232(proc_handle);
}

Herror CHPi_OpenTcp(Hproc_handle proc_handle)
{
    return HPi_OpenTcp(proc_handle);
}

Herror CHPi_IsConnected(Hproc_handle proc_handle)
{
    return HPi_IsConnected(proc_handle);
}

Herror CHPi_Svo(Hproc_handle proc_handle)
{
    return HPi_Svo(proc_handle);
}

Herror CHPi_Mov(Hproc_handle proc_handle)
{
    return HPi_Mov(proc_handle);
}

Herror CHPi_Mvr(Hproc_handle proc_handle)
{
    return HPi_Mvr(proc_handle);
}

Herror CHPi_Goh(Hproc_handle proc_handle)
{
    return HPi_Goh(proc_handle);
}

Herror CHPi_Hlt(Hproc_handle proc_handle)
{
    return HPi_Hlt(proc_handle);
}

Herror CHPi_Fnl(Hproc_handle proc_handle)
{
    return HPi_Fnl(proc_handle);
}

Herror CHPi_Fpl(Hproc_handle proc_handle)
{
    return HPi_Fpl(proc_handle);
}

Herror CHPi_Frf(Hproc_handle proc_handle)
{
    return HPi_Frf(proc_handle);
}

Herror CHPi_QFrf(Hproc_handle proc_handle)
{
    return HPi_QFrf(proc_handle);
}

Herror CHPi_IsControllerReady(Hproc_handle proc_handle)
{
    return HPi_IsControllerReady(proc_handle);
}

Herror CHPi_Vel(Hproc_handle proc_handle)
{
    return HPi_Vel(proc_handle);
}

Herror CHPi_QVel(Hproc_handle proc_handle)
{
    return HPi_QVel(proc_handle);
}

Herror CHPi_IsMoving(Hproc_handle proc_handle)
{
    return HPi_IsMoving(proc_handle);
}

Herror CHPi_QPos(Hproc_handle proc_handle)
{
    return HPi_QPos(proc_handle);
}

Herror CHKinesis_SetSimulations(Hproc_handle proc_handle)
{
    return HKinesis_SetSimulations(proc_handle);
}

Herror CHKinesis_EnumerateDevices(Hproc_handle proc_handle)
{
    return HKinesis_EnumerateDevices(proc_handle);
}

Herror CHKinesis_GetDeviceInfo(Hproc_handle proc_handle)
{
    return HKinesis_GetDeviceInfo(proc_handle);
}

Herror CHKinesis_Open(Hproc_handle proc_handle)
{
    return HKinesis_Open(proc_handle);
}

Herror CHKinesis_Close(Hproc_handle proc_handle)
{
    return HKinesis_Close(proc_handle);
}

Herror CHKinesis_CheckConnection(Hproc_handle proc_handle)
{
    return HKinesis_CheckConnection(proc_handle);
}

Herror CHKinesis_GetHardwareInfo(Hproc_handle proc_handle)
{
    return HKinesis_GetHardwareInfo(proc_handle);
}

Herror CHKinesis_StartPolling(Hproc_handle proc_handle)
{
    return HKinesis_StartPolling(proc_handle);
}

Herror CHKinesis_StopPolling(Hproc_handle proc_handle)
{
    return HKinesis_StopPolling(proc_handle);
}

Herror CHKinesis_EnableChannel(Hproc_handle proc_handle)
{
    return HKinesis_EnableChannel(proc_handle);
}

Herror CHKinesis_Home(Hproc_handle proc_handle)
{
    return HKinesis_Home(proc_handle);
}

Herror CHKinesis_SetVelParams(Hproc_handle proc_handle)
{
    return HKinesis_SetVelParams(proc_handle);
}

Herror CHKinesis_GetVelParams(Hproc_handle proc_handle)
{
    return HKinesis_GetVelParams(proc_handle);
}

Herror CHKinesis_MoveToPosition(Hproc_handle proc_handle)
{
    return HKinesis_MoveToPosition(proc_handle);
}

Herror CHKinesis_MoveRelative(Hproc_handle proc_handle)
{
    return HKinesis_MoveRelative(proc_handle);
}

Herror CHKinesis_Stop(Hproc_handle proc_handle)
{
    return HKinesis_Stop(proc_handle);
}

Herror CHKinesis_GetPosition(Hproc_handle proc_handle)
{
    return HKinesis_GetPosition(proc_handle);
}

Herror CHKinesis_GetStatusBits(Hproc_handle proc_handle)
{
    return HKinesis_GetStatusBits(proc_handle);
}

Herror CHKinesis_GetNextMessage(Hproc_handle proc_handle)
{
    return HKinesis_GetNextMessage(proc_handle);
}

Herror CHKinesis_ClearMessageQueue(Hproc_handle proc_handle)
{
    return HKinesis_ClearMessageQueue(proc_handle);
}
