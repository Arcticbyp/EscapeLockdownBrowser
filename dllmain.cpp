#include "pch.h"
#include "MinHook.h"
#include "globals.h"
#include "hooks/hooks.h"
#include "spoofcall/spoofcall.h"
#include "windowevents/windowevents.h"
#include "subclass/subclass.h"
#include "clipboard/clipboard.h"
#include "displayaffinity/displayaffinity.h"

/*
  want to update? this source is from 2024.
  - need a working injector obv
  - need to hide hotkeys the user uses
  - actually make the missing files functional
  - Use custom minhook, inline is dtc unless yk how to hide them(2.1.5.0.0+)
  - I hit the gym all chest no legs
  - Please do not join the discord saying "BrOO its DETECTed" or "my ai WontT fix PLEAse helLP me DUuuDE"
*/

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_hSelf = hModule;
        InstallAPIHooks();

        g_hExitEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
        g_hWorkerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, NULL);
        CreateThread(NULL, 0, DelayedSubclassThread, NULL, 0, NULL);
        // catch cefs async windows
        CreateThread(NULL, 0, AffinityStripperThread, NULL, 0, NULL);
    }
    else if (reason == DLL_PROCESS_DETACH) {
        if (g_hExitEvent) {
            SetEvent(g_hExitEvent);
            if (g_hWorkerThread) { WaitForSingleObject(g_hWorkerThread, 3000); CloseHandle(g_hWorkerThread); }
            CloseHandle(g_hExitEvent);
        }
        RemoveWindowProcSubclass();

        EnterCriticalSection(&g_winEventLock);
        for (auto& wrapper : g_winEventWrappers) {
            SpoofCall::Call(fpUnhookWinEvent, wrapper.realHook);
        }
        g_winEventWrappers.clear();
        LeaveCriticalSection(&g_winEventLock);

        DeleteCriticalSection(&g_fakeHookLock);
        DeleteCriticalSection(&g_affinityLock);
        DeleteCriticalSection(&g_winEventLock);
        EnterCriticalSection(&g_clipboardLock);  
        LeaveCriticalSection(&g_clipboardLock);
        DeleteCriticalSection(&g_clipboardLock);
        MH_Uninitialize();
    }
    return TRUE;
}
