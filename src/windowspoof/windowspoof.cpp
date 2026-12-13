#include "pch.h"
#include "spoofcall/spoofcall.h"
#include "windowspoof.h"
#include "../globals.h"

BOOL WINAPI MyGetGUIThreadInfo(DWORD idThread, PGUITHREADINFO pgui) {
    BOOL result = SpoofCall::Call(fpGetGUIThreadInfo, idThread, pgui);

    if (result && g_spoofingActive && IsWindow(g_targetWindow) && pgui) {
        if (idThread == 0 || idThread == GetCurrentThreadId()) {
            pgui->hwndActive = g_targetWindow;
            pgui->hwndFocus = g_targetWindow;
            pgui->hwndCapture = g_targetWindow;
        }
    }

    return result;
}

HWND WINAPI MyGetForegroundWindow() {
    return (g_spoofingActive && IsWindow(g_targetWindow)) ? g_targetWindow : SpoofCall::Call(fpGetForegroundWindow);
}

HWND WINAPI MyGetFocus() {
    return (g_spoofingActive && IsWindow(g_targetWindow)) ? g_targetWindow : SpoofCall::Call(fpGetFocus);
}

HWND WINAPI MyGetActiveWindow() {
    return (g_spoofingActive && IsWindow(g_targetWindow)) ? g_targetWindow : SpoofCall::Call(fpGetActiveWindow);
}

HWND WINAPI MyWindowFromPoint(POINT pt) {
    if (g_spoofingActive && IsWindow(g_targetWindow)) {
        RECT rc; if (GetWindowRect(g_targetWindow, &rc) && PtInRect(&rc, pt)) return g_targetWindow;
    }
    return SpoofCall::Call(fpWindowFromPoint, pt);
}

HWND WINAPI MyChildWindowFromPoint(HWND hWndParent, POINT pt) {
    if (g_spoofingActive && IsWindow(g_targetWindow) && (hWndParent == g_targetWindow || hWndParent == NULL)) {
        RECT rc; if (GetWindowRect(g_targetWindow, &rc) && PtInRect(&rc, pt)) return g_targetWindow;
    }
    return SpoofCall::Call(fpChildWindowFromPoint, hWndParent, pt);
}

HWND WINAPI MyGetWindow(HWND hWnd, UINT uCmd) {
    if (g_spoofingActive && IsWindow(g_targetWindow) && hWnd == g_targetWindow) {
        if (uCmd == GW_HWNDPREV || uCmd == GW_HWNDFIRST) return NULL;
    }
    return SpoofCall::Call(fpGetWindow, hWnd, uCmd);
}

HWND WINAPI MyGetTopWindow(HWND hWnd) {
    return (g_spoofingActive && IsWindow(g_targetWindow) && hWnd == NULL) ? g_targetWindow : SpoofCall::Call(fpGetTopWindow, hWnd);
}

BOOL WINAPI MyIsWindowVisible(HWND hWnd) {
    return (g_spoofingActive && hWnd == g_targetWindow) ? TRUE : SpoofCall::Call(fpIsWindowVisible, hWnd);
}

int WINAPI MyGetClipBox(HDC hdc, LPRECT lprc) {
    int result = SpoofCall::Call(fpGetClipBox, hdc, lprc);
    if (g_spoofingActive && IsWindow(g_targetWindow) && lprc) {
        HWND hwndDC = WindowFromDC(hdc);
        if (hwndDC == g_targetWindow || IsChild(g_targetWindow, hwndDC)) {
            GetClientRect(g_targetWindow, lprc);
            return SIMPLEREGION;
        }
    }
    return result;
}

HWND WINAPI MyGetDesktopWindow() {
    return SpoofCall::Call(fpGetDesktopWindow);
}

BOOL WINAPI MyIsChild(HWND hWndParent, HWND hWnd) {
    if (g_spoofingActive && IsWindow(g_targetWindow)) {
        if (hWnd == g_targetWindow && hWndParent == g_targetWindow) return TRUE;
        if (hWndParent == g_targetWindow || hWnd == g_targetWindow) return TRUE;
    }
    return SpoofCall::Call(fpIsChild, hWndParent, hWnd);
}

BOOL WINAPI MyGetWindowPlacement(HWND hWnd, WINDOWPLACEMENT* lpwndpl) {
    BOOL result = SpoofCall::Call(fpGetWindowPlacement, hWnd, lpwndpl);
    if (g_spoofingActive && hWnd == g_targetWindow && lpwndpl) {
        lpwndpl->showCmd = SW_SHOWNORMAL;
        lpwndpl->flags = 0;
    }
    return result;
}

BOOL WINAPI MyGetWindowInfo(HWND hWnd, WINDOWINFO* pwi) {
    BOOL result = SpoofCall::Call(fpGetWindowInfo, hWnd, pwi);
    if (g_spoofingActive && hWnd == g_targetWindow && pwi) {
        pwi->dwWindowStatus = 0;
        pwi->dwExStyle |= WS_EX_TOPMOST;
    }
    return result;
}

BOOL WINAPI MyIsIconic(HWND hWnd) {
    if (g_spoofingActive && hWnd == g_targetWindow) return FALSE;
    return SpoofCall::Call(fpIsIconic, hWnd);
}

BOOL WINAPI MyEnumWindows(WNDENUMPROC lpEnumFunc, LPARAM lParam) {
    return SpoofCall::Call(fpEnumWindows, lpEnumFunc, lParam);
}

BOOL WINAPI MyEnumChildWindows(HWND hWndParent, WNDENUMPROC lpEnumFunc, LPARAM lParam) {
    return SpoofCall::Call(fpEnumChildWindows, hWndParent, lpEnumFunc, lParam);
}

BOOL WINAPI MyClientToScreen(HWND hWnd, LPPOINT lpPoint) {
    return SpoofCall::Call(fpClientToScreen, hWnd, lpPoint);
}

BOOL WINAPI MyScreenToClient(HWND hWnd, LPPOINT lpPoint) {
    return SpoofCall::Call(fpScreenToClient, hWnd, lpPoint);
}

UINT WINAPI MySendInput(UINT nInputs, LPINPUT pInputs, int cbSize) {
    return SpoofCall::Call(fpSendInput, nInputs, pInputs, cbSize);
}

VOID WINAPI Mykeybd_event(BYTE bVk, BYTE bScan, DWORD dwFlags, ULONG_PTR dwExtraInfo) {
    SpoofCall::Call(fpkeybd_event, bVk, bScan, dwFlags, dwExtraInfo);
}
