# Halcon_Motion

HALCON 扩展包：运动控制（电机）控制算子，基于厂家原生 SDK 薄封装（1:1 映射 C API，不发明新语义）。

| 模块 | 厂家 / 控制器 | 通信 | 头文件 / 库 | 句柄 TAG |
|---|---|---|---|---|
| `Acs_*` | ACS SPiiPlus 运动控制器 | Ethernet TCP（默认端口 701） | `3rd/Motion/ACS_SPiiPlus/ACSC.h` + `ACSCL_x64.LIB` | `0xC0FFEF10`（AcsController） |
| `Pi_*` | Physik Instrumente GCS2（如 C-884） | USB（预留 RS232 / TCP:50000） | `3rd/Motion/PI_GCS2/PI_GCS2_DLL.h` + `PI_GCS2_DLL_x64.lib` | `0xC0FFEF11`（PiController） |

第三方库来源：`C:\Users\haoyu.yang\Desktop\MotionLib`（已拷贝进 `3rd/Motion/`，包目录自包含）。

## 目录结构

```
Halcon_Motion/
├── CMakeLists.txt          # HALCON_AddExtensionPackage 整包构建
├── 3rd/Motion/             # 厂家 SDK（头 + 导入库 + 运行库 DLL）
├── def/                    # 每模块一个 DEF（Halcon_ACS.def / Halcon_PI.def）
├── include/                # 每模块一个头（算子声明 + 句柄 TAG/SEM_TYPE）
├── source/                 # supply 层（Halcon_ACS.cpp / Halcon_PI.cpp）+ CH 包装（Halcon_Motion.c）
├── examples/               # hrun 例程
├── help/                   # 算子签名数据库（构建时 POST_BUILD 同步）
├── doc/html/               # HTML 帮助（hcomp -R 生成）
└── bin/                    # 构建产物 + 三方运行库（自动拷贝）
```

## 构建

```powershell
# 任意 cmake >= 3.20（VS 2019 生成器，与 Halcon_Hik 一致）
cmake -B build -S . -G "Visual Studio 16 2019" -A x64
cmake --build build --config Release
```

产物：`bin/Halcon_Motion.dll`、`bin/Halcon_Motionc.dll`、`bin/Halcon_Motioncpp.dll` + 三方运行库
（`ACSCL_x64.dll`、`WibuCm64.dll`、`PI_GCS2_DLL_x64.dll` 由 POST_BUILD 自动拷入 `bin/`）。

## 激活

```
HALCONEXTENSIONS = C:\Users\haoyu.yang\Desktop\source\Halcon_Extension\Halcon_Motion
```
（反斜杠路径；改后重开 HDevelop / 终端。）

## 算子一览

薄封装 1:1 映射厂商 C API：参数名/个数/顺序照抄，`ACSC_WAITBLOCK*` 统一传 NULL（同步语义）。
ACS 轴列表传整数 tuple（supply 转成厂商约定的 -1 结尾数组），PI 轴名传厂商原格式字符串（`'1'` / `'1 2'`）。

### ACS 模块（`def/Halcon_ACS.def`，33 个算子）

| 算子 | 厂商 API | 说明 |
|---|---|---|
| `Acs_GetLibraryVersion(:: : Version)` | `acsc_GetLibraryVersion` | 查厂商库版本号（免硬件，自检用） |
| `Acs_Open(:: IpAddress, Port : AcsHandle)` | `acsc_OpenCommEthernetTCP` | 连接控制器，默认端口 701 |
| `Acs_Close(:: AcsHandle)` | `acsc_CloseComm` | 断开并释放句柄（析构自动兜底） |
| `Acs_ToPoint(:: AcsHandle, Flags, Axis, Point)` | `acsc_ToPoint` | 单轴点到点（Flags：0=绝对，2=相对） |
| `Acs_ToPointM(:: AcsHandle, Flags, Axes, Point)` | `acsc_ToPointM` | 多轴联动点到点（Axes/Point 等长 tuple） |
| `Acs_WaitMotionEnd(:: AcsHandle, Axis, Timeout)` | `acsc_WaitMotionEnd` | 等待运动完成（Timeout ms，-1 无限） |
| `Acs_Halt(:: AcsHandle, Axis)` | `acsc_Halt` | 单轴减速停止 |
| `Acs_HaltM(:: AcsHandle, Axes)` | `acsc_HaltM` | 多轴减速停止 |
| `Acs_SetVelocity(:: AcsHandle, Axis, Velocity)` | `acsc_SetVelocity` | 设置单轴速度 |
| `Acs_GetVelocity(:: AcsHandle, Axis : Velocity)` | `acsc_GetVelocity` | 查询单轴速度 |
| `Acs_Enable(:: AcsHandle, Axis)` | `acsc_Enable` | 使能单轴 |
| `Acs_EnableM(:: AcsHandle, Axes)` | `acsc_EnableM` | 多轴使能 |
| `Acs_Disable(:: AcsHandle, Axis)` | `acsc_Disable` | 下使能单轴 |
| `Acs_DisableM(:: AcsHandle, Axes)` | `acsc_DisableM` | 多轴下使能 |
| `Acs_DisableAll(:: AcsHandle)` | `acsc_DisableAll` | 全部轴下使能 |
| `Acs_WaitMotorEnabled(:: AcsHandle, Axis, State, Timeout)` | `acsc_WaitMotorEnabled` | 等待使能/下使能完成 |
| `Acs_GetFPosition(:: AcsHandle, Axis : FPosition)` | `acsc_GetFPosition` | 反馈位置 |
| `Acs_GetAxisState(:: AcsHandle, Axis : State)` | `acsc_GetAxisState` | 轴状态字 |
| `Acs_GetMotorState(:: AcsHandle, Axis : State)` | `acsc_GetMotorState` | 电机状态字 |
| `Acs_GetTimeout(:: AcsHandle : Timeout)` | `acsc_GetTimeout` | 查询连接超时（ms） |
| `Acs_SysInfo(:: AcsHandle, Key : Value)` | `acsc_SysInfo` | 系统信息（Key 0-17） |
| `Acs_ReadReal(:: AcsHandle, NBuf, Var, From1, To1, From2, To2 : Values)` | `acsc_ReadReal` | 读实数变量（区间全 -1=标量） |
| `Acs_ReadInteger(:: AcsHandle, NBuf, Var, From1, To1, From2, To2 : Values)` | `acsc_ReadInteger` | 读整数变量 |
| `Acs_WriteReal(:: AcsHandle, NBuf, Var, From1, To1, From2, To2, Values)` | `acsc_WriteReal` | 写实数变量（如 SRLIMIT 软限位） |
| `Acs_RunBuffer(:: AcsHandle, Buffer, Label)` | `acsc_RunBuffer` | 启动 Buffer 程序（Label 空=从头运行） |
| `Acs_StopBuffer(:: AcsHandle, Buffer)` | `acsc_StopBuffer` | 停止 Buffer 程序 |
| `Acs_WaitProgramEnd(:: AcsHandle, Buffer, Timeout)` | `acsc_WaitProgramEnd` | 等 Buffer 程序结束 |
| `Acs_FaultClearM(:: AcsHandle, Axes)` | `acsc_FaultClearM` | 清除多轴驱动故障 |
| `Acs_RegisterEmergencyStop(:: : )` | `acsc_RegisterEmergencyStop` | 注册进程级急停处理 |
| `Acs_UnregisterEmergencyStop(:: : )` | `acsc_UnregisterEmergencyStop` | 注销急停处理 |
| `Acs_Command(:: AcsHandle, Command)` | `acsc_Command` | 发送任意 ACSPL+ 命令 |
| `Acs_Transaction(:: AcsHandle, Request : Reply)` | `acsc_Transaction` | 发送查询命令并接收应答 |
| `Acs_GetErrorString(:: AcsHandle, ErrorCode : ErrorString)` | `acsc_GetErrorString` | 错误码翻译为文本 |

### PI 模块（`def/Halcon_PI.def`，20 个算子）

| 算子 | 厂商 API | 说明 |
|---|---|---|
| `Pi_EnumerateUsb(:: Filter : Descriptions)` | `PI_EnumerateUSB` | 枚举 USB 控制器（免连接） |
| `Pi_OpenUsb(:: Description : PiHandle)` | `PI_ConnectUSB` | 按描述串连接 |
| `Pi_OpenRs232(:: PortNr, BaudRate : PiHandle)` | `PI_ConnectRS232` | COM 口连接（默认 115200） |
| `Pi_OpenTcp(:: Hostname, Port : PiHandle)` | `PI_ConnectTCPIP` | TCP 连接（默认端口 50000） |
| `Pi_Close(:: PiHandle)` | `PI_CloseConnection` | 断开并释放句柄（析构自动兜底） |
| `Pi_IsConnected(:: PiHandle : IsConnected)` | `PI_IsConnected` | 连接状态 |
| `Pi_Svo(:: PiHandle, Axes, ServoOn)` | `PI_SVO` | 伺服开关（0/1 tuple，长度=轴数） |
| `Pi_Mov(:: PiHandle, Axes, Positions)` | `PI_MOV` | 绝对运动 |
| `Pi_Mvr(:: PiHandle, Axes, Positions)` | `PI_MVR` | 相对运动 |
| `Pi_Goh(:: PiHandle, Axes)` | `PI_GOH` | 回零 |
| `Pi_Hlt(:: PiHandle, Axes)` | `PI_HLT` | 减速停止 |
| `Pi_Fnl(:: PiHandle, Axes)` | `PI_FNL` | 向负限位寻参 |
| `Pi_Fpl(:: PiHandle, Axes)` | `PI_FPL` | 向正限位寻参 |
| `Pi_Frf(:: PiHandle, Axes)` | `PI_FRF` | 寻参考点 |
| `Pi_QFrf(:: PiHandle, Axes : Referenced)` | `PI_qFRF` | 查询寻参状态 |
| `Pi_IsControllerReady(:: PiHandle : Ready)` | `PI_IsControllerReady` | 控制器就绪 |
| `Pi_Vel(:: PiHandle, Axes, Velocity)` | `PI_VEL` | 设置速度 |
| `Pi_QVel(:: PiHandle, Axes : Velocity)` | `PI_qVEL` | 查询速度 |
| `Pi_IsMoving(:: PiHandle, Axes : IsMoving)` | `PI_IsMoving` | 运动中状态 |
| `Pi_QPos(:: PiHandle, Axes : Positions)` | `PI_qPOS` | 查询位置 |

刻意不暴露：`PI_InterfaceSetupDlg`（GUI 弹窗不适合算子场景）；`acsc_GetLastError` / `PI_GetError`
/ `PI_TranslateError` 已内置于错误通路（厂商错误文本自动挂到 31000，经 `get_extended_error_info` 可查）。

## 错误码

| 码 | 含义 |
|---|---|
| `31000` | 厂商调用失败，详细文本经 `HSetExtendedErrorInfo` 挂接（HDevelop 报错详情 / `get_extended_error_info` 可查） |
| `31001` / `31002` | supply 层 C++ 异常（`std::exception` / 未知异常） |
| `31003` | tuple 长度与轴数（或变量区间元素数）不符 |

## 设计与排错记录

### vendor DLL 为什么用 delay-load（重要）

`ACSCL_x64.dll` / `PI_GCS2_DLL_x64.dll` 最初按 Halcon_Hik 惯例**静态导入**，结果 hrun 加载
`Halcon_Motion.dll` 时报 **Error# 8600（H_ERR_DLOPEN）** 并弹窗阻塞；同一目录用 PowerShell
`LoadLibrary`/`LoadLibraryEx`（含各种 flag、预载 halcon.dll 家族）全部能加载，仅 hrun 进程内失败。
改为 `/DELAYLOAD` 后 hrun 加载正常。结论：**vendor 库不要静态导入**，让包 DLL 先加载、首次调用
算子时再装载 vendor 库。

delay-load 默认按「exe 目录 → 系统 → PATH」解析、不认包目录，故 supply 里加了失败钩子
（`__pfnDliFailureHook2`，定义在 `source/Halcon_ACS.cpp`，整个 DLL 的 delay 导入共用）：
加载失败时从**本 DLL 所在目录**（包 `bin/`）按全路径装载，保持包目录自包含。

### 厂商 API 行为实测记录（2026-12，对真机 10.0.0.100 ACS 控制器核实）

- **`acsc_GetErrorString` 返回约定特殊**：非零 = 找到错误串（`Received` = 长度），0 = 错误码不在表中
  （其它 acsc_ 函数都是 0=成功）。supply 两处（错误通路、Acs_GetErrorString）都按此约定处理，
  未知错误码输出 `ACS error <code> (no description in error table)`。
- **`acsc_Transaction` 对查询命令可能返回空应答**（本机 UMD + 控制器实测 '?FPOS(0)' 返回 0/空），
  P/Invoke 直调厂商结果一致——属厂商行为，封装保持 1:1。
- **`acsc_OpenCommEthernetTCP` 惰性连接**：对不可达 IP 也返回有效句柄，首个真正的通信才报错；
  读不存在变量等部分调用甚至静默成功（P/Invoke 直调同样 rc=0）。这些"静默成功"是厂商语义，
  封装不做额外收紧。
- `acsc_WaitMotorEnabled` 极短超时（1ms）在电机未使能时也返回 0，同样是厂商行为。

### 其它教训

- hrun 的 `-P`（pedantic）会把 `<c>` 注释行也报成 invalid program line（24.11 实测，ASCII/中文注释都一样）；
  例程里别放注释行，`-P` 才能全绿。
- DEF 里全控制参数算子即使无输出，签名也要写尾冒号：`[::AcsHandle:]`，缺冒号报
  "illegal parameter name in operator declaration"（报错信息有误导性）。
- DEF 的 handle 参数 `sem_type` 写标准值 `handle`（自定义类名会报 "unknown object class"）。

## 注意事项

- **授权**：ACS 库带 Wibu 授权校验（依赖 `WibuCm64.dll`），目标机器需有授权/加密狗，否则 `Acs_Open` 失败。
- **线程**：两家厂商库同一句柄均非线程安全，DEF 全部声明 `process_mutual: true`；后续如需并发请在 supply 内自行加锁。
- **运动模式**：厂家库均只用到单轴 PTP / 多轴联动 PTP，未用插补；后续功能按此范围设计。

## 测试

```powershell
hrun -v examples/acs_demo.hdev        # 免硬件：库版本号
hrun -v examples/pi_demo.hdev         # 免硬件：USB 枚举（有设备则连上再断开）
hrun -v examples/acs_motion_demo.hdev # 需 ACS 控制器：完整运动流程（已对真机验证）
hrun -v examples/pi_motion_demo.hdev  # 需 PI 控制器：寻参+运动流程
```

`acs_motion_demo.hdev` 已对真机（10.0.0.100）跑通：Open → RunBuffer(2) → WaitProgramEnd →
EnableM → WaitMotorEnabled → SetVelocity → ToPointM → WaitMotionEnd → GetFPosition →
ReadReal → Transaction → DisableAll → Close。
