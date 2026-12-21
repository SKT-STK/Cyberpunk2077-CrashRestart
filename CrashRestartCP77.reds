// CrashRestartCP77.dll
native func SetSessionActive(active: Bool) -> Void

@wrapMethod(PlayerPuppet)
protected cb func OnGameAttached() -> Bool {
  let result = wrappedMethod();
  SetSessionActive(false);
  return result;
}

@wrapMethod(PlayerPuppet)
protected cb func OnMakePlayerVisibleAfterSpawn(evt: ref<EndGracePeriodAfterSpawn>) -> Bool {
  let result = wrappedMethod(evt);
  if !GameInstance.GetSystemRequestsHandler().IsPreGame() {
    SetSessionActive(true);
  }
  return result;
}
