#include "pch.h"
#include "spoofcall/spoofcall.h"
#include "displayaffinity.h"
#include "../globals.h"

BOOL CALLBACK AffinityClearEnumProc(HWND hWnd, LPARAM lParam) {
    DWORD pid;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) {
        if (fpSetWindowDisplayAffinity) {
            SpoofCall::Call(fpSetWindowDisplayAffinity, hWnd, (DWORD)WDA_NONE);
        }
    }
    return TRUE;
}

void ClearAllDisplayAffinity() {
    if (!fpSetWindowDisplayAffinity) return;
    EnumWindows(AffinityClearEnumProc, 0);
}

DWORD WINAPI AffinityStripperThread(LPVOID) {
    for (int i = 0; i < 30; i++) {
        ClearAllDisplayAffinity();
        Sleep(200);
    }
    return 0;
}

BOOL WINAPI MySetWindowDisplayAffinity(HWND hWnd, DWORD dwAffinity) {
    EnterCriticalSection(&g_affinityLock);
    g_affinityMap[hWnd] = dwAffinity;
    LeaveCriticalSection(&g_affinityLock);
    SetLastError(0);
    // dont really have to worry about this on monitor exams, but you have bigger issues there
    return fpSetWindowDisplayAffinity ? SpoofCall::Call(fpSetWindowDisplayAffinity, hWnd, (DWORD)WDA_NONE) : TRUE;
}

BOOL WINAPI MyGetWindowDisplayAffinity(HWND hWnd, DWORD* pdwAffinity) {
    if (pdwAffinity) {
        EnterCriticalSection(&g_affinityLock);
        auto it = g_affinityMap.find(hWnd);
        if (it != g_affinityMap.end()) {
            *pdwAffinity = it->second;
            LeaveCriticalSection(&g_affinityLock);
            SetLastError(0);
            return TRUE;
        }
        LeaveCriticalSection(&g_affinityLock);
    }
    return fpGetWindowDisplayAffinity ? SpoofCall::Call(fpGetWindowDisplayAffinity, hWnd, pdwAffinity) : FALSE;
}
