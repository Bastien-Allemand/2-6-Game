#pragma once
#include "DirectXCollision.h"
struct Vertex;
struct MtlMaterial;

class Geometry
{
	public:
	Geometry() = default;
	~Geometry() = default;
	String name;

	Vertex* vertices;
	uint32 vertexCount;
	uint32* indices;
	uint32 indexCount;

	Vector<MtlMaterial> material;

	DirectX::BoundingBox geoBounds;
	Vector3f centerOffset;

	int32 smoothingGroup;
};

