#include "pch.h"
#include "MinHook.h"
#include "globals.h"
#include "hooks.h"
#include "spoofcall/spoofcall.h"
#include "fakehooks/fakehooks.h"
#include "keyboardhook/keyboardhook.h"
#include "windowevents/windowevents.h"
#include "windowspoof/windowspoof.h"
#include "subclass/subclass.h"
#include "clipboard/clipboard.h"
#include "displayaffinity/displayaffinity.h"

void InstallAPIHooks() {
    InitializeCriticalSection(&g_fakeHookLock);
    InitializeCriticalSection(&g_affinityLock);
    InitializeCriticalSection(&g_clipboardLock);
    InitializeCriticalSection(&g_winEventLock);

    if (MH_Initialize() != MH_OK)
        return;

    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    fpCallNextHookEx = (CALLNEXTHOOKEX)GetProcAddress(hUser32, "CallNextHookEx");


    MH_CreateHookApi(L"user32.dll", "SetWindowsHookExA",
        MySetWindowsHookExA, (LPVOID*)&fpSetWindowsHookExA_Tramp);
    MH_CreateHookApi(L"user32.dll", "SetWindowsHookExW",
        MySetWindowsHookExW, (LPVOID*)&fpSetWindowsHookExW_Tramp);
    MH_CreateHookApi(L"user32.dll", "UnhookWindowsHookEx",
        MyUnhookWindowsHookEx, (LPVOID*)&fpUnhookWindowsHookEx_Tramp);

    MH_CreateHookApi(L"user32.dll", "SetWinEventHook",
        MySetWinEventHook, (LPVOID*)&fpSetWinEventHook);
    MH_CreateHookApi(L"user32.dll", "UnhookWinEvent",
        MyUnhookWinEvent, (LPVOID*)&fpUnhookWinEvent);

    MH_CreateHookApi(L"user32.dll", "GetGUIThreadInfo",
        MyGetGUIThreadInfo, (LPVOID*)&fpGetGUIThreadInfo);

    MH_CreateHookApi(L"user32.dll", "GetForegroundWindow",
        MyGetForegroundWindow, (LPVOID*)&fpGetForegroundWindow);
    MH_CreateHookApi(L"user32.dll", "GetFocus",
        MyGetFocus, (LPVOID*)&fpGetFocus);
    MH_CreateHookApi(L"user32.dll", "GetActiveWindow",
        MyGetActiveWindow, (LPVOID*)&fpGetActiveWindow);
    MH_CreateHookApi(L"user32.dll", "WindowFromPoint",
        MyWindowFromPoint, (LPVOID*)&fpWindowFromPoint);
    MH_CreateHookApi(L"user32.dll", "ChildWindowFromPoint",
        MyChildWindowFromPoint, (LPVOID*)&fpChildWindowFromPoint);
    MH_CreateHookApi(L"user32.dll", "GetWindow",
        MyGetWindow, (LPVOID*)&fpGetWindow);
    MH_CreateHookApi(L"user32.dll", "GetTopWindow",
        MyGetTopWindow, (LPVOID*)&fpGetTopWindow);
    MH_CreateHookApi(L"user32.dll", "IsWindowVisible",
        MyIsWindowVisible, (LPVOID*)&fpIsWindowVisible);
    MH_CreateHookApi(L"gdi32.dll", "GetClipBox",
        MyGetClipBox, (LPVOID*)&fpGetClipBox);

    MH_CreateHookApi(L"user32.dll", "GetDesktopWindow",
        MyGetDesktopWindow, (LPVOID*)&fpGetDesktopWindow);
    MH_CreateHookApi(L"user32.dll", "IsChild",
        MyIsChild, (LPVOID*)&fpIsChild);
    MH_CreateHookApi(L"user32.dll", "GetWindowPlacement",
        MyGetWindowPlacement, (LPVOID*)&fpGetWindowPlacement);
    MH_CreateHookApi(L"user32.dll", "GetWindowInfo",
        MyGetWindowInfo, (LPVOID*)&fpGetWindowInfo);
    MH_CreateHookApi(L"user32.dll", "IsIconic",
        MyIsIconic, (LPVOID*)&fpIsIconic);
    MH_CreateHookApi(L"user32.dll", "EnumWindows",
        MyEnumWindows, (LPVOID*)&fpEnumWindows);
    MH_CreateHookApi(L"user32.dll", "EnumChildWindows",
        MyEnumChildWindows, (LPVOID*)&fpEnumChildWindows);
    MH_CreateHookApi(L"user32.dll", "ClientToScreen",
        MyClientToScreen, (LPVOID*)&fpClientToScreen);
    MH_CreateHookApi(L"user32.dll", "ScreenToClient",
        MyScreenToClient, (LPVOID*)&fpScreenToClient);

    MH_CreateHookApi(L"user32.dll", "SendInput",
        MySendInput, (LPVOID*)&fpSendInput);
    MH_CreateHookApi(L"user32.dll", "keybd_event",
        Mykeybd_event, (LPVOID*)&fpkeybd_event);

    MH_CreateHookApi(L"user32.dll", "SetWindowDisplayAffinity",
        MySetWindowDisplayAffinity, (LPVOID*)&fpSetWindowDisplayAffinity);
    MH_CreateHookApi(L"user32.dll", "GetWindowDisplayAffinity",
        MyGetWindowDisplayAffinity, (LPVOID*)&fpGetWindowDisplayAffinity);

    MH_CreateHookApi(L"user32.dll", "OpenClipboard",
        MyOpenClipboard, (LPVOID*)&fpOpenClipboard);
    MH_CreateHookApi(L"user32.dll", "CloseClipboard",
        MyCloseClipboard, (LPVOID*)&fpCloseClipboard);
    MH_CreateHookApi(L"user32.dll", "EmptyClipboard",
        MyEmptyClipboard, (LPVOID*)&fpEmptyClipboard);
    MH_CreateHookApi(L"user32.dll", "SetClipboardData",
        MySetClipboardData, (LPVOID*)&fpSetClipboardData);
    MH_CreateHookApi(L"user32.dll", "GetClipboardData",
        MyGetClipboardData, (LPVOID*)&fpGetClipboardData);
    MH_CreateHookApi(L"user32.dll", "IsClipboardFormatAvailable",
        MyIsClipboardFormatAvailable, (LPVOID*)&fpIsClipboardFormatAvailable);
    MH_CreateHookApi(L"user32.dll", "EnumClipboardFormats",
        MyEnumClipboardFormats, (LPVOID*)&fpEnumClipboardFormats);
    MH_CreateHookApi(L"user32.dll", "GetClipboardFormatNameW",
        MyGetClipboardFormatNameW, (LPVOID*)&fpGetClipboardFormatNameW);
    MH_CreateHookApi(L"user32.dll", "GetClipboardFormatNameA",
        MyGetClipboardFormatNameA, (LPVOID*)&fpGetClipboardFormatNameA);
    MH_CreateHookApi(L"user32.dll", "GetClipboardSequenceNumber",
        MyGetClipboardSequenceNumber, (LPVOID*)&fpGetClipboardSequenceNumber);
    MH_CreateHookApi(L"user32.dll", "GetClipboardOwner",
        MyGetClipboardOwner, (LPVOID*)&fpGetClipboardOwner);

    MH_EnableHook(MH_ALL_HOOKS);
    ClearAllDisplayAffinity();
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    MSG msg;
    PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE);
    InstallFeedHook();

    while (TRUE) {
        DWORD wait = MsgWaitForMultipleObjects(1, &g_hExitEvent, FALSE, INFINITE, QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0)
            break;
        if (wait == WAIT_OBJECT_0 + 1) {
            while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
    }

    RemoveFeedHook();
    return 0;
}

DWORD WINAPI DelayedSubclassThread(LPVOID) {
    for (int i = 0; i < 50 && !g_spoofingActive; i++) {
        Sleep(100);
        InstallWindowProcSubclass();
    }
    return 0;
}
