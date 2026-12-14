# Install script for directory: C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "C:/Program Files/Halcon_Motion")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/help" TYPE FILE FILES
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/help/operators_en_US.idx"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/help/operators_en_US.key"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/help/operators_en_US.num"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/help/operators_en_US.ref"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/help/operators_en_US.sta"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/doc/html/reference" TYPE FILE FILES
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/index.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/index_by_name.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/index_classes.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_GetLibraryVersion.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_Open.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_Close.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_ToPoint.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_ToPointM.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_WaitMotionEnd.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_Halt.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_HaltM.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_SetVelocity.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_GetVelocity.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_Enable.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_EnableM.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_Disable.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_DisableM.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_DisableAll.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_WaitMotorEnabled.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_GetFPosition.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_GetAxisState.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_GetMotorState.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_GetTimeout.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_SysInfo.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_ReadReal.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_ReadInteger.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_WriteReal.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_RunBuffer.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_StopBuffer.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_WaitProgramEnd.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_FaultClearM.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_RegisterEmergencyStop.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_UnregisterEmergencyStop.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_Command.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_Transaction.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Acs_GetErrorString.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_EnumerateUsb.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_OpenUsb.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Close.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_OpenRs232.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_OpenTcp.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_IsConnected.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Svo.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Mov.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Mvr.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Goh.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Hlt.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Fnl.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Fpl.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Frf.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_QFrf.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_IsControllerReady.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_Vel.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_QVel.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_IsMoving.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Pi_QPos.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_SetSimulations.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_EnumerateDevices.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_GetDeviceInfo.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_Open.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_Close.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_CheckConnection.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_GetHardwareInfo.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_StartPolling.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_StopPolling.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_EnableChannel.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_Home.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_SetVelParams.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_GetVelParams.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_MoveToPosition.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_MoveRelative.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_Stop.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_GetPosition.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_GetStatusBits.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_GetNextMessage.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/Kinesis_ClearMessageQueue.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/HMOTION.html"
    "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/doc/html/reference/toc_userextensions.html"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motion.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motion.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/MinSizeRel/Halcon_Motion.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/RelWithDebInfo/Halcon_Motion.lib")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motion.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motion.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/MinSizeRel/Halcon_Motion.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/RelWithDebInfo/Halcon_Motion.dll")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motionc.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motionc.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/MinSizeRel/Halcon_Motionc.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/RelWithDebInfo/Halcon_Motionc.lib")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motionc.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motionc.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/MinSizeRel/Halcon_Motionc.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/RelWithDebInfo/Halcon_Motionc.dll")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/include" TYPE FILE FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/HCHalcon_Motion.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motioncpp.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motioncpp.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/MinSizeRel/Halcon_Motioncpp.lib")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/lib/x64-win64" TYPE STATIC_LIBRARY OPTIONAL FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/RelWithDebInfo/Halcon_Motioncpp.lib")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motioncpp.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/Halcon_Motioncpp.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/MinSizeRel/Halcon_Motioncpp.dll")
  elseif(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/bin/x64-win64" TYPE SHARED_LIBRARY FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/bin/RelWithDebInfo/Halcon_Motioncpp.dll")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/Halcon_Motion/include" TYPE FILE FILES "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/HCPPHalcon_Motion.h")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
if(CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_COMPONENT MATCHES "^[a-zA-Z0-9_.+-]+$")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
  else()
    string(MD5 CMAKE_INST_COMP_HASH "${CMAKE_INSTALL_COMPONENT}")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INST_COMP_HASH}.txt")
    unset(CMAKE_INST_COMP_HASH)
  endif()
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "C:/Users/haoyu.yang/Desktop/source/Halcon_Extension/Halcon_Motion/build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
