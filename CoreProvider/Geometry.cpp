/*
    BHVR's Core Geometry Implementation.
*/

#include <cstring>
#include <new>
#include "Geometry.hpp"

using namespace BHVR::Core::Geometry;

// A template that pushes userdata in a single function.
template <typename T>
static T* Push(lua_State* L, const char *metatable_name){
    void *storage = lua_newuserdatauv(L, sizeof(T), 0);
    T* obj = new (storage) T{};

    luaL_getmetatable(L, metatable_name);
    lua_setmetatable(L, -2);

    return obj;
}

// i had to write this god forsaken function 3 TIMES.
// Initializes a geometric userdata type
static int Instantiate(lua_State* L){
    const char *str = luaL_checkstring(L, 1);

    if (!strcmp(str, "Vertex")) {
        Push<Vertex>(L, "BHVR.Geometry.Vertex");
    }else if (!strcmp(str, "Edge")) {
        Push<Edge>(L, "BHVR.Geometry.Edge");
    }else if (!strcmp(str, "Plane")) {
        Push<Plane>(L, "BHVR.Geometry.Plane");
    }else if (!strcmp(str, "Face")) {
        Push<Face>(L, "BHVR.Geometry.Face");
    }else if (!strcmp(str, "Mesh")) {
        Push<Mesh>(L, "BHVR.Geometry.Mesh");
    }else{
        return luaL_error(L, "[BHVR]: %s is an unknown geometric type.", str);
    }
    return 1;
}

static int Vertex__Index(lua_State* L){
    Vertex* Vert = (Vertex*)luaL_checkudata(L, 1, "BHVR.Geometry.Vertex");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Position")) {
        BHVR::BasicAPI::Vec3 *pos = Push<BHVR::BasicAPI::Vec3>(L, "BHVR.Vec3");
        *pos = Vert->Position;
    }else if (!strcmp(str, "Normal")) {
        BHVR::BasicAPI::Vec3 *norm = Push<BHVR::BasicAPI::Vec3>(L, "BHVR.Vec3");
        *norm = Vert->Normal;
    }else if (!strcmp(str, "vid")) {
        lua_pushnumber(L, (double)Vert->vid);
    }else {
        lua_pushnil(L);
    }

    return 1;
}

static int Vertex__NewIndex(lua_State* L){
    Vertex* vert = (Vertex*)luaL_checkudata(L, 1, "BHVR.Geometry.Vertex");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Position")) {
        BHVR::BasicAPI::Vec3* vec = (BHVR::BasicAPI::Vec3*)luaL_checkudata(L, 3, "BHVR.Vec3");
        vert->Position = *vec;
    }else if (!strcmp(str, "Normal")) {
        BHVR::BasicAPI::Vec3* vec = (BHVR::BasicAPI::Vec3*)luaL_checkudata(L, 3, "BHVR.Vec3");
        vert->Normal = *vec;
    }else{
        return luaL_error(L, "%s Cannot be edited.", str);
    }
    return 0;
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

static int Edge__NewIndex(lua_State* L){
    Edge* edge = (Edge*)luaL_checkudata(L, 1, "BHVR.Geometry.Edge");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "v1")) {
        edge->v1 = (uint32_t)luaL_checkinteger(L, 3);
    }else if (!strcmp(str, "v2")) {
        edge->v2 = (uint32_t)luaL_checkinteger(L, 3);
    }else{
        return luaL_error(L, "%s Cannot be edited.", str);
    }
    return 0;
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

static int Face__NewIndex(lua_State* L){
    Face* face = (Face*)luaL_checkudata(L, 1, "BHVR.Geometry.Face");
    const char *str = luaL_checkstring(L, 2);
    
    if (!strcmp(str, "Vertices")) {
        luaL_checktype(L, 3, LUA_TTABLE);

        for (size_t i=0; i<3; i++) {
            lua_rawgeti(L, 3, (lua_Integer)i+1);
            face->Vertices[i] = (uint32_t)luaL_checkinteger(L, -1);
            lua_pop(L, 1);
        }
    }else if (!strcmp(str, "Edges")) {
        luaL_checktype(L, 3, LUA_TTABLE);

        for (size_t i=0; i<3; i++) {
            lua_rawgeti(L, 3, (lua_Integer)i+1);
            face->Edges[i] = (uint32_t)luaL_checkinteger(L, -1);
            lua_pop(L, 1);
        }
    }else{
        return luaL_error(L, "%s Cannot be edited.", str);
    }

    return 0;
}

static int Plane__Index(lua_State* L){
    Plane* plane = (Plane*)luaL_checkudata(L, 1, "BHVR.Geometry.Plane");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Origin")) {
        Vertex *vert = Push<Vertex>(L, "BHVR.Geometry.Vertex");
        *vert = plane->Origin;
    }else if (!strcmp(str, "Normal")) {
        BHVR::BasicAPI::Vec3 *vec = Push<BHVR::BasicAPI::Vec3>(L, "BHVR.Vec3");
        *vec = plane->Normal;
    }else{
        lua_pushnil(L);
    }

    if (!strcmp(str, "Origin")) {
        luaL_getmetatable(L, "BHVR.Geometry.Vertex");
        lua_setmetatable(L, -2);
    }else if (!strcmp(str, "Normal")) {
        luaL_getmetatable(L, "BHVR.Vec3");
        lua_setmetatable(L, -2);
    }

    return 1;
}

static int Plane__NewIndex(lua_State* L){
    Plane* plane = (Plane*)luaL_checkudata(L, 1, "BHVR.Geometry.Plane");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Origin")) {
        Vertex* vert = (Vertex*)luaL_checkudata(L, 3, "BHVR.Geometry.Vertex");
        plane->Origin = *vert;
    }else if (!strcmp(str, "Normal")) {
        BHVR::BasicAPI::Vec3* vec = (BHVR::BasicAPI::Vec3*)luaL_checkudata(L, 3, "BHVR.Vec3");
        plane->Normal = *vec;
    }else{
        return luaL_error(L, "%s Cannot be edited.", str);
    }

    return 0;
}

static int Mesh__Index(lua_State* L){
    Mesh* mesh = (Mesh*)luaL_checkudata(L, 1, "BHVR.Geometry.Mesh");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "FaceCount")) {
        lua_pushinteger(L, (lua_Integer)mesh->Faces.size());
    }else if (!strcmp(str, "Faces")) {
        lua_createtable(L, (int)mesh->Faces.size(), 0);
        for (int i=0; i<(int)mesh->Faces.size(); i++){
            Face* face = Push<Face>(L, "BHVR.Geometry.Face");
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

static int Mesh__NewIndex(lua_State* L){
    Mesh* mesh = (Mesh*)luaL_checkudata(L, 1, "BHVR.Geometry.Mesh");
    const char *str = luaL_checkstring(L, 2);

    if (!strcmp(str, "Faces")) {
        luaL_checktype(L, 3, LUA_TTABLE);
        size_t count = lua_rawlen(L, 3);

        mesh->Faces.clear();
        mesh->Faces.reserve(count);

        for (size_t i=0; i<count; i++){
            lua_rawgeti(L, 3, (lua_Integer)i+1);

            Face* face = (Face*)luaL_checkudata(L, -1, "BHVR.Geometry.Face");
            mesh->Faces.push_back(*face);

            lua_pop(L, 1);
        }
    }else{
        return luaL_error(L, "%s Cannot be edited.", str);
    }

    return 0;
}

static int Mesh__gc(lua_State* L){
    Mesh* mesh = (Mesh*)luaL_checkudata(L, 1, "BHVR.Geometry.Mesh");
    mesh->~Mesh();
    return 0;
}

// Geometry namespace.
namespace BHVR::Core::Geometry {
    // Initializer for CoreProviderAPI.
    void InitGeometry(lua_State* L) {
        luaL_newmetatable(L, "BHVR.Geometry.Vertex");
        lua_pushcfunction(L, Vertex__Index);
        lua_setfield(L, -2, "__index");
        lua_pushcfunction(L, Vertex__NewIndex);
        lua_setfield(L, -2, "__newindex");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Edge");
        lua_pushcfunction(L, Edge__Index);
        lua_setfield(L, -2, "__index");
        lua_pushcfunction(L, Edge__NewIndex);
        lua_setfield(L, -2, "__newindex");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Face");
        lua_pushcfunction(L, Face__Index);
        lua_setfield(L, -2, "__index");
        lua_pushcfunction(L, Face__NewIndex);
        lua_setfield(L, -2, "__newindex");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Plane");
        lua_pushcfunction(L, Plane__Index);
        lua_setfield(L, -2, "__index");
        lua_pushcfunction(L, Plane__NewIndex);
        lua_setfield(L, -2, "__newindex");
        lua_pop(L, 1);

        luaL_newmetatable(L, "BHVR.Geometry.Mesh");
        lua_pushcfunction(L, Mesh__Index);
        lua_setfield(L, -2, "__index");
        lua_pushcfunction(L, Mesh__gc);
        lua_setfield(L, -2, "__gc");
        lua_pushcfunction(L, Mesh__NewIndex);
        lua_setfield(L, -2, "__newindex");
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