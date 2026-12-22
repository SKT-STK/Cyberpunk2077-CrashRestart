set shell := ["cmd.exe", "/c"]

MSVC := "E:\\visualstudio\\Community\\VC\\Auxiliary\\Build\\vcvarsall.bat"
NAME1 := "CrashRestartCP77-RED4ext"
NAME2 := "CrashRestartCP77-CrashReporter"
NAME3 := "CrashRestartCP77"
NAME4 := "CrashRestartCP77-CRASH"

_setup:
  if not exist build mkdir build
  mkdir "out\\r6\\scripts\\{{ NAME3 }}" 2>nul || ver >nul
  mkdir "out\\red4ext\\plugins\\{{ NAME3 }}" 2>nul || ver >nul
  mkdir "out\\bin\\x64\\CrashReporter" 2>nul || ver >nul

_cleanup:
  del /Q build\{{ NAME1 }}.obj
  del /Q build\{{ NAME2 }}.obj
  del /Q build\{{ NAME3 }}.exp
  del /Q build\{{ NAME3 }}.lib
  del /Q build\d3d9.exp
  del /Q build\d3d9.lib
  copy /Y build\{{ NAME3 }}.dll out\red4ext\plugins\{{ NAME3 }}
  copy /Y build\d3d9.dll out\bin\x64\CrashReporter
  copy /Y {{ NAME3 }}.reds out\r6\scripts\{{ NAME3 }}

build: _setup
  just dump_dll C:\Windows\system32 d3d9
  python symbols.py
  call {{ MSVC }} x64 && \
    cl /std:c++20 /nologo /O2 /MT /LD /W3 /WX /EHsc /Iinclude /Fo"build\\" /Fe"build\\{{ NAME3 }}.dll" \
      {{ NAME1 }}.cc \
      /link /DYNAMICBASE /NXCOMPAT && \
    cl /std:c17 /nologo /O2 /MT /LD /W3 /WX /Fo"build\\" /Fe"build\\d3d9.dll" \
      {{ NAME2 }}.c \
      /link /DYNAMICBASE /NXCOMPAT
  just _cleanup
  if exist out\CrashRestart.zip del /Q out\CrashRestart.zip
  powershell -Command "Compress-Archive -Path 'out\\*' -DestinationPath 'out\\CrashRestart.zip' -CompressionLevel NoCompression"

crash:
  if not exist build mkdir build
  call {{ MSVC }} x64 && \
    cl /std:c17 /nologo /O2 /MT /LD /W3 /WX /Fo"build\\" {{ NAME4 }}.c /link /DYNAMICBASE /NXCOMPAT /OUT:"build\{{ NAME4 }}.asi"
  del /Q build\{{ NAME4 }}.obj

dump_dll dll_path="C:\\Windows\\system32" dll_name="d3d9":
  if not exist build mkdir build
  call {{ MSVC }} x64 && \
    dumpbin /exports {{ dll_path }}\{{ dll_name }}.dll> build\{{ dll_name }}.dump
