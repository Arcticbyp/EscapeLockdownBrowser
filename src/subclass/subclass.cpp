#include "pch.h"
#include "subclass.h"
#include "globals.h"

LRESULT CALLBACK SpoofedWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (!g_spoofingActive || hWnd != g_targetWindow) {
        return CallWindowProc(g_originalWndProc, hWnd, msg, wParam, lParam);
    }

    switch (msg) {
    case WM_ACTIVATEAPP:    if (wParam == FALSE) return 0; break;
    case WM_ACTIVATE:       if (LOWORD(wParam) == WA_INACTIVE) return 0; break;
    case WM_NCACTIVATE:     if (wParam == FALSE) return TRUE; break;
    case WM_KILLFOCUS:      return 0;
    case WM_WINDOWPOSCHANGING: {
        WINDOWPOS* wp = (WINDOWPOS*)lParam;
        wp->flags |= SWP_NOZORDER;
        wp->flags &= ~SWP_NOACTIVATE;
        wp->hwndInsertAfter = HWND_TOPMOST;
        break;
    }
    case WM_MOUSEACTIVATE:  return MA_ACTIVATE;
    }
    return CallWindowProc(g_originalWndProc, hWnd, msg, wParam, lParam);
}

BOOL CALLBACK EnumWindowsCallback(HWND hWnd, LPARAM) {
    DWORD pid; GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) {
        LONG s = GetWindowLongW(hWnd, GWL_STYLE);
        LONG ex = GetWindowLongW(hWnd, GWL_EXSTYLE);
        if ((s & WS_VISIBLE) && (s & WS_OVERLAPPEDWINDOW || s & WS_POPUP) && !(ex & WS_EX_TOOLWINDOW)) {
            g_targetWindow = hWnd;
            return FALSE;
        }
    }
    return TRUE;
}

BOOL InstallWindowProcSubclass() {
    if (!g_targetWindow || !IsWindow(g_targetWindow)) EnumWindows(EnumWindowsCallback, 0);
    if (!g_targetWindow) return FALSE;
    g_originalWndProc = (WNDPROC)SetWindowLongPtrW(g_targetWindow, GWLP_WNDPROC, (LONG_PTR)SpoofedWndProc);
    if (g_originalWndProc) { g_spoofingActive = TRUE; return TRUE; }
    return FALSE;
}

void RemoveWindowProcSubclass() {
    if (g_targetWindow && g_originalWndProc && IsWindow(g_targetWindow)) {
        SetWindowLongPtrW(g_targetWindow, GWLP_WNDPROC, (LONG_PTR)g_originalWndProc);
    }
    g_spoofingActive = FALSE; g_targetWindow = NULL; g_originalWndProc = NULL;
}
