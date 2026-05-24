local Compatibility = require"Moonrise.Compatibility"

---@class MutableBuffer: userdata
local __MutableBuffer = {}

---@param At integer
---@param Count integer
---@return string|boolean Result 
---@diagnostic disable-next-line:unused-local
function __MutableBuffer:Read(At, Count)
	---@diagnostic disable-next-line: missing-return
end

---@param To integer
function __MutableBuffer:Trim(To)
end

---@param Count integer
---@param From integer
---@param To integer
function __MutableBuffer:Move(Count,From,To)
end

---@param String string
---@param At integer?
---@diagnostic disable-next-line:unused-local
function __MutableBuffer:Write(String, At)
end

---@return integer Size
function __MutableBuffer:Size()
	---@diagnostic disable-next-line: missing-return
end

---@class MutableBuffer.Module
local __Module = {}

---@param InitialCapacity integer?
---@return MutableBuffer
function __Module.New(InitialCapacity)
	---@diagnostic disable-next-line:missing-return
end

local Module
if Compatibility.Version.LuaJIT.Is() then
	Module = require"MutableBuffer.LuaJIT"
elseif Compatibility.Version.Standard.Exactly(5,1) then
	Module = require"MutableBuffer.Lua5_1"
elseif Compatibility.Version.Standard.Exactly(5,2) then
	Module = require"MutableBuffer.Lua5_2"
elseif Compatibility.Version.Standard.Exactly(5,3) then
	Module = require"MutableBuffer.Lua5_3"
else
	error"Lua version not supported"
end
---@cast Module MutableBuffer.Module
return Module
