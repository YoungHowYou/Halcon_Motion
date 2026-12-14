// Halcon_Motion — Thorlabs Kinesis（KDC101 直流伺服 ISC_* 最小单元）supply 层
// 薄封装 1:1 映射厂商 C API（Thorlabs.MotionControl.IntegratedStepperMotors.h），不发明新语义
#include "Halcon.h"
#include "Halcon_Kinesis.h"
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif
#include "Thorlabs.MotionControl.IntegratedStepperMotors.h"
#include <cstring>
#include <cstdio>
#include <exception>
#include <vector>

#define MOTION_ERR_BASE 31000          /* 厂商调用失败 */
#define MOTION_ERR_CLOSED (MOTION_ERR_BASE + 4) /* 句柄已关闭 */

extern "C" {

typedef struct
{
    char SerialNo[16]; /* 设备序列号（ISC_Open/ISC_Close 等均以序列号字符串寻址） */
} KinesisHUserHandleData;

static Herror KinesisHUserHandleDestructor(Hproc_handle ph, KinesisHUserHandleData *data)
{
    if (data->SerialNo[0] != '\0')
    {
        ISC_StopPolling(data->SerialNo);
        ISC_Close(data->SerialNo);
        data->SerialNo[0] = '\0';
    }
    return HFree(ph, data);
}

static const HHandleInfo KinesisHandleTypeUser = HANDLE_INFO_INITIALIZER_NOSER(
    H_KinesisController_TAG, H_KinesisController_SEM_TYPE, KinesisHUserHandleDestructor, NULL, NULL);
}

static Herror KinesisFail(Hproc_handle proc_handle, short vendorErr, const char *op)
{
    char buf[512] = {0};
    std::snprintf(buf, sizeof(buf), "%s failed (Kinesis error %d)", op, (int)vendorErr);
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE, buf);
    return MOTION_ERR_BASE;
}

#define MOTION_CATCH(opname)                                                   \
catch (const std::exception &e)                                                \
{                                                                              \
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 1, e.what());   \
    return MOTION_ERR_BASE + 1;                                                \
}                                                                              \
catch (...)                                                                    \
{                                                                              \
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 2,              \
                                opname ": unknown C++ exception");             \
    return MOTION_ERR_BASE + 2;                                                \
}

#define Def_INKinesisObject(pos, pUserData)                                    \
    KinesisHUserHandleData *(pUserData);                                       \
    HGetCElemH1(proc_handle, (pos), &KinesisHandleTypeUser, &(pUserData))

#define Def_OUTKinesisObject(pos, pUserData)                                   \
    KinesisHUserHandleData **(pUserData);                                      \
    HCkP(HAllocOutputHandle(proc_handle, 1, &(pUserData), &KinesisHandleTypeUser)); \
    HCkP(HAlloc(proc_handle, sizeof(KinesisHUserHandleData), (void **)(pUserData)))

static Herror CheckKinesisOpen(Hproc_handle proc_handle, KinesisHUserHandleData *data, const char *op)
{
    if (data->SerialNo[0] == '\0')
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_CLOSED,
                                    const_cast<char *>(op));
        return MOTION_ERR_CLOSED;
    }
    return H_MSG_OK;
}

/* Kinesis_SetSimulations(:: Enable) */
EXPORTS_API Herror HKinesis_SetSimulations(Hproc_handle proc_handle)
try
{
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 1, CONV_CAST, &p, &n);
    if ((int)p[0] != 0)
        TLI_InitializeSimulations();
    else
        TLI_UninitializeSimulations();
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_SetSimulations")

/* Kinesis_EnumerateDevices(:: TypeFilter : Devices) */
EXPORTS_API Herror HKinesis_EnumerateDevices(Hproc_handle proc_handle)
try
{
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 1, CONV_CAST, &p, &n);
    const int typeFilter = (int)p[0];

    short rc = TLI_BuildDeviceList();
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "TLI_BuildDeviceList");

    char buf[4096] = {0};
    if (typeFilter > 0)
        rc = TLI_GetDeviceListByTypeExt(buf, (DWORD)sizeof(buf), typeFilter);
    else
        rc = TLI_GetDeviceListExt(buf, (DWORD)sizeof(buf));
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "TLI_GetDeviceListExt");

    std::vector<char *> items;
    char *start = buf;
    for (char *cur = buf; ; ++cur)
    {
        if (*cur == ',' || *cur == '\0')
        {
            if (cur > start)
            {
                *cur = '\0';
                items.push_back(start);
            }
            if (*cur == '\0')
                break;
            start = cur + 1;
        }
    }

    if (items.empty())
    {
        char *empty = NULL;
        HPutElem(proc_handle, 1, &empty, 0, STRING_PAR);
    }
    else
    {
        HPutElem(proc_handle, 1, items.data(), (INT4_8)items.size(), STRING_PAR);
    }
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_EnumerateDevices")

/* Kinesis_GetDeviceInfo(:: SerialNo : Description, TypeId, MotorType) */
EXPORTS_API Herror HKinesis_GetDeviceInfo(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Hcpar serial;
    HGetSPar(proc_handle, 1, STRING_PAR, &serial, 1);

    TLI_DeviceInfo info;
    std::memset(&info, 0, sizeof(info));
    const short rc = TLI_GetDeviceInfo(serial.par.s, &info);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "TLI_GetDeviceInfo");

    char *msgOut = info.description;
    HPutElem(proc_handle, 1, &msgOut, 1, STRING_PAR);
    INT4_8 typeId = (INT4_8)info.typeID;
    HPutElem(proc_handle, 2, &typeId, 1, LONG_PAR);
    INT4_8 motorType = (INT4_8)info.motorType;
    HPutElem(proc_handle, 3, &motorType, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_GetDeviceInfo")

/* Kinesis_Open(:: SerialNo : KinesisHandle) */
EXPORTS_API Herror HKinesis_Open(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Hcpar serial;
    HGetSPar(proc_handle, 1, STRING_PAR, &serial, 1);
    if (std::strlen(serial.par.s) >= 16)
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE, "SerialNo too long (max 15 chars)");
        return MOTION_ERR_BASE;
    }

    short rc = TLI_BuildDeviceList();
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "TLI_BuildDeviceList");
    rc = ISC_Open(serial.par.s);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_Open");
    /* 对齐 jig InitialMotionSystem：集成步进电机需先加载 Kinesis 中保存的平台参数 */
    if (ISC_LoadSettings(serial.par.s) == FALSE)
    {
        ISC_Close(serial.par.s);
        return KinesisFail(proc_handle, -1, "ISC_LoadSettings");
    }

    Def_OUTKinesisObject(1, data);
    std::strcpy((*data)->SerialNo, serial.par.s);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_Open")

/* Kinesis_Close(:: KinesisHandle) */
EXPORTS_API Herror HKinesis_Close(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    if (data->SerialNo[0] != '\0')
    {
        ISC_StopPolling(data->SerialNo);
        ISC_Close(data->SerialNo);
        data->SerialNo[0] = '\0';
    }
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_Close")

/* Kinesis_CheckConnection(:: KinesisHandle : IsConnected) */
EXPORTS_API Herror HKinesis_CheckConnection(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_CheckConnection: handle is closed"));
    const INT4_8 out = ISC_CheckConnection(data->SerialNo) ? 1 : 0;
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_CheckConnection")

/* Kinesis_GetHardwareInfo(:: KinesisHandle : ModelNo, TypeId, FirmwareVersion) */
EXPORTS_API Herror HKinesis_GetHardwareInfo(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_GetHardwareInfo: handle is closed"));

    TLI_HardwareInformation info;
    std::memset(&info, 0, sizeof(info));
    const short rc = ISC_GetHardwareInfoBlock(data->SerialNo, &info);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_GetHardwareInfoBlock");

    char *msgOut = info.modelNumber;
    HPutElem(proc_handle, 1, &msgOut, 1, STRING_PAR);
    INT4_8 typeId = (INT4_8)info.type;
    HPutElem(proc_handle, 2, &typeId, 1, LONG_PAR);
    INT4_8 fw = (INT4_8)info.firmwareVersion;
    HPutElem(proc_handle, 3, &fw, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_GetHardwareInfo")

/* Kinesis_StartPolling(:: KinesisHandle, IntervalMs) */
EXPORTS_API Herror HKinesis_StartPolling(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_StartPolling: handle is closed"));
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);

    if (ISC_StartPolling(data->SerialNo, (int)p[0]) == FALSE)
        return KinesisFail(proc_handle, -1, "ISC_StartPolling");
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_StartPolling")

/* Kinesis_StopPolling(:: KinesisHandle) */
EXPORTS_API Herror HKinesis_StopPolling(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_StopPolling: handle is closed"));
    ISC_StopPolling(data->SerialNo);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_StopPolling")

/* Kinesis_EnableChannel(:: KinesisHandle, Enable) */
EXPORTS_API Herror HKinesis_EnableChannel(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_EnableChannel: handle is closed"));
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);

    const short rc = ((int)p[0] != 0) ? ISC_EnableChannel(data->SerialNo)
                                      : ISC_DisableChannel(data->SerialNo);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_EnableChannel/ISC_DisableChannel");
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_EnableChannel")

/* Kinesis_Home(:: KinesisHandle) */
EXPORTS_API Herror HKinesis_Home(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_Home: handle is closed"));
    ISC_ClearMessageQueue(data->SerialNo);
    const short rc = ISC_Home(data->SerialNo);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_Home");
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_Home")

/* Kinesis_SetVelParams(:: KinesisHandle, Acceleration, MaxVelocity) */
EXPORTS_API Herror HKinesis_SetVelParams(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_SetVelParams: handle is closed"));
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int acc = (int)p[0];
    HGetPElemD(proc_handle, 3, CONV_CAST, &p, &n);
    const int vel = (int)p[0];

    const short rc = ISC_SetVelParams(data->SerialNo, acc, vel);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_SetVelParams");
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_SetVelParams")

/* Kinesis_GetVelParams(:: KinesisHandle : Acceleration, MaxVelocity) */
EXPORTS_API Herror HKinesis_GetVelParams(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_GetVelParams: handle is closed"));
    int acc = 0, vel = 0;
    const short rc = ISC_GetVelParams(data->SerialNo, &acc, &vel);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_GetVelParams");

    INT4_8 outAcc = (INT4_8)acc;
    HPutElem(proc_handle, 1, &outAcc, 1, LONG_PAR);
    INT4_8 outVel = (INT4_8)vel;
    HPutElem(proc_handle, 2, &outVel, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_GetVelParams")

/* Kinesis_MoveToPosition(:: KinesisHandle, Position) */
EXPORTS_API Herror HKinesis_MoveToPosition(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_MoveToPosition: handle is closed"));
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);

    const short rc = ISC_MoveToPosition(data->SerialNo, (int)p[0]);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_MoveToPosition");
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_MoveToPosition")

/* Kinesis_MoveRelative(:: KinesisHandle, Displacement) */
EXPORTS_API Herror HKinesis_MoveRelative(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_MoveRelative: handle is closed"));
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);

    const short rc = ISC_MoveRelative(data->SerialNo, (int)p[0]);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_MoveRelative");
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_MoveRelative")

/* Kinesis_Stop(:: KinesisHandle, Mode) */
EXPORTS_API Herror HKinesis_Stop(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_Stop: handle is closed"));
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);

    const short rc = ((int)p[0] != 0) ? ISC_StopImmediate(data->SerialNo)
                                      : ISC_StopProfiled(data->SerialNo);
    if (rc != 0)
        return KinesisFail(proc_handle, rc, "ISC_Stop");
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_Stop")

/* Kinesis_GetPosition(:: KinesisHandle : Position) */
EXPORTS_API Herror HKinesis_GetPosition(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_GetPosition: handle is closed"));
    const INT4_8 out = (INT4_8)ISC_GetPosition(data->SerialNo);
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_GetPosition")

/* Kinesis_GetStatusBits(:: KinesisHandle : StatusBits) */
EXPORTS_API Herror HKinesis_GetStatusBits(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_GetStatusBits: handle is closed"));
    const INT4_8 out = (INT4_8)(unsigned int)ISC_GetStatusBits(data->SerialNo);
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_GetStatusBits")

/* Kinesis_GetNextMessage(:: KinesisHandle : HasMessage, MessageType, MessageId, MessageData) */
EXPORTS_API Herror HKinesis_GetNextMessage(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_GetNextMessage: handle is closed"));
    WORD msgType = 0, msgId = 0;
    DWORD msgData = 0;
    const INT4_8 hasMsg = ISC_GetNextMessage(data->SerialNo, &msgType, &msgId, &msgData) ? 1 : 0;

    HPutElem(proc_handle, 1, &hasMsg, 1, LONG_PAR);
    INT4_8 t = (INT4_8)msgType;
    HPutElem(proc_handle, 2, &t, 1, LONG_PAR);
    INT4_8 id = (INT4_8)msgId;
    HPutElem(proc_handle, 3, &id, 1, LONG_PAR);
    INT4_8 d = (INT4_8)msgData;
    HPutElem(proc_handle, 4, &d, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_GetNextMessage")

/* Kinesis_ClearMessageQueue(:: KinesisHandle) */
EXPORTS_API Herror HKinesis_ClearMessageQueue(Hproc_handle proc_handle)
try
{
    Def_INKinesisObject(1, data);
    HCkP(CheckKinesisOpen(proc_handle, data, "HKinesis_ClearMessageQueue: handle is closed"));
    ISC_ClearMessageQueue(data->SerialNo);
    return H_MSG_OK;
}
MOTION_CATCH("HKinesis_ClearMessageQueue")
