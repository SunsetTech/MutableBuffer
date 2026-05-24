#ifdef COMPAT53_PREFIX
	#include <compat-5.3.h>
#endif
#include "LuaAPI.h"
#include "MutableBuffer.h"
#include "Class.h"
#include <Lua_StructBind/StructBind.h>
#include <lauxlib.h>

M_Def_API(MutableBuffer_New) {
	size_t InitialCapacity = 32;
	if (!lua_isnoneornil(L,1)) {
		InitialCapacity = luaL_checkinteger(L,1);
	}
	
	StructBind_Userdata_Settings Settings;
		Settings.IsOwnable = false;
		Settings.IsReferenceable = true;
		Settings.IsConst = false;
		Settings.Copy = NULL;
		Settings.Modify = NULL;
		Settings.Destroy = MutableBuffer_Class_Destructor;
	
	StructBind_Userdata* Userdata = StructBind_Wrap_Allocate(
		L,sizeof(MutableBuffer),
		StructBind_Allocator_FromUserdata,
		MutableBuffer_Class_AttachMetamethods,
		Settings
	);
	MutableBuffer_Init(Userdata->Info.Address,InitialCapacity);

	return 1;
}

M_Def_API(MutableBuffer_Read) {
	StructBind_Userdata* Userdata = lua_touserdata(L,1);
	MutableBuffer* Buffer = Userdata->Info.Address;
	size_t From = 0;
	if (!lua_isnoneornil(L,2)) {
		From = luaL_checkinteger(L,2) - 1;
	}

	size_t Length = Buffer->Size;
	if (!lua_isnoneornil(L,3)) {
		Length = luaL_checkinteger(L,3);
	}
	
	MutableBuffer_Clamp(Buffer, &From, &Length);
	const char* ReadBuffer = Buffer->Data + From;
	lua_pushlstring(L,ReadBuffer,Length);
	return 1;
}

M_Def_API(MutableBuffer_Trim) {
	StructBind_Userdata* Userdata = lua_touserdata(L,1);
	MutableBuffer* Buffer = Userdata->Info.Address;

	size_t To = luaL_checkinteger(L,2) - 1;
	
	MutableBuffer_Trim(Buffer, To);
	return 0;
}

M_Def_API(MutableBuffer_Move) {
	StructBind_Userdata* Userdata = lua_touserdata(L,1);
	MutableBuffer* Buffer = Userdata->Info.Address;

	size_t Count = luaL_checkinteger(L, 2);
	
	size_t From = luaL_checkinteger(L, 3) - 1;
	
	size_t To = luaL_checkinteger(L, 4) - 1;
	
	MutableBuffer_Move(Buffer, Count, From, To);
	return 1;
}

M_Def_API(MutableBuffer_Write) {
	StructBind_Userdata* Userdata = lua_touserdata(L,1);
	MutableBuffer* Buffer = Userdata->Info.Address;
	
	size_t Length;
	const char* WriteBuffer = luaL_checklstring(L,2,&Length);
	
	size_t Position = Buffer->Size-1;
	if (!lua_isnoneornil(L,3)) {
		Position = luaL_checkinteger(L,3) - 1;
	}

	bool Success = MutableBuffer_Write(Buffer,&Position,WriteBuffer,Length);
	lua_pushboolean(L,Success);
	lua_pushinteger(L,Position);
	
	return 2;
}

M_Def_API(MutableBuffer_Size) {
	StructBind_Userdata* Userdata = lua_touserdata(L,1);
	MutableBuffer* Buffer = Userdata->Info.Address;
	lua_pushinteger(L,Buffer->Size);
	return 1;
}

M_Def_API(MutableBuffer_Capacity) {
	StructBind_Userdata* Userdata = lua_touserdata(L,1);
	MutableBuffer* Buffer = Userdata->Info.Address;
	lua_pushinteger(L,Buffer->Capacity);
	return 1;
}
