# 运动控制原生厂家库（从 jig 工程提炼）

提取自 `mloptic/jig` 工程，**仅含厂家原生库**（头文件 + 导入库 + 运行库 DLL），不含该软件的任何封装代码。

## 目录结构

```
MotionLib/
├── README.md                  ← 本文件
├── ACS_SPiiPlus/              ← ACS (Aerotech/ACS Motion Control) SPiiPlus 系列
│   ├── ACSC.h                 ← 官方 C API 头文件（ACSCLibrary）
│   ├── ACSCL_x64.LIB          ← 64 位导入库（链接用）
│   ├── ACSCL_x64.dll          ← 64 位运行库（部署时随 exe 发布）
│   └── WibuCm64.dll           ← Wibu 加密狗/授权运行库（ACSCL_x64.dll 依赖）
└── PI_GCS2/                   ← Physik Instrumente (PI) GCS2 控制器（如 C-884）
    ├── PI_GCS2_DLL.h          ← 官方 C API 头文件
    ├── PI_GCS2_DLL_PF.h       ← 快速对准(Profil)等附加接口头文件
    ├── PI_GCS2_DLL_x64.lib    ← 64 位导入库
    ├── PI_GCS2_DLL_x64.dll    ← 64 位运行库
    ├── PI_GCS2_DLL.lib / .dll ← 32 位(x86)版本
```

> Galil gclib 在工程中仅被 `Alignment` 插件链接、无实际调用，故未收录。

## 一、ACS SPiiPlus（主运动控制器）

### 通信方式
**Ethernet TCP**，C API：`acsc_OpenCommEthernetTCP(ip, port)`
- 代码默认端口 **701**（`MotionSettings` 中 `port(701)`），IP 从配置文件读。
- 一个 TCP 连接对应一个控制器句柄 `HANDLE`，后续所有函数都传该句柄。

### 使用到的功能（对照 `piMotionActor` 插件）

| 功能 | 用到的 API |
|---|---|
| 连接/断开 | `acsc_OpenCommEthernetTCP`, `acsc_CloseComm`, `acsc_SysInfo` |
| 点到点运动（单轴） | `acsc_ToPoint`（相对/绝对，flag `ACSC_AMF_RELATIVE`） |
| 点到点运动（多轴联动，非插补） | `acsc_ToPointM`（轴列表 + 位置列表，X/Y(/Z) 同时到达） |
| 速度设置/查询 | `acsc_SetVelocity`, `acsc_GetVelocity` |
| 使能/下使能 | `acsc_Enable`, `acsc_EnableM`, `acsc_Disable`, `acsc_DisableM`, `acsc_DisableAll`, `acsc_WaitMotorEnabled` |
| 位置查询 | `acsc_GetFPosition`（反馈位置）, `acsc_ReadReal`, `acsc_ReadInteger`, `acsc_WriteReal`（读写控制器变量，如软限位 SRLIMIT） |
| 状态查询 | `acsc_GetAxisState`, `acsc_GetMotorState`, `acsc_GetTimeout` |
| 停止 | `acsc_Halt`, `acsc_HaltM` |
| 错误处理 | `acsc_GetLastError`, `acsc_GetErrorString` |
| 急停 | `acsc_RegisterEmergencyStop`, `acsc_UnregisterEmergencyStop` |
| 故障清除 | `acsc_FaultClearM` |
| 控制器程序(Buffers) | `acsc_RunBuffer`（启动 Buffer 2 做初始化/回零流程）, `acsc_WaitProgramEnd`, `acsc_StopBuffer` |
| 任意 ACSPL+ 命令 | `acsc_Command` |

### 典型流程
1. `acsc_OpenCommEthernetTCP(ip, 701)` 建连
2. `acsc_RunBuffer(2)` 运行控制器内预置的初始化 Buffer，`acsc_WaitProgramEnd` 等其完成
3. `acsc_EnableM` 使能轴 → `acsc_ToPointM` 发目标 → `acsc_WaitMotionEnd` 等待到位
4. `acsc_GetFPosition` 读实际位置校验

## 二、PI GCS2（Physik Instrumente 精密运动台）

### 通信方式
当前实际使用 **USB**；代码里预留了三种连接（`PIController::OpenConnection`）：
- `PI_EnumerateUSB` + `PI_ConnectUSB`（当前默认，按控制器型号如 "C884" 枚举）
- `PI_ConnectRS232`(COM 口, 115200 波特)
- `PI_ConnectTCPIP`(主机名, **端口 50000**)

连接返回整型 ID，后续 API 均传 `ID + 轴名(如 "1")`。

### 使用到的功能（对照 `MLPIController1D`）

| 功能 | 用到的 API |
|---|---|
| 连接管理 | `PI_EnumerateUSB`, `PI_ConnectUSB`, `PI_ConnectRS232`, `PI_ConnectTCPIP`, `PI_CloseConnection`, `PI_IsConnected` |
| 伺服开关 | `PI_SVO` |
| 运动（单轴） | `PI_MOV`(绝对), `PI_MVR`(相对), `PI_GOH`(回零), `PI_HLT`( halt ) |
| 回零/寻参 | `PI_FNL`(向负限位), `PI_FPL`(向正限位), `PI_FRF`(寻参考), `PI_qFRF`(查询是否已参考), `PI_IsControllerReady` |
| 速度 | `PI_VEL`(设置), `PI_qVEL`(查询) |
| 状态 | `PI_IsMoving`, `PI_qPOS`(查询位置) |
| 错误 | `PI_GetError`, `PI_TranslateError` |
| 调试辅助 | `PI_InterfaceSetupDlg`(弹出厂家连接对话框) |

### 典型流程
1. `PI_EnumerateUSB` 找控制器 → `PI_ConnectUSB` 得 ID
2. `PI_SVO` 开伺服 → 回零三选一：`PI_FNL` / `PI_FPL` / `PI_FRF`，轮询 `PI_qFRF` 确认
3. `PI_MOV` / `PI_MVR` 发目标 → 轮询 `PI_IsMoving` 直到停止
4. `PI_qPOS` 读实际位置

## 工程集成要点

- **VS 链接**：把 `*_x64.lib` 加进 `链接器→输入→附加依赖项`，对应目录加进 `库目录`；`*.h` 加进 `包含目录`。x64 工程务必链接 `_x64` 的 lib/dll。
- **运行时**：`ACSCL_x64.dll` + `WibuCm64.dll`（或 `PI_GCS2_DLL_x64.dll`）放到 exe 同目录或 PATH 中。
- **授权**：ACS 库带 Wibu 授权校验，目标机器需要有对应的授权/加密狗，否则 `acsc_OpenCommEthernetTCP` 会失败。
- **线程**：`acsc_` 函数非线程安全（同一句柄建议单线程或加锁）；插件里用独立线程轮询 `PI_IsMoving`/`acsc_GetMotorState` 做状态回调。
- **全部运动均为单轴 PTP 或多轴联动 PTP**，未使用直线/圆弧插补（无 `LINEAR`/轨迹功能调用）。
