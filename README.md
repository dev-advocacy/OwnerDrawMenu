# OwnerDrawMenu

A Windows MFC sample application demonstrating how to implement custom owner-draw menus with icon support and Per-Monitor DPI awareness.


## Overview

This sample shows how to create visually enhanced menus in an MFC application by using the Windows owner-draw mechanism. Owner-draw menus allow complete control over menu item rendering, enabling features like:

- **Custom icons** next to menu items
- **DPI-aware rendering** that scales properly across different monitor configurations
- **Per-Monitor V2 DPI awareness** for crisp display when moving windows between monitors

## Features

- **Owner-Draw Menu Implementation**: Converts standard MFC menus to owner-draw mode for custom rendering
- **Icon Support**: Displays 16x16 icons (scaled for DPI) next to menu items
- **Per-Monitor DPI Awareness**: Automatically reloads and rescales icons when DPI changes
- **System Integration**: Uses system colors and fonts for native look and feel
- **Accelerator Key Display**: Properly renders keyboard shortcuts right-aligned in menu items

## Requirements

### Development Environment
- **Visual Studio 2022** (v143 toolset)
- **Windows SDK 10.0** or later
- **MFC** (Microsoft Foundation Classes) - Dynamic linking

### Build Configuration
- **C++ Standard**: C++14
- **Platform**: x64
- **Character Set**: Unicode

### Runtime Requirements
- **Windows 10** version 1703 or later (for Per-Monitor V2 DPI awareness)
- **Windows 8.1** or later (fallback to Per-Monitor V1 DPI awareness)

## Building the Project

1. Open `OwnerDrawMenu.sln` in Visual Studio 2022
2. Select the desired configuration (Debug/Release) and platform (x64)
3. Build the solution (F7 or Build > Build Solution)

## Project Structure

| File | Description |
|------|-------------|
| `OwnerDrawMenu.cpp` | Application class with High DPI initialization |
| `MainFrm.cpp/h` | Main frame window with owner-draw menu implementation |
| `OwnerDrawMenu.rc` | Resource file containing menu and icon definitions |
| `resource.h` | Resource identifiers |
| `res/*.ico` | Icon files for menu items |

## How It Works

### Menu Conversion
The `ConvertMenuToOwnerDraw()` method recursively processes the menu structure, converting each item to owner-draw mode by:
1. Creating a `MenuItemData` structure for each item
2. Loading the appropriate icon at the current DPI scale
3. Calling `ModifyMenu()` with `MF_OWNERDRAW` flag

### Custom Drawing
- `OnMeasureItem()`: Calculates required dimensions for each menu item
- `OnDrawItem()`: Renders the menu item with background, icon, text, and accelerator

### DPI Handling
- `OnDpiChanged()`: Responds to DPI changes by recreating the menu font and reloading icons at the new scale
- `DpiScale()`: Helper function to convert logical pixels to physical pixels

## License

This project is provided as a sample for educational purposes.
