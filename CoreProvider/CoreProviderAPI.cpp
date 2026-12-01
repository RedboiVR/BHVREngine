/*
    Full core provider API system.
*/

#include "CoreProviderAPI.hpp"
#include "Geometry.hpp"

namespace BHVR::Core {
    void InitCoreProviderAPI(lua_State* L){
        lua_newtable(L);
        // Initialize geometry table.
        BHVR::Core::Geometry::InitGeometry(L);
        // require "CoreProviderAPI"
        lua_setfield(L, -2, "CoreProviderAPI");
    }
}