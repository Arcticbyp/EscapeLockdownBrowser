#pragma once
#include <windows.h>

BOOL CALLBACK AffinityClearEnumProc(HWND hWnd, LPARAM lParam);
void ClearAllDisplayAffinity();
DWORD WINAPI AffinityStripperThread(LPVOID);
BOOL WINAPI MySetWindowDisplayAffinity(HWND hWnd, DWORD dwAffinity);
BOOL WINAPI MyGetWindowDisplayAffinity(HWND hWnd, DWORD* pdwAffinity);
