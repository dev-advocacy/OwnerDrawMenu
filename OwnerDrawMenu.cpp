// OwnerDrawMenu.cpp : Defines the class behaviors for the application.
/// @file OwnerDrawMenu.cpp
/// @brief Application class implementation for the Owner-Draw Menu Demo.
/// @details Defines the MFC application object and initialization logic,
///          including programmatic High DPI awareness setup.
#include "pch.h"
#include "OwnerDrawMenu.h"
#include "MainFrm.h"

/// @brief Enables Per-Monitor V2 DPI awareness programmatically.
/// @details Attempts to set the highest level of DPI awareness available:
///          1. First tries SetProcessDpiAwarenessContext for Per-Monitor V2 (Windows 10 1703+)
///          2. Falls back to SetProcessDpiAwareness for Per-Monitor V1 (Windows 8.1+)
///          This function is called before any windows are created.
/// @note This is a fallback mechanism; the primary DPI awareness is set via manifest.
static void EnableHighDpiSupport()
{
    // Try SetProcessDpiAwarenessContext (Windows 10 version 1703 and later)
    typedef BOOL(WINAPI* PFN_SetProcessDpiAwarenessContext)(DPI_AWARENESS_CONTEXT);
    HMODULE hUser32 = GetModuleHandle(_T("user32.dll"));
    if (hUser32)
    {
        auto pfn = (PFN_SetProcessDpiAwarenessContext)GetProcAddress(hUser32, "SetProcessDpiAwarenessContext");
        if (pfn && pfn(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))
            return;
    }

    // Fallback: SetProcessDpiAwareness (Windows 8.1 and later)
    typedef HRESULT(WINAPI* PFN_SetProcessDpiAwareness)(int);
    HMODULE hShcore = LoadLibrary(_T("shcore.dll"));
    if (hShcore)
    {
        auto pfn = (PFN_SetProcessDpiAwareness)GetProcAddress(hShcore, "SetProcessDpiAwareness");
        if (pfn)
            pfn(2);  // PROCESS_PER_MONITOR_DPI_AWARE = 2
        FreeLibrary(hShcore);
    }
}

/// @brief The one and only application object.
COwnerDrawMenuApp theApp;

BEGIN_MESSAGE_MAP(COwnerDrawMenuApp, CWinApp)
END_MESSAGE_MAP()

/// @brief Default constructor.
COwnerDrawMenuApp::COwnerDrawMenuApp()
{
}

/// @brief Initializes the application instance.
/// @details Creates the main frame window and displays it.
///          The frame window handles menu conversion to owner-draw.
/// @return TRUE if initialization succeeds, FALSE otherwise.
BOOL COwnerDrawMenuApp::InitInstance()
{
    CWinApp::InitInstance();

    // Create the main frame window (SDI application)
    CMainFrame* pFrame = new CMainFrame();
    if (!pFrame->LoadFrame(IDR_MAINFRAME))
        return FALSE;

    m_pMainWnd = pFrame;
    pFrame->ShowWindow(SW_SHOW);
    pFrame->UpdateWindow();
    return TRUE;
}
