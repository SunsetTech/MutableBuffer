#ifdef COMPAT53_PREFIX
	#include <compat-5.3.h>
#endif
#include "LuaAPI.h"
#include <LuaMacros/Macros.h>
#include <Lua_StructBind/StructBind.h>

int luaopen_MutableBuffer(lua_State* L) {
	StructBind_Init(L);
	lua_newtable(L);
		M_SetField(M_Export_API(MutableBuffer_New),"New");
		M_SetField(M_Export_API(MutableBuffer_Read),"Read");
		M_SetField(M_Export_API(MutableBuffer_Trim),"Trim");
		M_SetField(M_Export_API(MutableBuffer_Move),"Move");
		M_SetField(M_Export_API(MutableBuffer_Write),"Write");
		M_SetField(M_Export_API(MutableBuffer_Size),"Size");
		M_SetField(M_Export_API(MutableBuffer_Capacity),"Capacity");
	return 1;
}

int luaopen_MutableBuffer_Lua5_1(lua_State* L) {
	return luaopen_MutableBuffer(L);
}

int luaopen_MutableBuffer_Lua5_2(lua_State* L) {
	return luaopen_MutableBuffer(L);
}

int luaopen_MutableBuffer_Lua5_3(lua_State* L) {
	return luaopen_MutableBuffer(L);
}


