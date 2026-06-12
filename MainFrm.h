// MainFrm.h : interface of the CMainFrame class
/// @file MainFrm.h
/// @brief Main frame window class for the Owner-Draw Menu Demo application.
/// @details This file contains the CMainFrame class declaration which implements
///          custom owner-draw menus with icon support and Per-Monitor DPI awareness.
#pragma once

#include <vector>

/// @struct MenuItemData
/// @brief Holds per-menu-item data for owner-draw rendering.
/// @details This structure stores all information needed to render a single
///          menu item, including its text, icon, and command identifier.
struct MenuItemData
{
    CString strText;     ///< Menu item label text (may include tab and accelerator)
    HICON   hIcon;       ///< Icon handle, scaled to current DPI (nullptr for top-level menus)
    UINT    nCmdID;      ///< Command ID (0 for popup/submenu items)
    UINT    nIconResID;  ///< Icon resource ID for reloading on DPI change
};

/// @class CMainFrame
/// @brief Main application frame window with owner-draw menu support.
/// @details Implements a single-document interface (SDI) frame window that
///          converts standard menus to owner-draw for custom rendering with
///          icons. Supports Per-Monitor V2 DPI awareness for proper scaling
///          when moving between monitors with different DPI settings.
class CMainFrame : public CFrameWnd
{
public:
    /// @brief Default constructor.
    CMainFrame();

    /// @brief Destructor.
    virtual ~CMainFrame();

protected:
    DECLARE_MESSAGE_MAP()
    DECLARE_DYNAMIC(CMainFrame)

    /// @brief Handles WM_CREATE message.
    /// @param lpCreateStruct Pointer to creation parameters.
    /// @return 0 on success, -1 on failure.
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

    /// @brief Handles WM_DESTROY message, cleans up resources.
    afx_msg void OnDestroy();

    /// @brief Handles WM_MEASUREITEM for owner-draw menus.
    /// @param nIDCtl Control identifier.
    /// @param lpMIS Pointer to MEASUREITEMSTRUCT to fill with item dimensions.
    afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMIS);

    /// @brief Handles WM_DRAWITEM for owner-draw menus.
    /// @param nIDCtl Control identifier.
    /// @param lpDIS Pointer to DRAWITEMSTRUCT with drawing context and state.
    afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDIS);

    /// @brief Handles WM_DPICHANGED when window moves to a different DPI monitor.
    /// @param wParam LOWORD=new X-axis DPI, HIWORD=new Y-axis DPI.
    /// @param lParam Pointer to suggested new window rectangle.
    /// @return Always returns 0.
    afx_msg LRESULT OnDpiChanged(WPARAM wParam, LPARAM lParam);

    // Command handlers (placeholder implementations)
    afx_msg void OnFileNew()      { AfxMessageBox(_T("File > New")); }
    afx_msg void OnFileOpen()     { AfxMessageBox(_T("File > Open")); }
    afx_msg void OnFileSave()     { AfxMessageBox(_T("File > Save")); }
    afx_msg void OnEditCut()      { AfxMessageBox(_T("Edit > Cut")); }
    afx_msg void OnEditCopy()     { AfxMessageBox(_T("Edit > Copy")); }
    afx_msg void OnEditPaste()    { AfxMessageBox(_T("Edit > Paste")); }
    afx_msg void OnToolsOptions() { AfxMessageBox(_T("Tools > Options")); }
    afx_msg void OnHelpAbout()    { AfxMessageBox(_T("OwnerDraw Menu Demo\n\nMFC SDI Example")); }

private:
    /// @brief Recursively converts all menu items to owner-draw.
    /// @param pMenu Pointer to the menu to convert.
    /// @details Iterates through all items in the menu, creates MenuItemData
    ///          for each, loads appropriate icons, and modifies items to MF_OWNERDRAW.
    void ConvertMenuToOwnerDraw(CMenu* pMenu);

    /// @brief Adds a single owner-draw item to the menu (unused helper).
    /// @param pMenu Target menu.
    /// @param nIndex Item position.
    /// @param nCmdID Command identifier.
    /// @param szText Item text.
    /// @param nIconID Icon resource identifier.
    void AddOwnerDrawItem(CMenu* pMenu, UINT nIndex, UINT nCmdID, LPCTSTR szText, UINT nIconID);

    /// @brief Updates resources after a DPI change.
    /// @param nDpi New DPI value.
    /// @details Recreates the menu font and reloads all icons at the new DPI scale.
    void UpdateForDpi(UINT nDpi);

    /// @brief Reloads all menu icons at the current DPI scale.
    /// @details Destroys existing icons and loads new ones at the scaled size.
    void ReloadIcons();

    /// @brief Scales a value from 96 DPI to the current DPI.
    /// @param value The value at 96 DPI.
    /// @return The scaled value for current DPI.
    int DpiScale(int value) const;

    /// @brief Gets the current DPI for this window.
    /// @return The DPI value (96 = 100%, 144 = 150%, 192 = 200%, etc.).
    UINT GetCurrentDpi() const;

    std::vector<MenuItemData*> m_menuItems;  ///< Collection of all menu item data (owned)
    CFont m_fontMenu;                         ///< Menu font, recreated on DPI change
    UINT  m_nCurrentDpi;                      ///< Current DPI value for this window
};
