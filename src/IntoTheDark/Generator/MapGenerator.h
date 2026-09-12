#pragma once
class Mesh;
class Geometry;

struct PathfindingMapComponent;
struct Texture;

struct MapObj
{
	String name;
	uint32 id;
};

class MapGenerator
{
public:
	MapGenerator();

	void BuildFirstMap();
	PathfindingMapComponent* GetPathfindingMap();
private:
	bool BuildMapFromObjPathfinding();

	Vector<MapObj> m_mapId;
	Vector<Mesh> m_mapMesh;
	PathfindingMapComponent* m_pathfindingMap = nullptr;
	Texture* m_debug = nullptr;
};

