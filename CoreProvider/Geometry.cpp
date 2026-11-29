/*
    BHVR's Core Geometry Implementation.
*/

#include <cstring>
#include "Geometry.hpp"

using namespace BHVR::Core::Geometry;

template <typename T>
static T* Push(lua_State* L){
    void *storage = lua_newuserdatauv(L, sizeof(T), 0);
    return new (storage) T{};
}

// i had to write this god forsaken function 3 TIMES.
static int Instantiate(lua_State* L){
    const char *str = luaL_checkstring(L, 1);

    if (!strcmp(str, "Vertex")) {
        Push<Vertex>(L);
    }else if (!strcmp(str, "Edge")) {
        Push<Edge>(L);
    }else if (!strcmp(str, "Plane")) {
        Push<Plane>(L);
    }else if (!strcmp(str, "Face")) {
        Push<Face>(L);
    }else if (!strcmp(str, "Mesh")) {
        Push<Mesh>(L);
    }else{
        return luaL_error(L, "[BHVR]: %s is an unknown geometric type.", str);
    }
    return 1;
}

static int Vertex__Index(lua_State* L){
    Vertex* Vert = (Vertex*)luaL_checkudata(L, 1, "BHVR.Geometry.Vertex");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Position")) {
        BHVR::BasicAPI::Vec3 *pos = Push<BHVR::BasicAPI::Vec3>(L);
        *pos = Vert->Position;
    }else if (!strcmp(str, "Normal")) {
        BHVR::BasicAPI::Vec3 *norm = Push<BHVR::BasicAPI::Vec3>(L);
        *norm = Vert->Normal;
    }else if (!strcmp(str, "vid")) {
        lua_pushnumber(L, (double)Vert->vid);
    }else {
        lua_pushnil(L);
    }

    if (!strcmp(str, "Position") || !strcmp(str, "Normal")) {
        luaL_getmetatable(L, "BHVR.Vec3");
        lua_setmetatable(L, -2);
    }

    return 1;
}

static int Edge__Index(lua_State* L){
    Edge* edge = (Edge*)luaL_checkudata(L, 1, "BHVR.Geometry.Edge");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "v1")) {
        lua_pushnumber(L, (double)edge->v1);
    }else if (!strcmp(str, "v2")) {
        lua_pushnumber(L, (double)edge->v2);
    }else if (!strcmp(str, "eid")){
        lua_pushnumber(L, (double)edge->eid);
    }else{
        lua_pushnil(L);
    }
    return 1;
}

static int Face__Index(lua_State* L){
    Face *face = (Face*)luaL_checkudata(L, 1, "BHVR.Geometry.Face");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Vertices")) {
        lua_createtable(L, 3, 0);

        for (int i=0; i<3; i++) {
            lua_pushnumber(L, (double)face->Vertices[i]);
            lua_rawseti(L, -2, i + 1);
        }
    }else if (!strcmp(str, "Edges")) {
        lua_createtable(L, 3, 0);
        
        for (int i=0; i<3; i++) {
            lua_pushnumber(L, (double)face->Edges[i]);
            lua_rawseti(L, -2, i+1);
        }
    }else if (!strcmp(str, "fid")) {
        lua_pushnumber(L, (double)face->fid);
    }else{
        lua_pushnil(L);
    }

    return 1;
}

static int Plane__Index(lua_State* L){
    Plane* plane = (Plane*)luaL_checkudata(L, 1, "BHVR.Geometry.Plane");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Origin")) {
        Vertex *vert = Push<Vertex>(L);
        *vert = plane->Origin;
    }else if (!strcmp(str, "Normal")) {
        BHVR::BasicAPI::Vec3 *vec = Push<BHVR::BasicAPI::Vec3>(L);
        *vec = plane->Normal;
    }else{
        lua_pushnil(L);
    }
    return 1;
}

static int Mesh__Index(lua_State* L){
    Mesh* mesh = (Mesh*)luaL_checkudata(L, 1, "BHVR.Geometry.Mesh");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "FaceCount")) {
        lua_pushinteger(L, (lua_Integer)mesh->Faces.size());
    }else if (!strcmp(str, "Faces")) {
        lua_createtable(L, (int)mesh->Faces.size(), 0);
        for (int i=0; i<(int)mesh->Faces.size(); i++){
            Face* face = Push<Face>(L);
            *face = mesh->Faces[i];

            luaL_getmetatable(L, "BHVR.Geometry.Face");
            lua_setmetatable(L, -2);

            lua_rawseti(L, -2, (lua_Integer)i+1);
        }
    }else{
        lua_pushnil(L);
    }
    return 1;
}

namespace BHVR::Core::Geometry {
    void InitGeometry(lua_State* L) {
        luaL_newmetatable(L, "BHVR.Geometry.Vertex");
        lua_pushcfunction(L, Vertex__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Edge");
        lua_pushcfunction(L, Edge__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Face");
        lua_pushcfunction(L, Face__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Plane");
        lua_pushcfunction(L, Plane__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Mesh");
        lua_pushcfunction(L, Mesh__Index);
        lua_setfield(L, -2, "__index");
        lua_pop(L, 1);

        // require "CoreProviderAPI"
        lua_newtable(L);
        // Create instantiate function
        lua_pushcfunction(L, Instantiate);
        lua_setfield(L, -2, "Instantiate");
        // CoreProviderAPI.Geometry
        lua_setfield(L, -2, "Geometry");
    }
}