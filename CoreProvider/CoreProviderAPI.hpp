#pragma once

// Extern Lua, Lualib, Lauxlib
#include "../Lua/lua.hpp"

namespace BHVR::Core {
    void luaopen_CoreProviderAPI(lua_State* L);
}