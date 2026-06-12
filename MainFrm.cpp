// MainFrm.cpp : implementation of the CMainFrame class
/// @file MainFrm.cpp
/// @brief Implementation of the CMainFrame class.
/// @details This file implements the main frame window with owner-draw menus,
///          Per-Monitor DPI awareness, and custom icon rendering.
#include "pch.h"
#include "MainFrm.h"
#include "resource.h"

IMPLEMENT_DYNAMIC(CMainFrame, CFrameWnd)

/// @brief Message map connecting Windows messages to handler methods.
BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_MEASUREITEM()
    ON_WM_DRAWITEM()
    ON_MESSAGE(WM_DPICHANGED, &CMainFrame::OnDpiChanged)
    ON_COMMAND(ID_FILE_NEW,       &CMainFrame::OnFileNew)
    ON_COMMAND(ID_FILE_OPEN,      &CMainFrame::OnFileOpen)
    ON_COMMAND(ID_FILE_SAVE,      &CMainFrame::OnFileSave)
    ON_COMMAND(ID_EDIT_CUT,       &CMainFrame::OnEditCut)
    ON_COMMAND(ID_EDIT_COPY,      &CMainFrame::OnEditCopy)
    ON_COMMAND(ID_EDIT_PASTE,     &CMainFrame::OnEditPaste)
    ON_COMMAND(ID_TOOLS_OPTIONS,  &CMainFrame::OnToolsOptions)
    ON_COMMAND(ID_HELP_ABOUT,     &CMainFrame::OnHelpAbout)
END_MESSAGE_MAP()

CMainFrame::CMainFrame()
    : m_nCurrentDpi(96)  ///< Initialize with standard 96 DPI (100% scaling)
{
}

CMainFrame::~CMainFrame()
{
}

/// @details Initializes the frame window:
///          1. Retrieves current DPI for proper scaling
///          2. Creates the menu font using system metrics
///          3. Converts all menu items to owner-draw mode
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    // Get current DPI for this window
    m_nCurrentDpi = GetCurrentDpi();

    // Create menu font using DPI-aware system parameters
    NONCLIENTMETRICS ncm = {};
    ncm.cbSize = sizeof(ncm);
    SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, m_nCurrentDpi);
    m_fontMenu.CreateFontIndirect(&ncm.lfMenuFont);

    // Convert all menu items to owner-draw
    CMenu* pMenu = GetMenu();
    if (pMenu)
    {
        ConvertMenuToOwnerDraw(pMenu);
        DrawMenuBar();
    }

    return 0;
}

/// @details Cleans up all allocated resources:
///          - Destroys all loaded icons
///          - Frees all MenuItemData structures
void CMainFrame::OnDestroy()
{
    for (auto* pItem : m_menuItems)
    {
        if (pItem->hIcon)
            DestroyIcon(pItem->hIcon);
        delete pItem;
    }
    m_menuItems.clear();

    CFrameWnd::OnDestroy();
}

/// @details Recursively processes the menu structure:
///          - For popup menus (ID == -1): Creates data without icon, recurses into submenu
///          - For regular items: Maps command ID to icon resource, loads scaled icon
///          - Skips separators (ID == 0)
///          Uses ModifyMenu with MF_OWNERDRAW to enable custom drawing.
void CMainFrame::ConvertMenuToOwnerDraw(CMenu* pMenu)
{
    if (!pMenu)
        return;

    int nIconSize = DpiScale(16);

    UINT nCount = pMenu->GetMenuItemCount();
    for (UINT i = 0; i < nCount; i++)
    {
        UINT nID = pMenu->GetMenuItemID(i);

        // Skip separators
        if (nID == 0)
            continue;

        // Handle popup/submenu items
        if (nID == (UINT)-1)
        {
            CMenu* pSubMenu = pMenu->GetSubMenu(i);

            // Get submenu title text
            CString strText;
            pMenu->GetMenuString(i, strText, MF_BYPOSITION);

            // Create item data for the submenu header (no icon for top-level)
            MenuItemData* pData = new MenuItemData();
            pData->strText = strText;
            pData->hIcon = NULL;
            pData->nCmdID = 0;
            pData->nIconResID = 0;
            m_menuItems.push_back(pData);

            // Convert to owner-draw
            pMenu->ModifyMenu(i, MF_BYPOSITION | MF_OWNERDRAW, 
                              (UINT_PTR)pSubMenu->GetSafeHmenu(), (LPCTSTR)pData);

            // Recurse into submenu
            ConvertMenuToOwnerDraw(pSubMenu);
        }
        else
        {
            // Regular menu item - map command ID to icon resource
            UINT nIconID = 0;
            switch (nID)
            {
            case ID_FILE_NEW:      nIconID = IDI_ICON_NEW;     break;
            case ID_FILE_OPEN:     nIconID = IDI_ICON_OPEN;    break;
            case ID_FILE_SAVE:     nIconID = IDI_ICON_SAVE;    break;
            case ID_EDIT_CUT:      nIconID = IDI_ICON_CUT;     break;
            case ID_EDIT_COPY:     nIconID = IDI_ICON_COPY;    break;
            case ID_EDIT_PASTE:    nIconID = IDI_ICON_PASTE;   break;
            case ID_TOOLS_OPTIONS: nIconID = IDI_ICON_OPTIONS; break;
            case ID_HELP_ABOUT:    nIconID = IDI_ICON_ABOUT;   break;
            }

            CString strText;
            pMenu->GetMenuString(i, strText, MF_BYPOSITION);

            // Create and populate item data
            MenuItemData* pData = new MenuItemData();
            pData->strText = strText;
            pData->nCmdID = nID;
            pData->nIconResID = nIconID;
            pData->hIcon = nIconID
                ? (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(nIconID),
                                   IMAGE_ICON, nIconSize, nIconSize, LR_DEFAULTCOLOR)
                : NULL;
            m_menuItems.push_back(pData);

            // Convert to owner-draw
            pMenu->ModifyMenu(i, MF_BYPOSITION | MF_OWNERDRAW, nID, (LPCTSTR)pData);
        }
    }
}

/// @brief Handles WM_MEASUREITEM to specify menu item dimensions.
/// @details Calculates the required width and height for each menu item:
///          - Top-level items: Text width only (Windows adds padding)
///          - Dropdown items: Icon area + text + accelerator gap + accelerator + margin
///          Splits text at tab character to separate label from accelerator.
void CMainFrame::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMIS)
{
    if (lpMIS->CtlType != ODT_MENU)
    {
        CFrameWnd::OnMeasureItem(nIDCtl, lpMIS);
        return;
    }

    MenuItemData* pData = reinterpret_cast<MenuItemData*>(lpMIS->itemData);
    if (!pData)
        return;

    // Measure text size using menu font
    CDC* pDC = GetDC();
    CFont* pOldFont = pDC->SelectObject(&m_fontMenu);

    // Split text and accelerator at tab character (e.g., "Open\tCtrl+O")
    CString strText = pData->strText;
    CString strAccel;
    int nTabPos = strText.Find(_T('\t'));
    if (nTabPos >= 0)
    {
        strAccel = strText.Mid(nTabPos + 1);
        strText = strText.Left(nTabPos);
    }

    CSize szText = pDC->GetTextExtent(strText);
    CSize szAccel = strAccel.IsEmpty() ? CSize(0, 0) : pDC->GetTextExtent(strAccel);

    pDC->SelectObject(pOldFont);
    ReleaseDC(pDC);

    // Determine if this is a top-level menu bar item (no command ID, no icon)
    BOOL bIsTopLevel = (pData->nCmdID == 0 && pData->hIcon == NULL);

    if (bIsTopLevel)
    {
        // Top-level menu bar items: minimal size, Windows adds its own padding
        lpMIS->itemWidth = szText.cx;
        lpMIS->itemHeight = szText.cy;
    }
    else
    {
        // Dropdown menu items with full layout
        const int cxIcon = DpiScale(20);      ///< Icon area (16px icon + 4px margin)
        const int cyIcon = DpiScale(20);      ///< Minimum height for icon
        const int cxMargin = DpiScale(8);     ///< Right margin
        const int cxAccelGap = strAccel.IsEmpty() ? 0 : DpiScale(20);  ///< Gap before accelerator

        lpMIS->itemWidth = cxIcon + szText.cx + cxAccelGap + szAccel.cx + cxMargin;
        lpMIS->itemHeight = max((int)szText.cy + DpiScale(4), cyIcon);
    }
}

/// @brief Handles WM_DRAWITEM to render menu items.
/// @details Performs custom rendering of each menu item:
///          1. Fills background (highlight color if selected)
///          2. Draws icon (dropdown items only)
///          3. Draws text (left-aligned) and accelerator (right-aligned)
///          4. Draws selection border if item is selected
///          Uses TRANSPARENT background mode to prevent text background artifacts.
void CMainFrame::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDIS)
{
    if (lpDIS->CtlType != ODT_MENU)
    {
        CFrameWnd::OnDrawItem(nIDCtl, lpDIS);
        return;
    }

    MenuItemData* pData = reinterpret_cast<MenuItemData*>(lpDIS->itemData);
    if (!pData)
        return;

    CDC dc;
    dc.Attach(lpDIS->hDC);

    CRect rcItem(lpDIS->rcItem);
    BOOL bSelected = (lpDIS->itemState & ODS_SELECTED);
    BOOL bDisabled = (lpDIS->itemState & (ODS_GRAYED | ODS_DISABLED));

    // Determine if this is a top-level menu bar item
    BOOL bIsTopLevel = (pData->nCmdID == 0 && pData->hIcon == NULL);

    // DPI-scaled layout constants
    const int nIconSize = DpiScale(16);
    const int cxIconArea = DpiScale(20);
    const int cxTextGap = DpiScale(4);

    // Step 1: Fill background based on selection state
    COLORREF clrBk, clrText;
    if (bSelected)
    {
        clrBk = GetSysColor(COLOR_HIGHLIGHT);
        clrText = GetSysColor(COLOR_HIGHLIGHTTEXT);
    }
    else
    {
        clrBk = GetSysColor(COLOR_MENU);
        clrText = GetSysColor(COLOR_MENUTEXT);
    }

    if (bDisabled)
        clrText = GetSysColor(COLOR_GRAYTEXT);

    dc.FillSolidRect(rcItem, clrBk);

    // Step 2: Draw icon (dropdown items only)
    if (!bIsTopLevel && pData->hIcon)
    {
        int iconX = rcItem.left + (cxIconArea - nIconSize) / 2;
        int iconY = rcItem.top + (rcItem.Height() - nIconSize) / 2;
        DrawIconEx(dc.GetSafeHdc(), iconX, iconY, pData->hIcon,
                   nIconSize, nIconSize, 0, NULL, DI_NORMAL);
    }

    // Step 3: Draw text
    CRect rcText = rcItem;
    if (bIsTopLevel)
    {
        // Top-level: use full rect, Windows handles padding
    }
    else
    {
        // Dropdown: offset for icon area
        rcText.left += cxIconArea + cxTextGap;
        rcText.right -= cxTextGap;
    }

    dc.SetBkMode(TRANSPARENT);  ///< Critical: prevents opaque text background
    dc.SetTextColor(clrText);

    CFont* pOldFont = dc.SelectObject(&m_fontMenu);

    // Split text and accelerator at tab character
    CString strText = pData->strText;
    CString strAccel;
    int nTabPos = strText.Find(_T('\t'));
    if (nTabPos >= 0)
    {
        strAccel = strText.Mid(nTabPos + 1);
        strText = strText.Left(nTabPos);
    }

    if (bIsTopLevel)
    {
        // Top-level: center text horizontally
        dc.DrawText(strText, rcText, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    else
    {
        // Dropdown: text on left, accelerator on right
        dc.DrawText(strText, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

        if (!strAccel.IsEmpty())
        {
            dc.DrawText(strAccel, rcText, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        }
    }

    dc.SelectObject(pOldFont);

    // Step 4: Draw selection border
    if (bSelected)
    {
        CBrush brFrame(GetSysColor(COLOR_MENUHILIGHT));
        dc.FrameRect(rcItem, &brFrame);
    }

    dc.Detach();
}

/// @brief Handles WM_DPICHANGED when window moves to a monitor with different DPI.
/// @details Updates all DPI-dependent resources and resizes the window to the
///          suggested rectangle provided by Windows to maintain visual consistency.
LRESULT CMainFrame::OnDpiChanged(WPARAM wParam, LPARAM lParam)
{
    UINT nNewDpi = HIWORD(wParam);

    if (nNewDpi != m_nCurrentDpi)
    {
        m_nCurrentDpi = nNewDpi;
        UpdateForDpi(nNewDpi);
    }

    // Resize window to suggested rectangle for new DPI
    RECT* pRect = reinterpret_cast<RECT*>(lParam);
    if (pRect)
    {
        SetWindowPos(NULL, pRect->left, pRect->top,
                     pRect->right - pRect->left, pRect->bottom - pRect->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }

    return 0;
}

/// @brief Updates all DPI-dependent resources for a new DPI value.
/// @details Recreates the menu font using DPI-aware system metrics and
///          reloads all icons at the appropriate size for the new DPI.
void CMainFrame::UpdateForDpi(UINT nDpi)
{
    // Recreate menu font for new DPI
    if (m_fontMenu.GetSafeHandle())
        m_fontMenu.DeleteObject();

    NONCLIENTMETRICS ncm = {};
    ncm.cbSize = sizeof(ncm);
    SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, nDpi);
    m_fontMenu.CreateFontIndirect(&ncm.lfMenuFont);

    // Reload icons at new scaled size
    ReloadIcons();

    // Force menu to remeasure all items
    DrawMenuBar();
}

/// @brief Reloads all menu icons at the current DPI scale.
/// @details Iterates through all menu items, destroys existing icons,
///          and loads new icons at the DPI-scaled size (e.g., 24x24 at 150% DPI).
void CMainFrame::ReloadIcons()
{
    int nIconSize = DpiScale(16);

    for (auto* pItem : m_menuItems)
    {
        if (pItem->nIconResID != 0)
        {
            // Destroy old icon to prevent resource leak
            if (pItem->hIcon)
                DestroyIcon(pItem->hIcon);

            // Load new icon at DPI-scaled size
            pItem->hIcon = (HICON)LoadImage(
                AfxGetInstanceHandle(),
                MAKEINTRESOURCE(pItem->nIconResID),
                IMAGE_ICON, nIconSize, nIconSize, LR_DEFAULTCOLOR);
        }
    }
}

/// @brief Scales a pixel value from 96 DPI (100%) to current DPI.
/// @param value The value at standard 96 DPI.
/// @return The scaled value for current DPI using MulDiv for precision.
/// @example At 144 DPI (150%): DpiScale(16) returns 24
int CMainFrame::DpiScale(int value) const
{
    return MulDiv(value, m_nCurrentDpi, 96);
}

/// @brief Gets the current DPI for this window.
/// @details Uses GetDpiForWindow on Windows 10 1607+ for per-monitor DPI.
///          Falls back to system DPI via GetDeviceCaps on older systems.
/// @return The DPI value (96 = 100%, 120 = 125%, 144 = 150%, 192 = 200%).
UINT CMainFrame::GetCurrentDpi() const
{
    // Try GetDpiForWindow (Windows 10 version 1607 and later)
    typedef UINT(WINAPI* PFN_GetDpiForWindow)(HWND);
    static PFN_GetDpiForWindow pfnGetDpiForWindow = nullptr;
    static bool bInitialized = false;

    if (!bInitialized)
    {
        HMODULE hUser32 = GetModuleHandle(_T("user32.dll"));
        if (hUser32)
            pfnGetDpiForWindow = (PFN_GetDpiForWindow)GetProcAddress(hUser32, "GetDpiForWindow");
        bInitialized = true;
    }

    if (pfnGetDpiForWindow && m_hWnd)
        return pfnGetDpiForWindow(m_hWnd);

    // Fallback: get system DPI from screen DC
    HDC hdc = ::GetDC(NULL);
    int dpi = GetDeviceCaps(hdc, LOGPIXELSX);
    ::ReleaseDC(NULL, hdc);
    return dpi;
}
