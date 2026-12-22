#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma comment(lib, "User32.lib")
#include "d3d9.pragmas"

#define __UNUSED__(x) (void)(x)
#define _VK_PRESSED(x) ((x) & 0x8000)

static void Relaunch(HINSTANCE h);

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID _lpvoid) {
  __UNUSED__(_lpvoid);
  
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(h);
  }

  if (reason == DLL_PROCESS_DETACH) {
    Relaunch(h);
  }
  
  return TRUE;
}

static void _Relaunch_WriteDefault0(WCHAR* filePath) {
  WritePrivateProfileStringW(L"CrashRestartCP77", L"restart", L"0", filePath);
}

static void Relaunch(HINSTANCE h) {
  WCHAR filePath[MAX_PATH];
  if (!GetModuleFileNameW(h, filePath, MAX_PATH)) return;

  WCHAR appBuf[1024];
  WCHAR cmdBuf[32768];
  WCHAR dirPath[MAX_PATH];
  
  WCHAR* slash = wcsrchr(filePath, L'\\');
  if (!slash) return;
  *slash = 0;
  slash = wcsrchr(filePath, L'\\');
  if (!slash) return;
  *slash = 0;
  wcscat_s(filePath, ARRAYSIZE(filePath), L"\\CrashRestartCP77.txt");
  
  if (_VK_PRESSED(GetAsyncKeyState(VK_CONTROL))) {
    _Relaunch_WriteDefault0(filePath);
    MessageBoxW(NULL, L"Game Restart Cancelled!", L"CrashRestartCP77", MB_OK);
    return;
  }

  if (!GetPrivateProfileIntW(L"CrashRestartCP77", L"restart", 0, filePath)) return;
  
  GetPrivateProfileStringW(L"CrashRestartCP77", L"app", L"", appBuf, ARRAYSIZE(appBuf), filePath);
  GetPrivateProfileStringW(L"CrashRestartCP77", L"cmd", L"", cmdBuf, ARRAYSIZE(cmdBuf), filePath);
  GetPrivateProfileStringW(L"CrashRestartCP77", L"dir", L"", dirPath, ARRAYSIZE(dirPath), filePath);
  if (!appBuf[0] || !cmdBuf[0] || !dirPath[0]) return;

  _Relaunch_WriteDefault0(filePath);

  STARTUPINFOW si = { sizeof(si) };
  PROCESS_INFORMATION pi;
  if (!CreateProcessW(appBuf, cmdBuf, NULL, NULL, FALSE, 0, NULL, dirPath, &si, &pi)) return;

  CloseHandle(pi.hThread);
  CloseHandle(pi.hProcess);
}
