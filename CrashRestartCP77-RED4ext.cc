#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <RED4ext/RED4ext.hpp>
#include <windows.h>

#pragma comment(lib, "User32.lib")

#define __UNUSED__(x) (void)(x)

static WCHAR exePath[MAX_PATH];
static WCHAR dirPath[MAX_PATH];
static WCHAR filePath[MAX_PATH];
static WCHAR cmdBuf[32770];

static void InitPaths() {
  GetModuleFileNameW(NULL, exePath, MAX_PATH);
  wcscpy_s(dirPath, ARRAYSIZE(dirPath), exePath);
  WCHAR* slash = wcsrchr(dirPath, L'\\');
  if (slash) *slash = 0;
  wcscpy_s(filePath, ARRAYSIZE(filePath), dirPath);
  wcscat_s(filePath, ARRAYSIZE(filePath), L"\\CrashRestartCP77.txt");
}

static void WriteState(int restart) {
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

static void SetSessionActive(RED4ext::IScriptable* _ctx, RED4ext::CStackFrame* frame, void* _out, int64_t _type) {
  __UNUSED__(_ctx);
  __UNUSED__(_out);
  __UNUSED__(_type);

  bool active = false;
  RED4ext::GetParameter(frame, &active);
  (*frame).code++;
  WriteState(active ? 1 : 0);
}

static void RegisterTypes() {}

static void PostRegisterTypes() {
  RED4ext::CGlobalFunction* func = RED4ext::CGlobalFunction::Create("SetSessionActive", "SetSessionActive", &SetSessionActive);
  (*func).flags = {.isNative = true, .isStatic = true};
  func->AddParam("Bool", "active");
  RED4ext::CRTTISystem::Get()->RegisterFunction(func);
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
