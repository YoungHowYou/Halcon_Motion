// Halcon_Motion — ACS SPiiPlus 模块 supply 层
// 薄封装 1:1 映射厂商 C API（ACSC.h），不发明新语义
#include "Halcon.h"
#include "Halcon_ACS.h"
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif
#include "ACSC.h"
#include <delayimp.h>
#include <cstring>
#include <cstdio>
#include <exception>
#include <vector>

#define MOTION_ERR_BASE 31000 /* 自定义错误码起点（>10000），与各包约定错开 */
#define MOTION_ERR_TUPLE_LEN (MOTION_ERR_BASE + 3) /* 轴数与值 tuple 长度不符 */

/*---------------------------------------------------------------------------
 * delay-load 失败钩子：vendor DLL（ACSCL_x64 / PI_GCS2_DLL_x64）静态导入会让
 * hrun 在包加载期就解析它们（触发 8600 加载失败），故改 delay-load；
 * delay-load 默认按 exe 目录→系统→PATH 解析，不认包目录，这里在失败时
 * 改从本 DLL 所在目录（包 bin/）按全路径加载，保持包目录自包含。
 * 钩子每个模块定义一次，对整个 Halcon_Motion.dll 的 delay 导入都生效。
 *-------------------------------------------------------------------------*/
static HMODULE MotionLoadVendorDll(const char *dllName)
{
    char selfPath[MAX_PATH] = {0};
    HMODULE self = NULL;
    if (!GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            (LPCSTR)&MotionLoadVendorDll, &self))
        return NULL;
    if (GetModuleFileNameA(self, selfPath, MAX_PATH) == 0)
        return NULL;
    char *slash = strrchr(selfPath, '\\');
    if (slash == NULL)
        return NULL;
    slash[1] = '\0';
    strncat_s(selfPath, sizeof(selfPath), dllName, _TRUNCATE);
    return LoadLibraryA(selfPath);
}

static FARPROC WINAPI MotionDliHook(unsigned notify, PDelayLoadInfo pdli)
{
    if (notify == dliFailLoadLib && pdli != NULL && pdli->szDll != NULL)
    {
        if (_stricmp(pdli->szDll, "ACSCL_x64.dll") == 0 ||
            _stricmp(pdli->szDll, "PI_GCS2_DLL_x64.dll") == 0 ||
            _stricmp(pdli->szDll, "Thorlabs.MotionControl.IntegratedStepperMotors.dll") == 0)
        {
            HMODULE h = MotionLoadVendorDll(pdli->szDll);
            if (h != NULL)
                return (FARPROC)h;
        }
    }
    return NULL; /* 交还默认处理 */
}

extern "C" const PfnDliHook __pfnDliFailureHook2 = MotionDliHook;

extern "C" {

typedef struct
{
    void *Controller; /* acsc_OpenCommEthernetTCP 返回的 HANDLE */
} AcsHUserHandleData;

static Herror AcsHUserHandleDestructor(Hproc_handle ph, AcsHUserHandleData *data)
{
    if (data->Controller != NULL)
    {
        acsc_CloseComm(data->Controller);
        data->Controller = NULL;
    }
    return HFree(ph, data);
}

/* 句柄类型描述符（仅本 TU 使用，static 即可；跨 TU 读句柄需改为共享实例） */
static const HHandleInfo AcsHandleTypeUser = HANDLE_INFO_INITIALIZER_NOSER(
    H_AcsController_TAG, H_AcsController_SEM_TYPE, AcsHUserHandleDestructor, NULL, NULL);
}

/* 返回错误码，并把厂商错误文本挂到该错误码上（宿主经 get_extended_error_info 可查）。
   有连接句柄时优先用 acsc_GetErrorString 取厂商原文，否则退回错误号 */
static Herror AcsFailWithVendorError(Hproc_handle proc_handle, Herror code, void *handle,
                                     int vendorErr)
{
    char buf[1024] = {0};
    int received = 0;
    if (vendorErr == 0)
        vendorErr = acsc_GetLastError();
    /* 注意 acsc_GetErrorString 返回约定特殊：非零=找到错误串、0=错误码不在表中 */
    if (handle != NULL && vendorErr != 0 &&
        acsc_GetErrorString(handle, vendorErr, buf, (int)sizeof(buf) - 1, &received) != 0 &&
        received > 0)
    {
        /* 已取到厂商错误文本 */
    }
    else if (vendorErr != 0)
        std::snprintf(buf, sizeof(buf), "ACS error %d (see ACSC.h error code table)", vendorErr);
    else
        std::snprintf(buf, sizeof(buf), "ACS error (acsc_GetLastError returned 0)");
    (void)HSetExtendedErrorInfo(proc_handle, code, buf);
    return code;
}

/* supply 统一异常收尾（function-try-block 的 catch 段，异常绝不允许穿出 C ABI） */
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

/* 轴号 tuple → 厂商约定的 -1 结尾轴列表 */
static std::vector<int> AcsMakeAxisList(double const *axes, INT4_8 n)
{
    std::vector<int> v((size_t)n + 1);
    for (INT4_8 i = 0; i < n; i++)
        v[(size_t)i] = (int)axes[i];
    v[(size_t)n] = -1; /* ACSC_NONE：列表结束标记 */
    return v;
}

/* ACS 变量区间（From1/To1/From2/To2，-1 表示标量/不用）的元素个数 */
static INT4_8 AcsRangeCount(double f1, double t1, double f2, double t2)
{
    INT4_8 n1 = 1, n2 = 1;
    if ((int)f1 != -1 && (int)t1 != -1)
        n1 = (INT4_8)t1 - (INT4_8)f1 + 1;
    if ((int)f2 != -1 && (int)t2 != -1)
        n2 = (INT4_8)t2 - (INT4_8)f2 + 1;
    return n1 * n2;
}

#define Def_INAcsObject(pos, pUserData)                                        \
    AcsHUserHandleData *(pUserData);                                           \
    HGetCElemH1(proc_handle, (pos), &AcsHandleTypeUser, &(pUserData))

#define Def_OUTAcsObject(pos, pUserData)                                       \
    AcsHUserHandleData **(pUserData);                                          \
    HCkP(HAllocOutputHandle(proc_handle, 1, &(pUserData), &AcsHandleTypeUser));\
    HCkP(HAlloc(proc_handle, sizeof(AcsHUserHandleData), (void **)(pUserData)))

/* Acs_GetLibraryVersion(:: : Version) */
EXPORTS_API Herror HAcs_GetLibraryVersion(Hproc_handle proc_handle)
{
    unsigned int version = acsc_GetLibraryVersion();
    INT4_8 v = (INT4_8)version;
    HPutElem(proc_handle, 1, &v, 1, LONG_PAR);
    return H_MSG_OK;
}

/* Acs_Open(:: IpAddress, Port : AcsHandle) */
EXPORTS_API Herror HAcs_Open(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);

    Hcpar ip, port;
    HGetSPar(proc_handle, 1, STRING_PAR, &ip, 1);
    HGetSPar(proc_handle, 2, LONG_PAR, &port, 1);

    void *handle = acsc_OpenCommEthernetTCP(ip.par.s, (int)port.par.l);
    if (handle == NULL)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, NULL, acsc_GetLastError());

    Def_OUTAcsObject(1, data);
    (*data)->Controller = handle;
    return H_MSG_OK;
}
catch (const std::exception &e)
{
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 1, e.what());
    return MOTION_ERR_BASE + 1;
}
catch (...)
{
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 2, "Acs_Open: unknown C++ exception");
    return MOTION_ERR_BASE + 2;
}

/* Acs_Close(:: AcsHandle) */
EXPORTS_API Herror HAcs_Close(Hproc_handle proc_handle)
{
    Def_INAcsObject(1, data);
    /* 析构函数负责最终释放，这里提前断开并置空，防重复 CloseComm */
    if (data->Controller != NULL)
    {
        acsc_CloseComm(data->Controller);
        data->Controller = NULL;
    }
    return H_MSG_OK;
}

/* Acs_ToPoint(:: AcsHandle, Flags, Axis, Point) */
EXPORTS_API Herror HAcs_ToPoint(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int flags = (int)p[0];
    HGetPElemD(proc_handle, 3, CONV_CAST, &p, &n);
    const int axis = (int)p[0];
    HGetPElemD(proc_handle, 4, CONV_CAST, &p, &n);
    const double point = p[0];

    const int rc = acsc_ToPoint(data->Controller, flags, axis, point, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_ToPoint")

/* Acs_ToPointM(:: AcsHandle, Flags, Axes, Point) */
EXPORTS_API Herror HAcs_ToPointM(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *flagsP = NULL, *axes = NULL, *points = NULL;
    INT4_8 nflags = 0, nax = 0, npt = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &flagsP, &nflags);
    HGetPElemD(proc_handle, 3, CONV_CAST, &axes, &nax);
    HGetPElemD(proc_handle, 4, CONV_CAST, &points, &npt);
    if (npt != nax)
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_TUPLE_LEN,
                                    "Acs_ToPointM: |Point| must equal |Axes|");
        return MOTION_ERR_TUPLE_LEN;
    }
    std::vector<int> ax = AcsMakeAxisList(axes, nax);
    std::vector<double> pt(points, points + (size_t)nax);
    const int rc = acsc_ToPointM(data->Controller, (int)flagsP[0], ax.data(), pt.data(),
                                 ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_ToPointM")

/* Acs_WaitMotionEnd(:: AcsHandle, Axis, Timeout) */
EXPORTS_API Herror HAcs_WaitMotionEnd(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];
    HGetPElemD(proc_handle, 3, CONV_CAST, &p, &n);
    const int timeout = (int)p[0];

    const int rc = acsc_WaitMotionEnd(data->Controller, axis, timeout);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_WaitMotionEnd")

/* Acs_Halt(:: AcsHandle, Axis) */
EXPORTS_API Herror HAcs_Halt(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];

    const int rc = acsc_Halt(data->Controller, axis, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_Halt")

/* Acs_HaltM(:: AcsHandle, Axes) */
EXPORTS_API Herror HAcs_HaltM(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *axes = NULL;
    INT4_8 nax = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &axes, &nax);
    std::vector<int> ax = AcsMakeAxisList(axes, nax);
    const int rc = acsc_HaltM(data->Controller, ax.data(), ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_HaltM")

/* Acs_SetVelocity(:: AcsHandle, Axis, Velocity) */
EXPORTS_API Herror HAcs_SetVelocity(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];
    HGetPElemD(proc_handle, 3, CONV_CAST, &p, &n);
    const double velocity = p[0];

    const int rc = acsc_SetVelocity(data->Controller, axis, velocity, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_SetVelocity")

/* Acs_GetVelocity(:: AcsHandle, Axis : Velocity) */
EXPORTS_API Herror HAcs_GetVelocity(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];

    double velocity = 0.0;
    const int rc = acsc_GetVelocity(data->Controller, axis, &velocity, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    HPutElem(proc_handle, 1, &velocity, 1, DOUBLE_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_GetVelocity")

/* Acs_Enable(:: AcsHandle, Axis) */
EXPORTS_API Herror HAcs_Enable(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];

    const int rc = acsc_Enable(data->Controller, axis, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_Enable")

/* Acs_EnableM(:: AcsHandle, Axes) */
EXPORTS_API Herror HAcs_EnableM(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *axes = NULL;
    INT4_8 nax = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &axes, &nax);
    std::vector<int> ax = AcsMakeAxisList(axes, nax);
    const int rc = acsc_EnableM(data->Controller, ax.data(), ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_EnableM")

/* Acs_Disable(:: AcsHandle, Axis) */
EXPORTS_API Herror HAcs_Disable(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];

    const int rc = acsc_Disable(data->Controller, axis, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_Disable")

/* Acs_DisableM(:: AcsHandle, Axes) */
EXPORTS_API Herror HAcs_DisableM(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *axes = NULL;
    INT4_8 nax = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &axes, &nax);
    std::vector<int> ax = AcsMakeAxisList(axes, nax);
    const int rc = acsc_DisableM(data->Controller, ax.data(), ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_DisableM")

/* Acs_DisableAll(:: AcsHandle) */
EXPORTS_API Herror HAcs_DisableAll(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    const int rc = acsc_DisableAll(data->Controller, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_DisableAll")

/* Acs_WaitMotorEnabled(:: AcsHandle, Axis, State, Timeout) */
EXPORTS_API Herror HAcs_WaitMotorEnabled(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];
    HGetPElemD(proc_handle, 3, CONV_CAST, &p, &n);
    const int state = (int)p[0];
    HGetPElemD(proc_handle, 4, CONV_CAST, &p, &n);
    const int timeout = (int)p[0];

    const int rc = acsc_WaitMotorEnabled(data->Controller, axis, state, timeout);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_WaitMotorEnabled")

/* Acs_GetFPosition(:: AcsHandle, Axis : FPosition) */
EXPORTS_API Herror HAcs_GetFPosition(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];

    double pos = 0.0;
    const int rc = acsc_GetFPosition(data->Controller, axis, &pos, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    HPutElem(proc_handle, 1, &pos, 1, DOUBLE_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_GetFPosition")

/* Acs_GetAxisState(:: AcsHandle, Axis : State) */
EXPORTS_API Herror HAcs_GetAxisState(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];

    int state = 0;
    const int rc = acsc_GetAxisState(data->Controller, axis, &state, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    INT4_8 out = (INT4_8)state;
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_GetAxisState")

/* Acs_GetMotorState(:: AcsHandle, Axis : State) */
EXPORTS_API Herror HAcs_GetMotorState(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int axis = (int)p[0];

    int state = 0;
    const int rc = acsc_GetMotorState(data->Controller, axis, &state, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    INT4_8 out = (INT4_8)state;
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_GetMotorState")

/* Acs_GetTimeout(:: AcsHandle : Timeout) */
EXPORTS_API Herror HAcs_GetTimeout(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    const int timeout = acsc_GetTimeout(data->Controller);
    INT4_8 out = (INT4_8)timeout;
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_GetTimeout")

/* Acs_SysInfo(:: AcsHandle, Key : Value) */
EXPORTS_API Herror HAcs_SysInfo(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int key = (int)p[0];

    double value = 0.0;
    const int rc = acsc_SysInfo(data->Controller, key, &value, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    HPutElem(proc_handle, 1, &value, 1, DOUBLE_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_SysInfo")

/* Acs_ReadReal(:: AcsHandle, NBuf, Var, From1, To1, From2, To2 : Values) */
EXPORTS_API Herror HAcs_ReadReal(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int nbuf = (int)p[0];
    Hcpar var;
    HGetSPar(proc_handle, 3, STRING_PAR, &var, 1);
    HGetPElemD(proc_handle, 4, CONV_CAST, &p, &n);
    const INT4_8 f1 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 5, CONV_CAST, &p, &n);
    const INT4_8 t1 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 6, CONV_CAST, &p, &n);
    const INT4_8 f2 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 7, CONV_CAST, &p, &n);
    const INT4_8 t2 = (INT4_8)p[0];

    const INT4_8 count = AcsRangeCount((double)f1, (double)t1, (double)f2, (double)t2);
    std::vector<double> vals((size_t)count);
    const int rc = acsc_ReadReal(data->Controller, nbuf, var.par.s,
                                 (int)f1, (int)t1, (int)f2, (int)t2, vals.data(),
                                 ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    HPutElem(proc_handle, 1, vals.data(), count, DOUBLE_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_ReadReal")

/* Acs_ReadInteger(:: AcsHandle, NBuf, Var, From1, To1, From2, To2 : Values) */
EXPORTS_API Herror HAcs_ReadInteger(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int nbuf = (int)p[0];
    Hcpar var;
    HGetSPar(proc_handle, 3, STRING_PAR, &var, 1);
    HGetPElemD(proc_handle, 4, CONV_CAST, &p, &n);
    const INT4_8 f1 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 5, CONV_CAST, &p, &n);
    const INT4_8 t1 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 6, CONV_CAST, &p, &n);
    const INT4_8 f2 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 7, CONV_CAST, &p, &n);
    const INT4_8 t2 = (INT4_8)p[0];

    const INT4_8 count = AcsRangeCount((double)f1, (double)t1, (double)f2, (double)t2);
    std::vector<int> raw((size_t)count);
    const int rc = acsc_ReadInteger(data->Controller, nbuf, var.par.s,
                                    (int)f1, (int)t1, (int)f2, (int)t2, raw.data(),
                                    ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    std::vector<INT4_8> vals(raw.begin(), raw.end());
    HPutElem(proc_handle, 1, vals.data(), count, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_ReadInteger")

/* Acs_WriteReal(:: AcsHandle, NBuf, Var, From1, To1, From2, To2, Values) */
EXPORTS_API Herror HAcs_WriteReal(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int nbuf = (int)p[0];
    Hcpar var;
    HGetSPar(proc_handle, 3, STRING_PAR, &var, 1);
    HGetPElemD(proc_handle, 4, CONV_CAST, &p, &n);
    const INT4_8 f1 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 5, CONV_CAST, &p, &n);
    const INT4_8 t1 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 6, CONV_CAST, &p, &n);
    const INT4_8 f2 = (INT4_8)p[0];
    HGetPElemD(proc_handle, 7, CONV_CAST, &p, &n);
    const INT4_8 t2 = (INT4_8)p[0];
    double const *vals = NULL;
    INT4_8 nvals = 0;
    HGetPElemD(proc_handle, 8, CONV_CAST, &vals, &nvals);

    const INT4_8 count = AcsRangeCount((double)f1, (double)t1, (double)f2, (double)t2);
    if (nvals != count)
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_TUPLE_LEN,
                                    "Acs_WriteReal: |Values| must equal range element count");
        return MOTION_ERR_TUPLE_LEN;
    }
    std::vector<double> v(vals, vals + (size_t)nvals);
    const int rc = acsc_WriteReal(data->Controller, nbuf, var.par.s,
                                  (int)f1, (int)t1, (int)f2, (int)t2, v.data(),
                                  ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_WriteReal")

/* Acs_RunBuffer(:: AcsHandle, Buffer, Label) */
EXPORTS_API Herror HAcs_RunBuffer(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int buffer = (int)p[0];
    Hcpar label;
    HGetSPar(proc_handle, 3, STRING_PAR, &label, 1);
    /* 空 Label 传 NULL，表示从 Buffer 开头运行 */
    char *labelArg = (label.par.s[0] != '\0') ? label.par.s : NULL;

    const int rc = acsc_RunBuffer(data->Controller, buffer, labelArg, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_RunBuffer")

/* Acs_StopBuffer(:: AcsHandle, Buffer) */
EXPORTS_API Herror HAcs_StopBuffer(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int buffer = (int)p[0];

    const int rc = acsc_StopBuffer(data->Controller, buffer, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_StopBuffer")

/* Acs_WaitProgramEnd(:: AcsHandle, Buffer, Timeout) */
EXPORTS_API Herror HAcs_WaitProgramEnd(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int buffer = (int)p[0];
    HGetPElemD(proc_handle, 3, CONV_CAST, &p, &n);
    const int timeout = (int)p[0];

    const int rc = acsc_WaitProgramEnd(data->Controller, buffer, timeout);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_WaitProgramEnd")

/* Acs_FaultClearM(:: AcsHandle, Axes) */
EXPORTS_API Herror HAcs_FaultClearM(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *axes = NULL;
    INT4_8 nax = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &axes, &nax);
    std::vector<int> ax = AcsMakeAxisList(axes, nax);
    const int rc = acsc_FaultClearM(data->Controller, ax.data(), ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_FaultClearM")

/* Acs_RegisterEmergencyStop(:: :) */
EXPORTS_API Herror HAcs_RegisterEmergencyStop(Hproc_handle proc_handle)
try
{
    const int rc = acsc_RegisterEmergencyStop();
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, NULL, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_RegisterEmergencyStop")

/* Acs_UnregisterEmergencyStop(:: :) */
EXPORTS_API Herror HAcs_UnregisterEmergencyStop(Hproc_handle proc_handle)
try
{
    const int rc = acsc_UnregisterEmergencyStop();
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, NULL, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_UnregisterEmergencyStop")

/* Acs_Command(:: AcsHandle, Command) */
EXPORTS_API Herror HAcs_Command(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INAcsObject(1, data);
    Hcpar cmd;
    HGetSPar(proc_handle, 2, STRING_PAR, &cmd, 1);
    /* 厂商要求可写缓冲区，拷一份再传 */
    std::vector<char> out(cmd.par.s, cmd.par.s + std::strlen(cmd.par.s) + 1);

    const int rc = acsc_Command(data->Controller, out.data(), (int)out.size() - 1,
                                ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_Command")

/* Acs_Transaction(:: AcsHandle, Request : Reply) */
EXPORTS_API Herror HAcs_Transaction(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INAcsObject(1, data);
    Hcpar req;
    HGetSPar(proc_handle, 2, STRING_PAR, &req, 1);
    std::vector<char> out(req.par.s, req.par.s + std::strlen(req.par.s) + 1);
    std::vector<char> in(4096, 0);
    int received = 0;

    const int rc = acsc_Transaction(data->Controller, out.data(), (int)out.size() - 1,
                                    in.data(), (int)in.size(), &received, ACSC_SYNCHRONOUS);
    if (rc != 0)
        return AcsFailWithVendorError(proc_handle, MOTION_ERR_BASE, data->Controller, rc);
    /* 去掉应答尾部换行 */
    while (received > 0 && (in[(size_t)received - 1] == '\n' || in[(size_t)received - 1] == '\r'))
        received--;
    in[(size_t)received] = '\0';
    char *msgOut = in.data();
    HPutElem(proc_handle, 1, &msgOut, 1, STRING_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_Transaction")

/* Acs_GetErrorString(:: AcsHandle, ErrorCode : ErrorString) */
EXPORTS_API Herror HAcs_GetErrorString(Hproc_handle proc_handle)
try
{
    Def_INAcsObject(1, data);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int code = (int)p[0];

    char buf[1024] = {0};
    int received = 0;
    /* 该函数返回约定特殊：非零=找到错误串、0=错误码不在表中 */
    const int rc = acsc_GetErrorString(data->Controller, code, buf, (int)sizeof(buf) - 1,
                                       &received);
    if (rc == 0 || received <= 0)
        std::snprintf(buf, sizeof(buf), "ACS error %d (no description in error table)", code);
    char *msgOut = buf;
    HPutElem(proc_handle, 1, &msgOut, 1, STRING_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HAcs_GetErrorString")
