/*
    BHVR's Core Geometry Provider.
    BHVR will restrict quite literally almost everything to just
    vertex
    edge
    face
    plane
    mesh
*/

#pragma once

#include <vector>
#include <cstdint>

// Extern Lua, Lualib, Lauxlib
#include "../Lua/lua.hpp"

#include "../BasicAPI/Implementation.hpp"

// API systems
namespace BHVR::Core::Geometry {
    void InitGeometry(lua_State* L);
    struct Vertex {
        BHVR::BasicAPI::Vec3 Position;
        BHVR::BasicAPI::Vec3 Normal;
        uint32_t vid;
    };
    struct Edge {
        uint32_t v1;
        uint32_t v2;
        uint32_t eid;
    };
    // strict 3 vertex and edge count
    struct Face {
        uint32_t Vertices[3];
        uint32_t Edges[3];
        uint32_t fid;
    };
    struct Plane {
        Vertex Origin;
        BHVR::BasicAPI::Vec3 Normal;
    };
    struct Mesh {
        std::vector<Face> Faces;
    };
}