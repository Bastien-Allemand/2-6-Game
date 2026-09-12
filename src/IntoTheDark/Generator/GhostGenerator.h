#pragma once
class Mesh;
class GameManager;
class Geometry;

struct Texture;
struct MeshComponent;
struct PathfindingMapComponent;

struct GhostObj
{
	String name;
	uint32 id;
};

class GhostGenerator
{
public:
	~GhostGenerator();
	GhostGenerator();

	void InitResource(GameManager* _gameManager);

	uint32 BuildGhost();
	void DeployGhost(Vector3f _pos, Quaternion _orientation, uint32 _id);
	void SetPathfindingMap(PathfindingMapComponent* _map);
	Vector<GhostObj> GGhostID();
	void HideGhost();
	uint32 GId() { return m_ghostId[0].id; }
private:

	GameManager* m_gameManager = nullptr;

	Vector<GhostObj> m_ghostId;
	Vector<Mesh> m_meshGhost;
	Texture* m_texGhost = nullptr;

	uint32 m_currentFrame = 0;
};