/*
    BHVR BasicAPI Implementation.
*/

#pragma once

// Extern Lua, Lualib, Lauxlib
#include "../Lua/lua.hpp"

namespace BHVR::BasicAPI {
    void InitBasicAPI(lua_State* L);

    // Vectors
    struct Vec3 {
        float x;
        float y;
        float z;
    };

    struct Vec2 {
        float x;
        float y;
    };

    struct Transform3 {
        Vec3 Position;
        Vec3 Rotation;
        Vec3 Scale;
    };

    // To account for padding
    struct Transform2 {
        Vec2 Position;
        float Rotation;
        Vec2 Scale;
    };
}
