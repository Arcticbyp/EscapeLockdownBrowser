#pragma once
#include "types.h"
#include <vector>
#include <map>

extern SETWINDOWSHOOKEXW fpSetWindowsHookExW_Tramp;
extern SETWINDOWSHOOKEXA fpSetWindowsHookExA_Tramp;
extern UNHOOKWINDOWSHOOK fpUnhookWindowsHookEx_Tramp;
extern CALLNEXTHOOKEX fpCallNextHookEx;

extern GETFOREGROUNDWINDOW fpGetForegroundWindow;
extern GETFOCUS fpGetFocus;
extern GETACTIVEWINDOW fpGetActiveWindow;
extern WINDOWFROMPOINT fpWindowFromPoint;
extern CHILDWINDOWFROMPOINT fpChildWindowFromPoint;
extern GETWINDOW fpGetWindow;
extern GETTOPWINDOW fpGetTopWindow;
extern ISWINDOWVISIBLE fpIsWindowVisible;
extern GETCLIPBOX fpGetClipBox;

extern GETDESKTOPWINDOW fpGetDesktopWindow;
extern ISCHILD fpIsChild;
extern GETWINDOWPLACEMENT fpGetWindowPlacement;
extern GETWINDOWINFO fpGetWindowInfo;
extern ISICONIC fpIsIconic;
extern ENUMWINDOWS fpEnumWindows;
extern ENUMCHILDWINDOWS fpEnumChildWindows;
extern CLIENTTOSCREEN fpClientToScreen;
extern SCREENTOCLIENT fpScreenToClient;

extern SETWINEVENTHOOK fpSetWinEventHook;
extern UNHOOKWINEVENT fpUnhookWinEvent;

extern GETGUITHREADINFO fpGetGUIThreadInfo;

extern SENDINPUT fpSendInput;
extern KEYBDEVENT fpkeybd_event;

extern SETWINDOWDISPLAYAFFINITY fpSetWindowDisplayAffinity;
extern GETWINDOWDISPLAYAFFINITY fpGetWindowDisplayAffinity;

extern OPENCLIPBOARD fpOpenClipboard;
extern CLOSECLIPBOARD fpCloseClipboard;
extern EMPTYCLIPBOARD fpEmptyClipboard;
extern SETCLIPBOARDDATA fpSetClipboardData;
extern GETCLIPBOARDDATA fpGetClipboardData;
extern ISCLIPBOARDFORMATAVAILABLE fpIsClipboardFormatAvailable;
extern ENUMCLIPBOARDFORMATS fpEnumClipboardFormats;
extern GETCLIPBOARDFORMATNAMEW fpGetClipboardFormatNameW;
extern GETCLIPBOARDFORMATNAMEA fpGetClipboardFormatNameA;
extern GETCLIPBOARDSEQUENCENUMBER fpGetClipboardSequenceNumber;
extern GETCLIPBOARDOWNER fpGetClipboardOwner;

extern std::vector<FakeHookInfo> g_fakeHooks;
extern CRITICAL_SECTION g_fakeHookLock;
extern HHOOK g_nextFakeHandle;

extern std::vector<WinEventWrapperInfo> g_winEventWrappers;
extern CRITICAL_SECTION g_winEventLock;

extern HHOOK g_feedHook;
extern HANDLE g_hWorkerThread;
extern HANDLE g_hExitEvent;
extern HMODULE g_hSelf;
extern HWND g_targetWindow;
extern WNDPROC g_originalWndProc;
extern BOOL g_spoofingActive;

extern std::map<HWND, DWORD> g_affinityMap;
extern CRITICAL_SECTION g_affinityLock;

extern std::vector<ClipboardEntry> g_virtualClipboard;
extern CRITICAL_SECTION g_clipboardLock;
extern BOOL g_virtualClipboardOpen;
extern HWND g_virtualClipboardOwner;
extern DWORD g_virtualSequenceNumber;
extern BOOL g_clipboardSpoofingActive;
