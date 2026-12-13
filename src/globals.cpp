#include "pch.h"
#include "globals.h"

SETWINDOWSHOOKEXW fpSetWindowsHookExW_Tramp = NULL;
SETWINDOWSHOOKEXA fpSetWindowsHookExA_Tramp = NULL;
UNHOOKWINDOWSHOOK fpUnhookWindowsHookEx_Tramp = NULL;
CALLNEXTHOOKEX fpCallNextHookEx = NULL;

GETFOREGROUNDWINDOW fpGetForegroundWindow = NULL;
GETFOCUS fpGetFocus = NULL;
GETACTIVEWINDOW fpGetActiveWindow = NULL;
WINDOWFROMPOINT fpWindowFromPoint = NULL;
CHILDWINDOWFROMPOINT fpChildWindowFromPoint = NULL;
GETWINDOW fpGetWindow = NULL;
GETTOPWINDOW fpGetTopWindow = NULL;
ISWINDOWVISIBLE fpIsWindowVisible = NULL;
GETCLIPBOX fpGetClipBox = NULL;

GETDESKTOPWINDOW fpGetDesktopWindow = NULL;
ISCHILD fpIsChild = NULL;
GETWINDOWPLACEMENT fpGetWindowPlacement = NULL;
GETWINDOWINFO fpGetWindowInfo = NULL;
ISICONIC fpIsIconic = NULL;
ENUMWINDOWS fpEnumWindows = NULL;
ENUMCHILDWINDOWS fpEnumChildWindows = NULL;
CLIENTTOSCREEN fpClientToScreen = NULL;
SCREENTOCLIENT fpScreenToClient = NULL;

SETWINEVENTHOOK fpSetWinEventHook = NULL;
UNHOOKWINEVENT fpUnhookWinEvent = NULL;

GETGUITHREADINFO fpGetGUIThreadInfo = NULL;

SENDINPUT fpSendInput = NULL;
KEYBDEVENT fpkeybd_event = NULL;

SETWINDOWDISPLAYAFFINITY fpSetWindowDisplayAffinity = NULL;
GETWINDOWDISPLAYAFFINITY fpGetWindowDisplayAffinity = NULL;

OPENCLIPBOARD fpOpenClipboard = NULL;
CLOSECLIPBOARD fpCloseClipboard = NULL;
EMPTYCLIPBOARD fpEmptyClipboard = NULL;
SETCLIPBOARDDATA fpSetClipboardData = NULL;
GETCLIPBOARDDATA fpGetClipboardData = NULL;
ISCLIPBOARDFORMATAVAILABLE fpIsClipboardFormatAvailable = NULL;
ENUMCLIPBOARDFORMATS fpEnumClipboardFormats = NULL;
GETCLIPBOARDFORMATNAMEW fpGetClipboardFormatNameW = NULL;
GETCLIPBOARDFORMATNAMEA fpGetClipboardFormatNameA = NULL;
GETCLIPBOARDSEQUENCENUMBER fpGetClipboardSequenceNumber = NULL;
GETCLIPBOARDOWNER fpGetClipboardOwner = NULL;

std::vector<FakeHookInfo> g_fakeHooks;
CRITICAL_SECTION g_fakeHookLock;
HHOOK g_nextFakeHandle = (HHOOK)0x1000;

std::vector<WinEventWrapperInfo> g_winEventWrappers;
CRITICAL_SECTION g_winEventLock;

HHOOK g_feedHook = NULL;
HANDLE g_hWorkerThread = NULL;
HANDLE g_hExitEvent = NULL;
HMODULE g_hSelf = NULL;
HWND g_targetWindow = NULL;
WNDPROC g_originalWndProc = NULL;
BOOL g_spoofingActive = FALSE;

std::map<HWND, DWORD> g_affinityMap;
CRITICAL_SECTION g_affinityLock;

std::vector<ClipboardEntry> g_virtualClipboard;
CRITICAL_SECTION g_clipboardLock;
BOOL g_virtualClipboardOpen = FALSE;
HWND g_virtualClipboardOwner = NULL;
DWORD g_virtualSequenceNumber = 0;
BOOL g_clipboardSpoofingActive = TRUE;
