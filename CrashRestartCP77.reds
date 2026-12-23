// CET Native Settings UI CrashRestartCP77.dll
native func CrashRestart_SetBind(enabled: Bool, key: Int32) -> Void
// CrashRestartCP77.dll
native func CrashRestart_SetSessionActive(active: Bool) -> Void

@wrapMethod(PlayerPuppet)
protected cb func OnGameAttached() -> Bool {
  let result = wrappedMethod();
  CrashRestart_SetSessionActive(false);
  return result;
}

@wrapMethod(PlayerPuppet)
protected cb func OnMakePlayerVisibleAfterSpawn(evt: ref<EndGracePeriodAfterSpawn>) -> Bool {
  let result = wrappedMethod(evt);
  if !GameInstance.GetSystemRequestsHandler().IsPreGame() {
    CrashRestart_SetSessionActive(true);
  }
  return result;
}
