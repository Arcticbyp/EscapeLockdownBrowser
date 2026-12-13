#pragma once
#include "pch.h"
#include "../globals.h"
#include "../../MinHook.h"

void ClearVirtualClipboard();
HGLOBAL CopyToVirtual(HANDLE hSrc);
HGLOBAL FindVirtualData(UINT fmt);

BOOL WINAPI MyOpenClipboard(HWND hWndNewOwner);
BOOL WINAPI MyCloseClipboard();
BOOL WINAPI MyEmptyClipboard();
HANDLE WINAPI MySetClipboardData(UINT uFormat, HANDLE hMem);
HANDLE WINAPI MyGetClipboardData(UINT uFormat);
BOOL WINAPI MyIsClipboardFormatAvailable(UINT uFormat);
UINT WINAPI MyEnumClipboardFormats(UINT uFormat);
int WINAPI MyGetClipboardFormatNameW(UINT uFormat, LPWSTR lpszFormatName, int cchMaxCount);
int WINAPI MyGetClipboardFormatNameA(UINT uFormat, LPSTR  lpszFormatName, int cchMaxCount);
BOOL WINAPI MyGetClipboardSequenceNumber(LPDWORD lpdwSequence);
HWND WINAPI MyGetClipboardOwner();

// Call once after MH_Initialize() to register all clipboard hooks.
void InstallClipboardHooks();

// Call before MH_Uninitialize() / DLL detach to free resources.
void UninstallClipboardHooks();
