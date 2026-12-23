#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <RED4ext/RED4ext.hpp>

#pragma comment(lib, "User32.lib")

#define __UNUSED__(x) (void)(x)

namespace {
WCHAR exePath[MAX_PATH];
WCHAR dirPath[MAX_PATH];
WCHAR filePath[MAX_PATH];
WCHAR cmdBuf[32770];

WNDPROC originalProc;

std::atomic<bool> g_bindEnabled{false};
std::atomic<uint32_t> g_bind{VK_DECIMAL};

void InitPaths() {
  GetModuleFileNameW(NULL, exePath, MAX_PATH);
  wcscpy_s(dirPath, ARRAYSIZE(dirPath), exePath);
  WCHAR* slash = wcsrchr(dirPath, L'\\');
  if (slash) *slash = 0;
  wcscpy_s(filePath, ARRAYSIZE(filePath), dirPath);
  wcscat_s(filePath, ARRAYSIZE(filePath), L"\\CrashRestartCP77.txt");
}

void WriteState(int restart) {
  if (!restart && GetFileAttributesW(filePath) == INVALID_FILE_ATTRIBUTES) return;

  cmdBuf[0] = L'"';
  wcscpy_s(cmdBuf + 1, ARRAYSIZE(cmdBuf) - 1, GetCommandLineW());
  wcscat_s(cmdBuf, ARRAYSIZE(cmdBuf), L"\"");

  WCHAR restartStr[12];
  _itow_s(restart, restartStr, ARRAYSIZE(restartStr), 10);

  WritePrivateProfileStringW(L"CrashRestartCP77", L"app", exePath, filePath);
  WritePrivateProfileStringW(L"CrashRestartCP77", L"cmd", cmdBuf, filePath);
  WritePrivateProfileStringW(L"CrashRestartCP77", L"dir", dirPath, filePath);
  WritePrivateProfileStringW(L"CrashRestartCP77", L"restart", restartStr, filePath);
}

void SetSessionActive(RED4ext::IScriptable* _ctx, RED4ext::CStackFrame* frame, void* _out, int64_t _type) {
  __UNUSED__(_ctx);
  __UNUSED__(_out);
  __UNUSED__(_type);

  bool active = false;
  RED4ext::GetParameter(frame, &active);
  (*frame).code++;
  WriteState(active ? 1 : 0);
}

void SetBind(RED4ext::IScriptable* _ctx, RED4ext::CStackFrame* frame, void* _out, int64_t _type) {
  __UNUSED__(_ctx);
  __UNUSED__(_out);
  __UNUSED__(_type);

  bool enabled = false;
  int32_t bind = VK_DECIMAL;
  RED4ext::GetParameter(frame, &enabled);
  RED4ext::GetParameter(frame, &bind);
  (*frame).code++;
  g_bindEnabled.store(enabled, std::memory_order_relaxed);
  g_bind.store(bind, std::memory_order_relaxed);
}

void RegisterTypes() {}

void Register(const char* name, RED4ext::ScriptingFunction_t<void*> handler, const char** type, const char** param, size_t nParams) {
  auto func = RED4ext::CGlobalFunction::Create(name, name, handler);
  (*func).flags = {.isNative = true, .isStatic = true};
  for (size_t i = 0; i < nParams; ++i)
    func->AddParam(type[i], param[i]);
  RED4ext::CRTTISystem::Get()->RegisterFunction(func);
}

void PostRegisterTypes() {
  const char* SetSessionActive_Types[] = { "Bool" };
  const char* SetSessionActive_Params[] = { "active" };
  const char* SetBind_Types[] = { "Bool", "Int32" };
  const char* SetBind_Params[] = { "enabled", "key" };

  Register("CrashRestart_SetSessionActive", &SetSessionActive, SetSessionActive_Types, SetSessionActive_Params, 1);
  Register("CrashRestart_SetBind", &SetBind, SetBind_Types, SetBind_Params, 2);
}

LRESULT CALLBACK _DllMain_Attach_HookedProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  if (g_bindEnabled.load(std::memory_order_relaxed) && msg == WM_KEYDOWN && (int)wParam == g_bind.load(std::memory_order_relaxed)) {
    *(volatile int*)nullptr = 0; // kaboom? yes Rico, kaboom
  }

  return CallWindowProcW(originalProc, hwnd, msg, wParam, lParam);
}

DWORD WINAPI _DllMain_Attach(LPVOID _lpvoid) {
  __UNUSED__(_lpvoid);

  HWND hwnd = nullptr;
  DWORD pid = 0;
  while (pid != GetCurrentProcessId()) {
    hwnd = FindWindowExW(nullptr, hwnd, L"W2ViewportClass", nullptr);
    if (!hwnd)
      Sleep(100);
    else
      GetWindowThreadProcessId(hwnd, &pid);
  }

  originalProc = (WNDPROC)GetWindowLongPtrW(hwnd, GWLP_WNDPROC);
  SetWindowLongPtrW(hwnd, GWLP_WNDPROC, (LONG_PTR)_DllMain_Attach_HookedProc);

  return 0;
}
}

RED4EXT_C_EXPORT bool RED4EXT_CALL Main(RED4ext::v1::PluginHandle _handle, RED4ext::v1::EMainReason reason, const RED4ext::v1::Sdk* _sdk) {
  __UNUSED__(_handle);
  __UNUSED__(_sdk);

  if (reason != RED4ext::v1::EMainReason::Load) return true;

  InitPaths();
  DeleteFileW(filePath);

  RED4ext::CRTTISystem* rtti = RED4ext::CRTTISystem::Get();
  rtti->AddRegisterCallback(RegisterTypes);
  rtti->AddPostRegisterCallback(PostRegisterTypes);
  return true;
}

RED4EXT_C_EXPORT void RED4EXT_CALL Query(RED4ext::v1::PluginInfo* info) {
  (*info).name = L"LaunchCmd";
  (*info).author = L"me";
  (*info).version = RED4EXT_V1_SEMVER(1, 0, 0);
  (*info).runtime = RED4EXT_V1_RUNTIME_VERSION_LATEST;
  (*info).sdk = RED4EXT_V1_SDK_VERSION_CURRENT;
}

RED4EXT_C_EXPORT uint32_t RED4EXT_CALL Supports() {
  return RED4EXT_API_VERSION_1;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID _lpvoid) {
  __UNUSED__(_lpvoid);
  
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(h);
    CloseHandle(CreateThread(nullptr, 0, _DllMain_Attach, nullptr, 0, nullptr));
  }
  
  return TRUE;
}
