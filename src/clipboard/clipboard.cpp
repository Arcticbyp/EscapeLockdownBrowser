#include "pch.h"
#include "clipboard.h"

void ClearVirtualClipboard()
{
    for (auto& e : g_virtualClipboard)
    {
        if (e.hData) GlobalFree(e.hData);
    }
    g_virtualClipboard.clear();
    g_virtualClipboardOwner = NULL;
}

HGLOBAL CopyToVirtual(HANDLE hSrc)
{
    if (!hSrc) return NULL;

    SIZE_T sz = GlobalSize(hSrc);
    if (!sz) return NULL;

    HGLOBAL hDst = GlobalAlloc(GMEM_MOVEABLE, sz);
    if (!hDst) return NULL;

    void* pSrc = GlobalLock(hSrc);
    void* pDst = GlobalLock(hDst);

    if (pSrc && pDst)
    {
        for (SIZE_T i = 0; i < sz; i++)
            ((BYTE*)pDst)[i] = ((BYTE*)pSrc)[i];
    }

    if (pSrc) GlobalUnlock(hSrc);
    if (pDst) GlobalUnlock(hDst);

    return hDst;
}

HGLOBAL FindVirtualData(UINT fmt)
{
    for (auto& e : g_virtualClipboard)
    {
        if (e.format == fmt) return e.hData;
    }
    return NULL;
}

BOOL WINAPI MyOpenClipboard(HWND hWndNewOwner)
{
    if (!g_clipboardSpoofingActive)
        return fpOpenClipboard(hWndNewOwner);

    EnterCriticalSection(&g_clipboardLock);


    fpOpenClipboard(hWndNewOwner);

    g_virtualClipboardOpen  = TRUE;
    g_virtualClipboardOwner = hWndNewOwner;

    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return TRUE;
}

BOOL WINAPI MyCloseClipboard()
{
    if (!g_clipboardSpoofingActive)
        return fpCloseClipboard();

    EnterCriticalSection(&g_clipboardLock);

    fpCloseClipboard();
    g_virtualClipboardOpen = FALSE;

    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return TRUE;
}

BOOL WINAPI MyEmptyClipboard()
{
    if (!g_clipboardSpoofingActive)
        return fpEmptyClipboard();

    EnterCriticalSection(&g_clipboardLock);

    if (!g_virtualClipboardOpen)
    {
        LeaveCriticalSection(&g_clipboardLock);
        SetLastError(ERROR_CLIPBOARD_NOT_OPEN);
        return FALSE;
    }

    ClearVirtualClipboard();
    g_virtualSequenceNumber++;

    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return TRUE;
}

HANDLE WINAPI MySetClipboardData(UINT uFormat, HANDLE hMem)
{
    if (!g_clipboardSpoofingActive)
        return fpSetClipboardData(uFormat, hMem);

    EnterCriticalSection(&g_clipboardLock);

    if (!g_virtualClipboardOpen)
    {
        LeaveCriticalSection(&g_clipboardLock);
        SetLastError(ERROR_CLIPBOARD_NOT_OPEN);
        return NULL;
    }

    if (!hMem)
    {
        LeaveCriticalSection(&g_clipboardLock);
        SetLastError(ERROR_INVALID_PARAMETER);
        return NULL;
    }

    // Replace any existing entry for this format
    for (auto it = g_virtualClipboard.begin(); it != g_virtualClipboard.end(); ++it)
    {
        if (it->format == uFormat)
        {
            if (it->hData) GlobalFree(it->hData);
            g_virtualClipboard.erase(it);
            break;
        }
    }

    HGLOBAL hCopy = CopyToVirtual(hMem);
    if (!hCopy)
    {
        LeaveCriticalSection(&g_clipboardLock);
        SetLastError(ERROR_OUTOFMEMORY);
        return NULL;
    }

    ClipboardEntry entry;
    entry.format   = uFormat;
    entry.hData    = hCopy;
    entry.dataSize = GlobalSize(hCopy);
    g_virtualClipboard.push_back(entry);

    g_virtualSequenceNumber++;

    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return hCopy;
}

HANDLE WINAPI MyGetClipboardData(UINT uFormat)
{
    if (!g_clipboardSpoofingActive)
        return fpGetClipboardData(uFormat);

    EnterCriticalSection(&g_clipboardLock);

    if (!g_virtualClipboardOpen)
    {
        LeaveCriticalSection(&g_clipboardLock);
        SetLastError(ERROR_CLIPBOARD_NOT_OPEN);
        return NULL;
    }

    HGLOBAL hData = FindVirtualData(uFormat);
    LeaveCriticalSection(&g_clipboardLock);

    if (hData)
    {
        SetLastError(0);
        return hData;
    }

    SetLastError(ERROR_INVALID_DATA);
    return NULL;
}

BOOL WINAPI MyIsClipboardFormatAvailable(UINT uFormat)
{
    if (!g_clipboardSpoofingActive)
        return fpIsClipboardFormatAvailable(uFormat);

    EnterCriticalSection(&g_clipboardLock);
    BOOL available = (FindVirtualData(uFormat) != NULL);
    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return available;
}

UINT WINAPI MyEnumClipboardFormats(UINT uFormat)
{
    if (!g_clipboardSpoofingActive)
        return fpEnumClipboardFormats(uFormat);

    EnterCriticalSection(&g_clipboardLock);

    UINT result = 0;

    if (uFormat == 0)
    {
        // Return the first format in the store
        if (!g_virtualClipboard.empty())
            result = g_virtualClipboard[0].format;
    }
    else
    {
        // Return the format that follows uFormat in the store
        bool foundCurrent = false;
        for (auto& entry : g_virtualClipboard)
        {
            if (foundCurrent) { result = entry.format; break; }
            if (entry.format == uFormat) foundCurrent = true;
        }
    }

    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return result;
}

int WINAPI MyGetClipboardFormatNameW(UINT uFormat, LPWSTR lpszFormatName, int cchMaxCount)
{
    if (!g_clipboardSpoofingActive)
        return fpGetClipboardFormatNameW(uFormat, lpszFormatName, cchMaxCount);

    if (uFormat < 0xC000)
        return fpGetClipboardFormatNameW(uFormat, lpszFormatName, cchMaxCount);

    // For registered formats only resolve names that exist in our virtual store
    EnterCriticalSection(&g_clipboardLock);
    BOOL haveFormat = (FindVirtualData(uFormat) != NULL);
    LeaveCriticalSection(&g_clipboardLock);

    if (haveFormat)
        return fpGetClipboardFormatNameW(uFormat, lpszFormatName, cchMaxCount);

    SetLastError(ERROR_INVALID_PARAMETER);
    return 0;
}

int WINAPI MyGetClipboardFormatNameA(UINT uFormat, LPSTR lpszFormatName, int cchMaxCount)
{
    if (!g_clipboardSpoofingActive)
        return fpGetClipboardFormatNameA(uFormat, lpszFormatName, cchMaxCount);

    if (uFormat < 0xC000)
        return fpGetClipboardFormatNameA(uFormat, lpszFormatName, cchMaxCount);

    EnterCriticalSection(&g_clipboardLock);
    BOOL haveFormat = (FindVirtualData(uFormat) != NULL);
    LeaveCriticalSection(&g_clipboardLock);

    if (haveFormat)
        return fpGetClipboardFormatNameA(uFormat, lpszFormatName, cchMaxCount);

    SetLastError(ERROR_INVALID_PARAMETER);
    return 0;
}

BOOL WINAPI MyGetClipboardSequenceNumber(LPDWORD lpdwSequence)
{
    if (!g_clipboardSpoofingActive)
        return fpGetClipboardSequenceNumber(lpdwSequence);

    EnterCriticalSection(&g_clipboardLock);
    if (lpdwSequence) *lpdwSequence = g_virtualSequenceNumber;
    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return TRUE;
}

HWND WINAPI MyGetClipboardOwner()
{
    if (!g_clipboardSpoofingActive)
        return fpGetClipboardOwner();

    EnterCriticalSection(&g_clipboardLock);
    HWND owner = g_virtualClipboardOwner;
    LeaveCriticalSection(&g_clipboardLock);

    SetLastError(0);
    return owner;
}

void InstallClipboardHooks()
{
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
}

void UninstallClipboardHooks()
{
    // we off the grid grid grid
    EnterCriticalSection(&g_clipboardLock);
    ClearVirtualClipboard();
    LeaveCriticalSection(&g_clipboardLock);
}
