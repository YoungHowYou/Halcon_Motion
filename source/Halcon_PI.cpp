// Halcon_Motion — PI GCS2 模块 supply 层
// 薄封装 1:1 映射厂商 C API（PI_GCS2_DLL.h），不发明新语义
#include "Halcon.h"
#include "Halcon_PI.h"
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif
#include "PI_GCS2_DLL.h"
#include <cstring>
#include <cstdio>
#include <exception>
#include <vector>

#define MOTION_ERR_BASE 31000 /* 自定义错误码起点（>10000），与各包约定错开 */
#define MOTION_ERR_TUPLE_LEN (MOTION_ERR_BASE + 3) /* 轴数与值 tuple 长度不符 */

extern "C" {

typedef struct
{
    int ID; /* PI_ConnectUSB 返回的连接 ID */
} PiHUserHandleData;

static Herror PiHUserHandleDestructor(Hproc_handle ph, PiHUserHandleData *data)
{
    if (data->ID >= 0)
    {
        PI_CloseConnection(data->ID);
        data->ID = -1;
    }
    return HFree(ph, data);
}

/* 句柄类型描述符（仅本 TU 使用，static 即可；跨 TU 读句柄需改为共享实例） */
static const HHandleInfo PiHandleTypeUser = HANDLE_INFO_INITIALIZER_NOSER(
    H_PiController_TAG, H_PiController_SEM_TYPE, PiHUserHandleDestructor, NULL, NULL);
}

/* 返回错误码，并把厂商错误文本挂到该错误码上 */
static Herror PiFailWithVendorError(Hproc_handle proc_handle, Herror code, int vendorErr)
{
    char buf[512] = {0};
    if (vendorErr != 0)
    {
        if (PI_TranslateError(vendorErr, buf, (int)sizeof(buf)) == FALSE)
            std::snprintf(buf, sizeof(buf), "PI error %d", vendorErr);
    }
    else
    {
        std::snprintf(buf, sizeof(buf), "PI error (connection failed)");
    }
    (void)HSetExtendedErrorInfo(proc_handle, code, buf);
    return code;
}

/* supply 统一异常收尾（异常绝不允许穿出 C ABI） */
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

/* 数轴名串里的轴数（厂商格式：空白分隔，如 '1' 或 '1 2'） */
static int PiAxisCount(const char *axes)
{
    int count = 0;
    const char *p = axes;
    while (*p != '\0')
    {
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '\0')
            break;
        count++;
        while (*p != '\0' && *p != ' ' && *p != '\t')
            p++;
    }
    return count;
}

/* BOOL 失败返回的统一错误收尾：PI_GetError + PI_TranslateError 挂文本 */
static Herror PiFailById(Hproc_handle proc_handle, int id)
{
    return PiFailWithVendorError(proc_handle, MOTION_ERR_BASE, PI_GetError(id));
}

#define Def_INPiObject(pos, pUserData)                                         \
    PiHUserHandleData *(pUserData);                                            \
    HGetCElemH1(proc_handle, (pos), &PiHandleTypeUser, &(pUserData))

#define Def_OUTPiObject(pos, pUserData)                                        \
    PiHUserHandleData **(pUserData);                                           \
    HCkP(HAllocOutputHandle(proc_handle, 1, &(pUserData), &PiHandleTypeUser)); \
    HCkP(HAlloc(proc_handle, sizeof(PiHUserHandleData), (void **)(pUserData)))

/* Pi_EnumerateUsb(:: Filter : Descriptions) */
EXPORTS_API Herror HPi_EnumerateUsb(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);

    Hcpar filter;
    HGetSPar(proc_handle, 1, STRING_PAR, &filter, 1);

    char buf[4096] = {0};
    int written = PI_EnumerateUSB(buf, (int)sizeof(buf), filter.par.s);
    if (written < 0)
        return PiFailWithVendorError(proc_handle, MOTION_ERR_BASE, written);

    /* 厂商以 '\n' 分隔各设备描述，转成 HALCON 字符串 tuple 输出 */
    std::vector<char *> items;
    char *start = buf;
    for (char *p = buf; ; ++p)
    {
        if (*p == '\n' || *p == '\r' || *p == '\0')
        {
            if (p > start)
                items.push_back(start);
            if (*p == '\0')
                break;
            *p = '\0';
            start = p + 1;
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
catch (const std::exception &e)
{
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 1, e.what());
    return MOTION_ERR_BASE + 1;
}
catch (...)
{
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 2, "Pi_EnumerateUsb: unknown C++ exception");
    return MOTION_ERR_BASE + 2;
}

/* Pi_OpenUsb(:: Description : PiHandle) */
EXPORTS_API Herror HPi_OpenUsb(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);

    Hcpar description;
    HGetSPar(proc_handle, 1, STRING_PAR, &description, 1);

    int id = PI_ConnectUSB(description.par.s);
    if (id < 0)
        return PiFailWithVendorError(proc_handle, MOTION_ERR_BASE, PI_GetError(id));

    Def_OUTPiObject(1, data);
    (*data)->ID = id;
    return H_MSG_OK;
}
catch (const std::exception &e)
{
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 1, e.what());
    return MOTION_ERR_BASE + 1;
}
catch (...)
{
    (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_BASE + 2, "Pi_OpenUsb: unknown C++ exception");
    return MOTION_ERR_BASE + 2;
}

/* Pi_Close(:: PiHandle) */
EXPORTS_API Herror HPi_Close(Hproc_handle proc_handle)
{
    Def_INPiObject(1, data);
    /* 析构函数负责最终释放，这里提前断开并置负，防重复 CloseConnection */
    if (data->ID >= 0)
    {
        PI_CloseConnection(data->ID);
        data->ID = -1;
    }
    return H_MSG_OK;
}

/* Pi_OpenRs232(:: PortNr, BaudRate : PiHandle) */
EXPORTS_API Herror HPi_OpenRs232(Hproc_handle proc_handle)
try
{
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 1, CONV_CAST, &p, &n);
    const int port = (int)p[0];
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int baud = (int)p[0];

    const int id = PI_ConnectRS232(port, baud);
    if (id < 0)
        return PiFailWithVendorError(proc_handle, MOTION_ERR_BASE, id);

    Def_OUTPiObject(1, data);
    (*data)->ID = id;
    return H_MSG_OK;
}
MOTION_CATCH("HPi_OpenRs232")

/* Pi_OpenTcp(:: Hostname, Port : PiHandle) */
EXPORTS_API Herror HPi_OpenTcp(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Hcpar host;
    HGetSPar(proc_handle, 1, STRING_PAR, &host, 1);
    double const *p = NULL;
    INT4_8 n = 0;
    HGetPElemD(proc_handle, 2, CONV_CAST, &p, &n);
    const int port = (int)p[0];

    const int id = PI_ConnectTCPIP(host.par.s, port);
    if (id < 0)
        return PiFailWithVendorError(proc_handle, MOTION_ERR_BASE, id);

    Def_OUTPiObject(1, data);
    (*data)->ID = id;
    return H_MSG_OK;
}
MOTION_CATCH("HPi_OpenTcp")

/* Pi_IsConnected(:: PiHandle : IsConnected) */
EXPORTS_API Herror HPi_IsConnected(Hproc_handle proc_handle)
try
{
    Def_INPiObject(1, data);
    const INT4_8 out = PI_IsConnected(data->ID) ? 1 : 0;
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_IsConnected")

/* Pi_Svo(:: PiHandle, Axes, ServoOn) */
EXPORTS_API Herror HPi_Svo(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);
    double const *sv = NULL;
    INT4_8 nsv = 0;
    HGetPElemD(proc_handle, 3, CONV_CAST, &sv, &nsv);

    const int nax = PiAxisCount(axes.par.s);
    if (nsv != (INT4_8)nax)
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_TUPLE_LEN,
                                    "Pi_Svo: |ServoOn| must equal number of axes in Axes");
        return MOTION_ERR_TUPLE_LEN;
    }
    std::vector<BOOL> vals((size_t)nsv);
    for (INT4_8 i = 0; i < nsv; i++)
        vals[(size_t)i] = (sv[i] != 0.0) ? TRUE : FALSE;

    if (PI_SVO(data->ID, axes.par.s, vals.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Svo")

/* Pi_Mov(:: PiHandle, Axes, Positions) */
EXPORTS_API Herror HPi_Mov(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);
    double const *pos = NULL;
    INT4_8 npos = 0;
    HGetPElemD(proc_handle, 3, CONV_CAST, &pos, &npos);

    if (npos != (INT4_8)PiAxisCount(axes.par.s))
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_TUPLE_LEN,
                                    "Pi_Mov: |Positions| must equal number of axes in Axes");
        return MOTION_ERR_TUPLE_LEN;
    }
    std::vector<double> vals(pos, pos + (size_t)npos);

    if (PI_MOV(data->ID, axes.par.s, vals.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Mov")

/* Pi_Mvr(:: PiHandle, Axes, Positions) */
EXPORTS_API Herror HPi_Mvr(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);
    double const *pos = NULL;
    INT4_8 npos = 0;
    HGetPElemD(proc_handle, 3, CONV_CAST, &pos, &npos);

    if (npos != (INT4_8)PiAxisCount(axes.par.s))
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_TUPLE_LEN,
                                    "Pi_Mvr: |Positions| must equal number of axes in Axes");
        return MOTION_ERR_TUPLE_LEN;
    }
    std::vector<double> vals(pos, pos + (size_t)npos);

    if (PI_MVR(data->ID, axes.par.s, vals.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Mvr")

/* Pi_Goh(:: PiHandle, Axes) */
EXPORTS_API Herror HPi_Goh(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    if (PI_GOH(data->ID, axes.par.s) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Goh")

/* Pi_Hlt(:: PiHandle, Axes) */
EXPORTS_API Herror HPi_Hlt(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    if (PI_HLT(data->ID, axes.par.s) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Hlt")

/* Pi_Fnl(:: PiHandle, Axes) */
EXPORTS_API Herror HPi_Fnl(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    if (PI_FNL(data->ID, axes.par.s) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Fnl")

/* Pi_Fpl(:: PiHandle, Axes) */
EXPORTS_API Herror HPi_Fpl(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    if (PI_FPL(data->ID, axes.par.s) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Fpl")

/* Pi_Frf(:: PiHandle, Axes) */
EXPORTS_API Herror HPi_Frf(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    if (PI_FRF(data->ID, axes.par.s) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Frf")

/* Pi_QFrf(:: PiHandle, Axes : Referenced) */
EXPORTS_API Herror HPi_QFrf(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    const int nax = PiAxisCount(axes.par.s);
    std::vector<BOOL> raw((size_t)nax);
    if (PI_qFRF(data->ID, axes.par.s, raw.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    std::vector<INT4_8> out(raw.begin(), raw.end());
    HPutElem(proc_handle, 1, out.data(), (INT4_8)nax, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_QFrf")

/* Pi_IsControllerReady(:: PiHandle : Ready) */
EXPORTS_API Herror HPi_IsControllerReady(Hproc_handle proc_handle)
try
{
    Def_INPiObject(1, data);
    int ready = 0;
    if (PI_IsControllerReady(data->ID, &ready) == FALSE)
        return PiFailById(proc_handle, data->ID);
    const INT4_8 out = ready;
    HPutElem(proc_handle, 1, &out, 1, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_IsControllerReady")

/* Pi_Vel(:: PiHandle, Axes, Velocity) */
EXPORTS_API Herror HPi_Vel(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);
    double const *vel = NULL;
    INT4_8 nvel = 0;
    HGetPElemD(proc_handle, 3, CONV_CAST, &vel, &nvel);

    if (nvel != (INT4_8)PiAxisCount(axes.par.s))
    {
        (void)HSetExtendedErrorInfo(proc_handle, MOTION_ERR_TUPLE_LEN,
                                    "Pi_Vel: |Velocity| must equal number of axes in Axes");
        return MOTION_ERR_TUPLE_LEN;
    }
    std::vector<double> vals(vel, vel + (size_t)nvel);

    if (PI_VEL(data->ID, axes.par.s, vals.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_Vel")

/* Pi_QVel(:: PiHandle, Axes : Velocity) */
EXPORTS_API Herror HPi_QVel(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    const int nax = PiAxisCount(axes.par.s);
    std::vector<double> out((size_t)nax);
    if (PI_qVEL(data->ID, axes.par.s, out.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    HPutElem(proc_handle, 1, out.data(), (INT4_8)nax, DOUBLE_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_QVel")

/* Pi_IsMoving(:: PiHandle, Axes : IsMoving) */
EXPORTS_API Herror HPi_IsMoving(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    const int nax = PiAxisCount(axes.par.s);
    std::vector<BOOL> raw((size_t)nax);
    if (PI_IsMoving(data->ID, axes.par.s, raw.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    std::vector<INT4_8> out(raw.begin(), raw.end());
    HPutElem(proc_handle, 1, out.data(), (INT4_8)nax, LONG_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_IsMoving")

/* Pi_QPos(:: PiHandle, Axes : Positions) */
EXPORTS_API Herror HPi_QPos(Hproc_handle proc_handle)
try
{
    HAllocStringMem(proc_handle, 1024);
    Def_INPiObject(1, data);
    Hcpar axes;
    HGetSPar(proc_handle, 2, STRING_PAR, &axes, 1);

    const int nax = PiAxisCount(axes.par.s);
    std::vector<double> out((size_t)nax);
    if (PI_qPOS(data->ID, axes.par.s, out.data()) == FALSE)
        return PiFailById(proc_handle, data->ID);
    HPutElem(proc_handle, 1, out.data(), (INT4_8)nax, DOUBLE_PAR);
    return H_MSG_OK;
}
MOTION_CATCH("HPi_QPos")
