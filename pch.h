// pch.h : precompiled header file
/// @file pch.h
/// @brief Precompiled header file for the Owner-Draw Menu Demo.
/// @details Includes common headers that are rarely changed to speed up compilation.
///          This file must be included first in all .cpp files.
#pragma once

// Target Windows 10 (required for Per-Monitor V2 DPI support and related APIs)
#include <WinSDKVer.h>
#define _WIN32_WINNT 0x0A00  ///< Windows 10 minimum version
#include <SDKDDKVer.h>

// Exclude rarely-used stuff from Windows headers
#define VC_EXTRALEAN
#define WIN32_LEAN_AND_MEAN

#include <afxwin.h>   ///< MFC core and standard components
#include <afxext.h>   ///< MFC extensions
