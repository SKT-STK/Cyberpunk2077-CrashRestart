local enabled = false
local bind = "IK_NumPeriod"

local function apply()
  local vk = tonumber(EnumInt(Enum.new("EInputKey", bind)))
  Game.CrashRestart_SetBind(enabled, vk)
end

local function save()
  local file = io.open("settings.json", "w")
  if file then
    file:write(json.encode({ enabled = enabled, bind = bind }))
    file:close()
  end
end

local function load()
  local file = io.open("settings.json", "r")
  if not file then return end
  local ok, data = pcall(json.decode, file:read("*a"))
  file:close()
  if not ok or type(data) ~= "table" then return end
  if type(data.enabled) == "boolean" then enabled = data.enabled end
  if type(data.bind) == "string" then bind = data.bind end
end

registerForEvent("onInit", function()
  load()
  apply()

  local nativeSettings = GetMod("nativeSettings")
  if not nativeSettings then
    print("[CrashRestart] Native Settings UI is not installed")
    return
  end

  nativeSettings.addTab("/crashRestart", "Crash Restart")

  nativeSettings.addSwitch(
    "/crashRestart",
    "Enable crash bind",
    "Allow the crash bind to crash the game.",
    enabled,
    false,
    function(value)
      enabled = value
      apply()
      save()
    end)

  nativeSettings.addKeyBinding(
    "/crashRestart",
    "Crash bind",
    "Key that crashes the game.",
    bind,
    "IK_NumPeriod",
    false,
    function(key)
      bind = key
      apply()
      save()
    end)
end)
