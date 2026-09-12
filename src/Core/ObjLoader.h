#pragma once
#include "Utils.h"
struct Vertex;
class File;

struct GlobalObj
{
	Vector<Vector3f> pos;
	Vector <Vector3f> normal;
	Vector<Vector2f> tex;

	Vector<String> currentGroup;
	uint32 currentSmoothingGroup;

};
struct Format
{
	uint32 vindex;
	uint32 vtindex;
	uint32 vnindex;
};
struct Face
{
	Vector<Format> index;
	Vector<String> group;
};
struct SubMesh
{
	String name;
	Vector<Face> indices;
	uint32 smoothingGroup;
	Vector<MtlMaterial> material;
};

class ObjLoader
{
public:
	ObjLoader(String const& _path);
	ObjLoader(String const&& _path);
	~ObjLoader();

	void ParseObj();

	GlobalObj globalData;
	Vector<SubMesh> subMeshs;
	UnOrderedMap<String, MtlMaterial> materials;
private:
	File* m_File;
	String m_path;

	//Vertex
	void LoadV(Vector<String> _line);
	void LoadVT(Vector<String> _line);
	void LoadVN(Vector<String> _line);

	//name
	void LoadO(Vector<String> _line);

	//group
	void LoadG(Vector<String> _line);

	//smoothness
	void LoadS(Vector<String> _line);

	//Format
	void LoadF(Vector<String> _line);

	//Mtl Lib
	void LoadMtllib(Vector<String> _line);

	//useMtl
	void LoadUsemtl(Vector<String> _line);
};

