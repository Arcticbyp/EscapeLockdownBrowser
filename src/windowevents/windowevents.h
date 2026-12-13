#pragma once
#include <windows.h>

void CALLBACK WinEventWrapperProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD);
HWINEVENTHOOK WINAPI MySetWinEventHook(DWORD eventMin, DWORD eventMax, HMODULE hmodWinEventProc, WINEVENTPROC lpfnWinEventProc, DWORD idProcess, DWORD idThread, DWORD dwFlags);
BOOL WINAPI MyUnhookWinEvent(HWINEVENTHOOK hWinEventHook);
