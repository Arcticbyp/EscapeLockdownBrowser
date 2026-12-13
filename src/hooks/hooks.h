#pragma once
#include <windows.h>

void InstallAPIHooks();
DWORD WINAPI WorkerThreadProc(LPVOID);
DWORD WINAPI DelayedSubclassThread(LPVOID);
