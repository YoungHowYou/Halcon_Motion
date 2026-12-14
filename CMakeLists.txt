# CMakeLists.txt for HALCON extension package 'Halcon_Motion'
# 电机/运动控制器扩展包：ACS SPiiPlus（Ethernet TCP）+ PI GCS2（USB/RS232/TCP）
# 构建方式参考同目录 Halcon_Hik（HALCON_AddExtensionPackage）

# Option for using HALCON XL.
option(HALCON_XL "Use HALCON XL" OFF)
# .NET 接口默认关闭（骨架阶段不需要；需要时用 -DHALCON_DOTNET=ON 且 CMake>=4.1.1）
if(WIN32)
  option(HALCON_DOTNET "Build .NET support" OFF)
else()
  option(HALCON_DOTNET "Build .NET support" OFF)
endif()
if(HALCON_DOTNET)
  cmake_minimum_required(VERSION 4.1.1)
  set(_CSHARP CSharp)
else()
  cmake_minimum_required(VERSION 3.20)
endif()
if(POLICY CMP0068)
  cmake_policy(SET CMP0068 NEW)
endif()
if(POLICY CMP0091)
  cmake_policy(SET CMP0091 NEW)
endif()

project(Halcon_Motion C CXX)
set(ProjectName Halcon_Motion)

# 输出目录：Windows 输出到 bin/（禁止生成 Debug/Release 子目录）
if(WIN32)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/bin")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/bin")
else()
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib/x64-linux")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib/x64-linux")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib/x64-linux")
endif()

# Append HALCON's cmake directory to the module path (requires HALCONEXAMPLES).
file(TO_CMAKE_PATH "$ENV{HALCONEXAMPLES}" HALCONEXAMPLES)
list(APPEND CMAKE_MODULE_PATH "${HALCONEXAMPLES}/cmake")
include(UseHALCON)

HALCON_AddExtensionPackage(Halcon_Motion
  DEF_FILES
    def/Halcon_ACS.def
    def/Halcon_PI.def
    def/Halcon_Kinesis.def
  SOURCES
    source/Halcon_Motion.c
    source/Halcon_ACS.cpp
    source/Halcon_PI.cpp
    source/Halcon_Kinesis.cpp
  CHAPTERS
    userextensions
  CLASSES
    MOTION
  OPERATORS
    Acs_GetLibraryVersion
    Acs_Open
    Acs_Close
    Acs_ToPoint
    Acs_ToPointM
    Acs_WaitMotionEnd
    Acs_Halt
    Acs_HaltM
    Acs_SetVelocity
    Acs_GetVelocity
    Acs_Enable
    Acs_EnableM
    Acs_Disable
    Acs_DisableM
    Acs_DisableAll
    Acs_WaitMotorEnabled
    Acs_GetFPosition
    Acs_GetAxisState
    Acs_GetMotorState
    Acs_GetTimeout
    Acs_SysInfo
    Acs_ReadReal
    Acs_ReadInteger
    Acs_WriteReal
    Acs_RunBuffer
    Acs_StopBuffer
    Acs_WaitProgramEnd
    Acs_FaultClearM
    Acs_RegisterEmergencyStop
    Acs_UnregisterEmergencyStop
    Acs_Command
    Acs_Transaction
    Acs_GetErrorString
    Pi_EnumerateUsb
    Pi_OpenUsb
    Pi_Close
    Pi_OpenRs232
    Pi_OpenTcp
    Pi_IsConnected
    Pi_Svo
    Pi_Mov
    Pi_Mvr
    Pi_Goh
    Pi_Hlt
    Pi_Fnl
    Pi_Fpl
    Pi_Frf
    Pi_QFrf
    Pi_IsControllerReady
    Pi_Vel
    Pi_QVel
    Pi_IsMoving
    Pi_QPos
    Kinesis_SetSimulations
    Kinesis_EnumerateDevices
    Kinesis_GetDeviceInfo
    Kinesis_Open
    Kinesis_Close
    Kinesis_CheckConnection
    Kinesis_GetHardwareInfo
    Kinesis_StartPolling
    Kinesis_StopPolling
    Kinesis_EnableChannel
    Kinesis_Home
    Kinesis_SetVelParams
    Kinesis_GetVelParams
    Kinesis_MoveToPosition
    Kinesis_MoveRelative
    Kinesis_Stop
    Kinesis_GetPosition
    Kinesis_GetStatusBits
    Kinesis_GetNextMessage
    Kinesis_ClearMessageQueue
)

## 三方库：MotionLib（ACS SPiiPlus + PI GCS2，仅 Windows x64）
set(HALCON_ROOT $ENV{HALCONROOT})
set(HALCON_INCLUDE_DIR ${HALCON_ROOT}/include/halconcpp)

if(WIN32)
    set(HALCON_LIB_DIR ${HALCON_ROOT}/lib/x64-win64)
    set(HALCON_CPP_LIB ${HALCON_LIB_DIR}/halconcpp.lib)
    set(MOTION_3RD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/3rd/Motion)
    set(ACS_INC_DIR ${MOTION_3RD_DIR}/ACS_SPiiPlus)
    set(ACS_LIB ${ACS_INC_DIR}/ACSCL_x64.LIB)
    set(PI_INC_DIR ${MOTION_3RD_DIR}/PI_GCS2)
    set(PI_LIB ${PI_INC_DIR}/PI_GCS2_DLL_x64.lib)
    set(THORLABS_INC_DIR ${MOTION_3RD_DIR}/Thorlabs/Kinesis)
    set(THORLABS_LIB ${THORLABS_INC_DIR}/Thorlabs.MotionControl.IntegratedStepperMotors.lib)
    if(NOT EXISTS "${ACS_LIB}")
        message(FATAL_ERROR "ACS SPiiPlus SDK not found at ${ACS_LIB}")
    endif()
    if(NOT EXISTS "${PI_LIB}")
        message(FATAL_ERROR "PI GCS2 SDK not found at ${PI_LIB}")
    endif()
else()
    message(FATAL_ERROR "Halcon_Motion 目前仅支持 Windows x64（三方运动库只有 win64 版本）")
endif()

# 头文件（含 include/ 下全部 .h，便于 IDE 显示）
file(GLOB_RECURSE PROJECT_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")
target_sources(${ProjectName} PRIVATE ${PROJECT_HEADERS})
# def 文件只显示不参与编译
file(GLOB DEF_FILES "${CMAKE_CURRENT_SOURCE_DIR}/def/*.def")
target_sources(${ProjectName} PRIVATE ${DEF_FILES})
set_source_files_properties(${DEF_FILES} PROPERTIES
    HEADER_FILE_ONLY TRUE
)

target_include_directories(${ProjectName}
    PUBLIC
        $<BUILD_INTERFACE:${HALCON_INCLUDE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${ACS_INC_DIR}>
        $<BUILD_INTERFACE:${PI_INC_DIR}>
        $<BUILD_INTERFACE:${THORLABS_INC_DIR}>
)
target_link_libraries(${ProjectName}
    ${HALCON_CPP_LIB}
    ${ACS_LIB}
    ${PI_LIB}
    ${THORLABS_LIB}
)
if(MSVC)
    # vendor DLL 走 delay-load：包 DLL 加载时不立刻解析 ACS/PI/Wibu/Thorlabs，
    # 首次调用对应算子时才加载（hrun 下静态导入会触发 8600 加载失败）
    target_link_options(${ProjectName} PRIVATE
        /DELAYLOAD:ACSCL_x64.dll
        /DELAYLOAD:PI_GCS2_DLL_x64.dll
        /DELAYLOAD:Thorlabs.MotionControl.IntegratedStepperMotors.dll
    )
    target_link_libraries(${ProjectName} delayimp.lib)
endif()

# POST_BUILD：
# 1) help 签名数据库同步回包 help/（HALCON 校验参数个数读的是包目录 help/operators_en_US.num，
#    不同步会导致"改了签名的算子被静默跳过"，见 Halcon_SoftwarePackage 构建教训）
# 2) 三方运行库拷到 bin/，保证扩展包目录自包含（altered search path 能解析到）
if(WIN32)
    add_custom_command(TARGET ${ProjectName} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_BINARY_DIR}/help" "${CMAKE_CURRENT_SOURCE_DIR}/help"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${ACS_INC_DIR}/ACSCL_x64.dll"
            "${ACS_INC_DIR}/WibuCm64.dll"
            "${PI_INC_DIR}/PI_GCS2_DLL_x64.dll"
            "${THORLABS_INC_DIR}/Thorlabs.MotionControl.IntegratedStepperMotors.dll"
            "${THORLABS_INC_DIR}/Thorlabs.MotionControl.DeviceManager.dll"
            "${CMAKE_SOURCE_DIR}/bin"
    )
endif()

# 源文件含中文注释，MSVC 按 UTF-8 解析
if(MSVC)
    target_compile_options(${ProjectName} PRIVATE /utf-8)
endif()
