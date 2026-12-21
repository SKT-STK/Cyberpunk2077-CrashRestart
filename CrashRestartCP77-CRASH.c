#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma comment(lib, "User32.lib")

#define __UNUSED__(x) (void)(x)

#define VK_PRESSED(x) ((x) & 0x8000)

static DWORD WINAPI MainFunc(LPVOID _lpvoid) {
  __UNUSED__(_lpvoid);

  while (1) {
    if (VK_PRESSED(GetAsyncKeyState(VK_DECIMAL))) {
      *(volatile int*)NULL = 0;
    }
    Sleep(200);
  }

  return 0;
}

BOOL WINAPI DllMain(HINSTANCE _hinstance, DWORD reason, LPVOID _lpvoid) {
  __UNUSED__(_hinstance);
  __UNUSED__(_lpvoid);

  if (reason == DLL_PROCESS_ATTACH) {
    CloseHandle(CreateThread(NULL, 0, MainFunc, NULL, 0, NULL));
  }

  return TRUE;
}
