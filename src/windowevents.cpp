#include "pch.h"
#include "spoofcall/spoofcall.h"
#include "windowevents.h"
#include "../globals.h"

void CALLBACK WinEventWrapperProc(
    HWINEVENTHOOK hWinEventHook,
    DWORD event,
    HWND hwnd,
    LONG idObject,
    LONG idChild,
    DWORD idEventThread,
    DWORD dwmsEventTime)
{
    BOOL shouldFilter = FALSE;

    if (g_spoofingActive && IsWindow(g_targetWindow)) {
        if (event == EVENT_SYSTEM_FOREGROUND) {
            if (hwnd != g_targetWindow) {
                shouldFilter = TRUE;
            }
        }
        else if (event == EVENT_OBJECT_FOCUS) {
            if (hwnd != g_targetWindow && !IsChild(g_targetWindow, hwnd)) {
                DWORD focusPid;
                GetWindowThreadProcessId(hwnd, &focusPid);
                if (focusPid != GetCurrentProcessId()) {
                    shouldFilter = TRUE;
                }
            }
        }
    }

    if (shouldFilter) return;

    EnterCriticalSection(&g_winEventLock);
    WINEVENTPROC originalCallback = NULL;
    for (const auto& wrapper : g_winEventWrappers) {
        if (wrapper.realHook == hWinEventHook) {
            originalCallback = wrapper.originalCallback;
            break;
        }
    }
    LeaveCriticalSection(&g_winEventLock);

    if (originalCallback) {
        originalCallback(hWinEventHook, event, hwnd, idObject, idChild, idEventThread, dwmsEventTime);
    }
}

HWINEVENTHOOK WINAPI MySetWinEventHook(
    DWORD eventMin, DWORD eventMax, HMODULE hmodWinEventProc,
    WINEVENTPROC lpfnWinEventProc, DWORD idProcess, DWORD idThread, DWORD dwFlags)
{
    BOOL coversForeground = (eventMin <= EVENT_SYSTEM_FOREGROUND && eventMax >= EVENT_SYSTEM_FOREGROUND);
    BOOL coversFocus = (eventMin <= EVENT_OBJECT_FOCUS && eventMax >= EVENT_OBJECT_FOCUS);

    if ((coversForeground || coversFocus) && g_spoofingActive) {
        HWINEVENTHOOK hook = SpoofCall::Call(fpSetWinEventHook,
            eventMin, eventMax, hmodWinEventProc,
            WinEventWrapperProc,
            idProcess, idThread, dwFlags);

        if (hook) {
            EnterCriticalSection(&g_winEventLock);
            WinEventWrapperInfo info;
            info.realHook = hook;
            info.originalCallback = lpfnWinEventProc;
            info.eventMin = eventMin;
            info.eventMax = eventMax;
            info.idProcess = idProcess;
            info.idThread = idThread;
            g_winEventWrappers.push_back(info);
            LeaveCriticalSection(&g_winEventLock);
            return hook;
        }
    }

    HWINEVENTHOOK hook = SpoofCall::Call(fpSetWinEventHook,
        eventMin, eventMax, hmodWinEventProc,
        lpfnWinEventProc,
        idProcess, idThread, dwFlags);

    if (hook) {
        EnterCriticalSection(&g_winEventLock);
        WinEventWrapperInfo info;
        info.realHook = hook;
        info.originalCallback = lpfnWinEventProc;
        info.eventMin = eventMin;
        info.eventMax = eventMax;
        info.idProcess = idProcess;
        info.idThread = idThread;
        g_winEventWrappers.push_back(info);
        LeaveCriticalSection(&g_winEventLock);
    }

    return hook;
}

BOOL WINAPI MyUnhookWinEvent(HWINEVENTHOOK hWinEventHook) {
    EnterCriticalSection(&g_winEventLock);
    for (auto it = g_winEventWrappers.begin(); it != g_winEventWrappers.end(); ++it) {
        if (it->realHook == hWinEventHook) {
            g_winEventWrappers.erase(it);
            break;
        }
    }
    LeaveCriticalSection(&g_winEventLock);

    return SpoofCall::Call(fpUnhookWinEvent, hWinEventHook);
}
