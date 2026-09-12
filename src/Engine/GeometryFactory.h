#pragma once

class Geometry;
struct Vertex;

class GeometryFactory
{
	public:
		static Vector<Geometry> LoadGeometry(String _path);
		static Geometry BuildBox(float _width = 1, float _height = 1, float _length = 1, Vector4f _color = { 1.0f,1.0f,1.0f,1.0f });
		static Geometry BuildSphere(uint32 _sliceCount = 2, uint32 _stackCount = 4, float _radius = 1, Vector4f _color = { 1.0f,1.0f,1.0f,1.0f });
		static Geometry BuildPlane(float _width = 1, float _length = 1, Vector4f _color = { 1.0f,1.0f,1.0f,1.0f });
		static Geometry BuildCylinder(uint32 _sliceCount = 2,float _radius = 1, float _height = 1, Vector4f _color = { 1.0f,1.0f,1.0f,1.0f });
};

