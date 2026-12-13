#pragma once
#include <windows.h>

LRESULT CALLBACK SpoofedWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK EnumWindowsCallback(HWND hWnd, LPARAM lParam);
BOOL InstallWindowProcSubclass();
void RemoveWindowProcSubclass();
