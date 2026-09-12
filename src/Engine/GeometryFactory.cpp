#include "pch.h"
#include "GeometryFactory.h"
#include "Geometry.h"
#include "ObjLoader.h"
#include "Utils.h"

Vector<Geometry> GeometryFactory::LoadGeometry(String const _path)
{
    ObjLoader obj(_path);
    obj.ParseObj();

    Vector<Geometry> result;

    for (SubMesh const& mesh : obj.subMeshs)
    {
        if (mesh.indices.size() <= 0)
            continue;

        Geometry geo;
        geo.name = mesh.name;
        geo.material = mesh.material;
        geo.smoothingGroup = mesh.smoothingGroup;

        Vector<Vertex> tempVertices;
        Vector<uint32> tempIndices;

        for (Face const& face : mesh.indices)
        {
            if (face.index.size() == 3)
            {

                uint32 start = uint32(tempVertices.size());
                for (Format const& f : face.index)
                {
                    Vertex v{};
                    v.pos.x = -obj.globalData.pos[f.vindex].x;
                    v.pos.y = obj.globalData.pos[f.vindex].y;
                    v.pos.z = obj.globalData.pos[f.vindex].z;

                    Vector3f normal = f.vnindex != MAX_VALUE ? obj.globalData.normal[f.vnindex] : Vector3f{ 0,0,0 };
                    v.normal = normal;

                    v.tex.x = obj.globalData.tex[f.vtindex].x;
                    v.tex.y = -obj.globalData.tex[f.vtindex].y;

                    v.color = { 1.0f, 1.0f, 1.0f, 1.0f };
                    tempVertices.push_back(v);
                }
                tempIndices.push_back(start + 0);
                tempIndices.push_back(start + 2);
                tempIndices.push_back(start + 1);
            }
            else if (face.index.size() > 3)
            {

                Vector<Vector3f> facePositions;
                for (Format const& f : face.index)
                    facePositions.push_back(obj.globalData.pos[f.vindex]);

                Vector<Vector2f> projected = ProjectToPlane(facePositions);
                Vector<uint32> triIndices = Triangulate(projected);


                uint32 start = uint32(tempVertices.size());
                for (Format const& f : face.index)
                {
                    Vertex v{};
                    v.pos = obj.globalData.pos[f.vindex];

                    Vector3f normal = f.vnindex != MAX_VALUE
                        ? obj.globalData.normal[f.vnindex]
                        : Vector3f{ 0,0,0 };
                    v.normal = -normal;

                    v.tex.x = obj.globalData.tex[f.vtindex].x;
                    v.tex.y = -obj.globalData.tex[f.vtindex].y;

                    //v.tex.x = f.vtindex != MAX_VALUE ? obj.globalData.tex[f.vtindex].y : 0;
                    //v.tex.y = f.vtindex != MAX_VALUE ? obj.globalData.tex[f.vtindex].x : 0;

                    v.color = { 1.0f, 1.0f, 1.0f, 1.0f };
                    tempVertices.push_back(v);
                }
                for (uint32 i = 0; i + 2 < triIndices.size(); i += 3)
                {
                    tempIndices.push_back(start + triIndices[i + 0]);
                    tempIndices.push_back(start + triIndices[i + 2]);
                    tempIndices.push_back(start + triIndices[i + 1]);
                }
            }
        }
        geo.vertexCount = uint32(tempVertices.size());
        geo.vertices = new Vertex[geo.vertexCount];
        std::copy(tempVertices.begin(), tempVertices.end(), geo.vertices);

        geo.indexCount = uint32(tempIndices.size());
        geo.indices = new uint32[geo.indexCount];
        std::copy(tempIndices.begin(), tempIndices.end(), geo.indices);

        Vector3f max = geo.vertices[0].pos;
        Vector3f min = geo.vertices[0].pos;

        //find faster methode this is very slow
        for (int i = 0; i < geo.vertexCount; i++)
        {
            if (max.x < geo.vertices[i].pos.x)
            {
                max.x = geo.vertices[i].pos.x;
            }
            if (max.y < geo.vertices[i].pos.y)
            {
                max.y = geo.vertices[i].pos.y;
            }
            if (max.z < geo.vertices[i].pos.z)
            {
                max.z = geo.vertices[i].pos.z;
            }

            if (min.x > geo.vertices[i].pos.x)
            {
                min.x = geo.vertices[i].pos.x;
            }
            if (min.y > geo.vertices[i].pos.y)
            {
                min.y = geo.vertices[i].pos.y;
            }
            if (min.z > geo.vertices[i].pos.z)
            {
                min.z = geo.vertices[i].pos.z;
            }
        }

        Vector3f center = (max + min) * 0.5f;
        Vector3f extent = (max - min) * 0.5f;

        geo.geoBounds.Center = center;
        geo.geoBounds.Extents = extent;
        geo.centerOffset = center;

        result.push_back(geo);
    }

    return result;
}

Geometry GeometryFactory::BuildBox(float _width, float _height, float _length, Vector4f _color)
{
    Geometry geo;
    geo.vertices = nullptr;
    geo.indices = nullptr;

    geo.vertices = new Vertex[24];
    geo.indices = new uint32[36];

    float w = (float)_width;
    float h = (float)_height;
    float l = (float)_length;

    // On d�finit les 24 sommets (4 par face)
    // Position, Normale, UV, Couleur
    Vertex v[24] = {
        // Face Avant (Z+) : Normale (0,0,1)
        { {-w, -h,  -l}, {0,0,1}, {0,1},_color }, // 0: Bas-Gauche
        { {-w,  h,  -l}, {0,0,1}, {0,0},_color }, // 1: Haut-Gauche
        { { w,  h,  -l}, {0,0,1}, {1,0},_color }, // 2: Haut-Droite
        { { w, -h,  -l}, {0,0,1}, {1,1},_color }, // 3: Bas-Droite

        // Face Arri�re (Z-) : Normale (0,0,-1)
        { { w, -h, l}, {0,0,-1}, {0,1},_color }, // 4
        { { w,  h, l}, {0,0,-1}, {0,0},_color }, // 5
        { {-w,  h, l}, {0,0,-1}, {1,0},_color }, // 6
        { {-w, -h, l}, {0,0,-1}, {1,1},_color }, // 7

        // Face Haut (Y+) : Normale (0,1,0)
        { {-w,  -h,  l}, {0,1,0}, {0,1},_color }, // 8
        { {-w,  -h, -l}, {0,1,0}, {0,0},_color }, // 9
        { { w,  -h, -l}, {0,1,0}, {1,0},_color }, // 10
        { { w,  -h,  l}, {0,1,0}, {1,1},_color }, // 11

        // Face Bas (Y-) : Normale (0,-1,0)
        { {-w, h, -l}, {0,-1,0}, {0,1},_color }, // 12
        { {-w, h,  l}, {0,-1,0}, {0,0},_color }, // 13
        { { w, h,  l}, {0,-1,0}, {1,0},_color }, // 14
        { { w, h, -l}, {0,-1,0}, {1,1},_color }, // 15

        // Face Gauche (X-) : Normale (-1,0,0)
        { {w, -h, -l}, {-1,0,0}, {0,1},_color }, // 16
        { {w,  h, -l}, {-1,0,0}, {0,0},_color }, // 17
        { {w,  h,  l}, {-1,0,0}, {1,0},_color }, // 18
        { {w, -h,  l}, {-1,0,0}, {1,1},_color }, // 19

        // Face Droite (X+) : Normale (1,0,0)
        { { -w, -h,  l}, {1,0,0}, {0,1},_color }, // 20
        { { -w,  h,  l}, {1,0,0}, {0,0},_color }, // 21
        { { -w,  h, -l}, {1,0,0}, {1,0},_color }, // 22
        { { -w, -h, -l}, {1,0,0}, {1,1},_color }  // 23
    };

    for (int i = 0; i < 24; ++i) geo.vertices[i] = (v[i]);

    uint32 idx = 0; // compteur global pour les indices

    for (uint32 face = 0; face < 6; ++face)
    {
        uint32 b = face * 4; // premier vertex de la face

        geo.indices[idx++] = b;
        geo.indices[idx++] = b + 1;
        geo.indices[idx++] = b + 2;

        geo.indices[idx++] = b;
        geo.indices[idx++] = b + 2;
        geo.indices[idx++] = b + 3;
    }

    geo.geoBounds.Center = { 0,0,0 };
    geo.geoBounds.Extents = { _width,_height,_length };

    geo.vertexCount = 24;
    geo.indexCount = idx;

    return geo;
}

Geometry GeometryFactory::BuildSphere(uint32 _sliceCount, uint32 _stackCount, float _radius, Vector4f _color)
{
    Geometry geo;
    geo.vertices = new Vertex[(_stackCount + 1) * (_sliceCount + 1)];
    geo.indices = new uint32[_stackCount * _sliceCount * 6];

    for (uint32 stack = 0; stack <= _stackCount; ++stack)
    {
        float phi = DirectX::XM_PI * stack / _stackCount;
        float y = cosf(phi);
        float r = sinf(phi);

        for (uint32 slice = 0; slice <= _sliceCount; ++slice)
        {
            float theta = 2.0f * DirectX::XM_PI * slice / _sliceCount;
            float x = r * cosf(theta);
            float z = r * sinf(theta);

            Vector3f normal = { x, y, z };
            DirectX::XMStoreFloat3(&normal, DirectX::XMVector3Normalize(DirectX::XMLoadFloat3(&normal)));

            uint32 idx = stack * (_sliceCount + 1) + slice;
            geo.vertices[idx] = { {-x * _radius, -y * _radius, -z * _radius}, normal, {theta / (2 * DirectX::XM_PI), phi / DirectX::XM_PI}, _color };
        }
    }
    geo.vertexCount = (_stackCount + 1) * (_sliceCount + 1);
    uint32 idx = 0;
    for (uint32 stack = 0; stack < _stackCount; ++stack)
    {
        for (uint32 slice = 0; slice < _sliceCount; ++slice)
        {
            uint32 first = stack * (_sliceCount + 1) + slice;
            uint32 second = first + _sliceCount + 1;

            geo.indices[idx++] = first;
            geo.indices[idx++] = second;
            geo.indices[idx++] = first + 1;

            geo.indices[idx++] = second;
            geo.indices[idx++] = second + 1;
            geo.indices[idx++] = first + 1;
        }
    }

    geo.geoBounds = DirectX::BoundingBox({ 0,0,0 },{ _radius ,_radius ,_radius });

    geo.indexCount = idx;

    return geo;
}

Geometry GeometryFactory::BuildPlane(float _width, float _length, Vector4f _color)
{
    Geometry geo;
    geo.vertices = new Vertex[4];
    geo.indices = new uint32[6];

    float w = static_cast<float>(_width);
    float l = static_cast<float>(_length);

    // D�finition des 4 sommets
    Vertex v[4] =
    {
        { {-w, 0.0f, -l}, {0,-1,0}, {0,1}, _color }, // Bas-Gauche
        { {-w, 0.0f,  l}, {0,-1,0}, {0,0}, _color }, // Haut-Gauche
        { { w, 0.0f,  l}, {0,-1,0}, {1,0}, _color }, // Haut-Droite
        { { w, 0.0f, -l}, {0,-1,0}, {1,1}, _color }  // Bas-Droite
    };

    // Copier les vertices dans le tableau allou�
    for (size_t i = 0; i < 4; i++)
        geo.vertices[i] = v[i];

    // D�finir les indices pour deux triangles (sens horaire)
    uint32 idx = 0;
    uint32 quadStart = 0; // d�but du quad
    geo.indices[idx++] = quadStart;
    geo.indices[idx++] = quadStart + 1;
    geo.indices[idx++] = quadStart + 2;

    geo.indices[idx++] = quadStart;
    geo.indices[idx++] = quadStart + 2;
    geo.indices[idx++] = quadStart + 3;

    geo.geoBounds = DirectX::BoundingBox({ 0,0,0 },{_width,0.5f,_length});

    geo.vertexCount = 4;
    geo.indexCount = idx;

    return geo;
}

Geometry GeometryFactory::BuildCylinder(uint32 _sliceCount, float _radius, float _height, Vector4f _color)
{
    Geometry geo;
    // 2 cercles (bas et haut) � _sliceCount vertices
    geo.vertexCount = _sliceCount * 2;
    geo.indexCount = _sliceCount * 6; // 2 triangles par quad lat�ral

    geo.vertices = new Vertex[geo.vertexCount];
    geo.indices = new uint32[geo.indexCount];

    float halfHeight = _height * 0.5f;

    // Remplissage des vertices (bas et haut)
    for (uint32 slice = 0; slice < _sliceCount; ++slice)
    {
        float theta = 2.0f * DirectX::XM_PI * slice / _sliceCount;
        float x = cosf(theta);
        float z = sinf(theta);

        // Vertex bas
        geo.vertices[slice] = { {x * _radius, -halfHeight, z * _radius}, {-x,0,-z}, {slice / static_cast<float>(_sliceCount),0}, _color };
        // Vertex haut
        geo.vertices[slice + _sliceCount] = { {x * _radius, halfHeight, z * _radius}, {-x,0,-z}, {slice / static_cast<float>(_sliceCount),1}, _color };
    }

    // Remplissage des indices pour les quads lat�raux
    uint32 idx = 0;
    for (uint32 slice = 0; slice < _sliceCount; ++slice)
    {
        uint32 next = (slice + 1) % _sliceCount;

        uint32 bottomCurrent = slice;
        uint32 bottomNext = next;
        uint32 topCurrent = slice + _sliceCount;
        uint32 topNext = next + _sliceCount;

        // Premier triangle du quad
        geo.indices[idx++] = bottomCurrent;
        geo.indices[idx++] = topCurrent;
        geo.indices[idx++] = bottomNext;

        // Deuxi�me triangle du quad
        geo.indices[idx++] = topCurrent;
        geo.indices[idx++] = topNext;
        geo.indices[idx++] = bottomNext;
    }

    geo.geoBounds = DirectX::BoundingBox({ 0,0,0 }, {_radius,_height,_radius}); // Rayon du cylindre englobant

    return geo;
}
