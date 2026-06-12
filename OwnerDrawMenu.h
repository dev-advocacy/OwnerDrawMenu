/// @file OwnerDrawMenu.h
/// @brief Application class declaration for the Owner-Draw Menu Demo.
/// @details Defines the COwnerDrawMenuApp class derived from CWinApp.
#pragma once

#ifndef __AFXWIN_H__
#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"

/// @class COwnerDrawMenuApp
/// @brief The MFC application class for this demo.
/// @details Handles application initialization and creates the main frame window.
class COwnerDrawMenuApp : public CWinApp
{
public:
    /// @brief Default constructor.
    COwnerDrawMenuApp();

    /// @brief Initializes the application instance.
    /// @return TRUE if successful, FALSE otherwise.
    virtual BOOL InitInstance();

    DECLARE_MESSAGE_MAP()
};

/// @brief Global application object instance.
extern COwnerDrawMenuApp theApp;
