/*
    BHVR BasicAPI Implementation.
*/

#include "Implementation.hpp"

#include <cstring>
#include <new>

using namespace BHVR::BasicAPI;

template <typename T>
static T* Push(lua_State* L){
    void *storage = lua_newuserdatauv(L, sizeof(T), 0);
    return new (storage) T{};
}

// Initializer methods
static int Vector(lua_State* L){
    const char *str = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);

    if (!strcmp(str, "Vec3")) {
        lua_rawgeti(L, 2, 1);
        float x = (float)luaL_checknumber(L, -1);
        lua_pop(L, 1);
        lua_rawgeti(L, 2, 2);
        float y = (float)luaL_checknumber(L, -1);
        lua_pop(L, 1);
        lua_rawgeti(L, 2, 3);
        float z = (float)luaL_checknumber(L, -1);
        lua_pop(L, 1);
        Vec3* vec = Push<Vec3>(L);

        luaL_getmetatable(L, "BHVR.Vec3");
        lua_setmetatable(L, -2);

        vec->x = x;
        vec->y = y;
        vec->z = z;
    }else if (!strcmp(str, "Vec2")) {
        lua_getfield(L, 2, "x");
        float x = (float)luaL_checknumber(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 2, "y");
        float y = (float)luaL_checknumber(L, -1);
        lua_pop(L, 1);
        Vec2* vec = Push<Vec2>(L);

        luaL_getmetatable(L, "BHVR.Vec2");
        lua_setmetatable(L, -2);

        vec->x = x;
        vec->y = y;
    }else{
    return luaL_error(L, "[BHVR]: %s is not a valid vector type.", str);
    }

    return 1;
}

static int Vec3__Index(lua_State* L){
    Vec3* vec = (Vec3*)luaL_checkudata(L, 1, "BHVR.Vec3");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "x")) {
        lua_pushnumber(L, vec->x);
    }else if (!strcmp(str, "y")) {
        lua_pushnumber(L, vec->y);
    }else if (!strcmp(str, "z")) {
        lua_pushnumber(L, vec->z);
    }else{
        lua_pushnil(L);
    }

    return 1;
}

static int Vec2__Index(lua_State* L){
    Vec2* vec = (Vec2*)luaL_checkudata(L, 1, "BHVR.Vec2");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "x")) {
        lua_pushnumber(L, vec->x);
    }else if (!strcmp(str, "y")) {
        lua_pushnumber(L, vec->y);
    }else{
        lua_pushnil(L);
    }

    return 1;
}

static int Trans3__Index(lua_State* L){
    Transform3* trans = (Transform3*)luaL_checkudata(L, 1, "BHVR.Trans3");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Position")) {
        Vec3 trans_pos = trans->Position;
        Vec3 *pos = Push<Vec3>(L);
        pos->x = trans_pos.x;
        pos->y = trans_pos.y;
        pos->z = trans_pos.z;
    }else if (!strcmp(str, "Rotation")) {
        Vec3 trans_rot = trans->Rotation;
        Vec3 *rot = Push<Vec3>(L);
        rot->x = trans_rot.x;
        rot->y = trans_rot.y;
        rot->z = trans_rot.z;
    }else if (!strcmp(str, "Scale")) {
        Vec3 trans_scl = trans->Scale;
        Vec3 *scl = Push<Vec3>(L);
        scl->x = trans_scl.x;
        scl->y = trans_scl.y;
        scl->z = trans_scl.z;
    }else{
        lua_pushnil(L);
    }

    return 1;
}

static int Trans2__Index(lua_State* L){
    Transform2* trans = (Transform2*)luaL_checkudata(L, 1, "BHVR.Trans2");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Position")){
        Vec2 trans_pos = trans->Position;
        Vec2 *pos = Push<Vec2>(L);
        pos->x = trans_pos.x;
        pos->y = trans_pos.y;
    }else if (!strcmp(str, "Rotation")){
        lua_pushnumber(L, (double)trans->Rotation);
    }else if (!strcmp(str, "Scale")){
        Vec2 trans_scl = trans->Scale;
        Vec2 *scl = Push<Vec2>(L);
        scl->x = trans_scl.x;
        scl->y = trans_scl.y;
    }else{
        lua_pushnil(L);
    }

    return 1;
}

static int Transform(lua_State* L){
    const char *str = luaL_checkstring(L, 1);

    if (!strcmp(str, "Transform3")) {
        Vec3* pos = (Vec3*)luaL_checkudata(L, 2, "BHVR.Vec3");
        Vec3* rot = (Vec3*)luaL_checkudata(L, 3, "BHVR.Vec3");
        Vec3* scl = (Vec3*)luaL_checkudata(L, 4, "BHVR.Vec3");

        Transform3* trans = Push<Transform3>(L);

        trans->Position = *pos;
        trans->Rotation = *rot;
        trans->Scale = *scl;
    }else if (!strcmp(str, "Transform2")) {
        Push<Transform2>(L);
    }else{
    return luaL_error(L, "[BHVR]: %s is not a valid transform type.", str);
    }

    return 1;
}

namespace BHVR::BasicAPI {
    void InitBasicAPI(lua_State* L){
        luaL_newmetatable(L, "BHVR.Vec3");
        lua_pushcfunction(L, Vec3__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Vec2");
        lua_pushcfunction(L, Vec2__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Trans3");
        lua_pushcfunction(L, Trans3__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Trans2");
        lua_pushcfunction(L, Trans2__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        lua_newtable(L);

        lua_pushcfunction(L, Vector);
        lua_setfield(L, -2, "Vector");

        lua_pushcfunction(L, Transform);
        lua_setfield(L, -2, "Transform");
    }
}