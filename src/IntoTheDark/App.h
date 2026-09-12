#pragma once

class GameManager;

class MapGenerator;
class PlayerGenerator;
class GhostGenerator;
struct Light;

class App
{
public:
	void Initialize(GameManager* _gameManager);

private:
	MapGenerator* m_mapGen = nullptr;
	PlayerGenerator* m_playerGen = nullptr;
	GhostGenerator* m_ghostGen = nullptr;

	Light* m_ambientLight = nullptr;
	uint32 m_lightId = 0;
};

