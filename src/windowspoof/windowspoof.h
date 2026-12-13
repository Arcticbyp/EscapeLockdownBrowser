#pragma once
#include <windows.h>

BOOL WINAPI MyGetGUIThreadInfo(DWORD idThread, PGUITHREADINFO pgui);
HWND WINAPI MyGetForegroundWindow();
HWND WINAPI MyGetFocus();
HWND WINAPI MyGetActiveWindow();
HWND WINAPI MyWindowFromPoint(POINT pt);
HWND WINAPI MyChildWindowFromPoint(HWND hWndParent, POINT pt);
HWND WINAPI MyGetWindow(HWND hWnd, UINT uCmd);
HWND WINAPI MyGetTopWindow(HWND hWnd);
BOOL WINAPI MyIsWindowVisible(HWND hWnd);
int WINAPI MyGetClipBox(HDC hdc, LPRECT lprc);
HWND WINAPI MyGetDesktopWindow();
BOOL WINAPI MyIsChild(HWND hWndParent, HWND hWnd);
BOOL WINAPI MyGetWindowPlacement(HWND hWnd, WINDOWPLACEMENT* lpwndpl);
BOOL WINAPI MyGetWindowInfo(HWND hWnd, WINDOWINFO* pwi);
BOOL WINAPI MyIsIconic(HWND hWnd);
BOOL WINAPI MyEnumWindows(WNDENUMPROC lpEnumFunc, LPARAM lParam);
BOOL WINAPI MyEnumChildWindows(HWND hWndParent, WNDENUMPROC lpEnumFunc, LPARAM lParam);
BOOL WINAPI MyClientToScreen(HWND hWnd, LPPOINT lpPoint);
BOOL WINAPI MyScreenToClient(HWND hWnd, LPPOINT lpPoint);
UINT WINAPI MySendInput(UINT nInputs, LPINPUT pInputs, int cbSize);
VOID WINAPI Mykeybd_event(BYTE bVk, BYTE bScan, DWORD dwFlags, ULONG_PTR dwExtraInfo);
