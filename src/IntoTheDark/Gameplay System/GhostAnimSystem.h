#pragma once
#include "ISystem.h"

class ComponentManager;
class GhostGenerator;

class GhostAnimSystem : public ISystem
{
public:
	GhostAnimSystem(uint32 _playerId, GhostGenerator* _ghostGen);
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;


private:
	ComponentManager* m_compManager = nullptr;
	GhostGenerator* m_ghostGen = nullptr;
	uint32 m_playerId = MAX_VALUE;

	float m_animTimer = 0.0f;
	float m_frameDuration = 0.08f;

	bool m_hasGhostSpawn = false;
	bool m_hasFirstDeploy = false;
	Vector3f m_ghostSpawnPos = { 0,0,0 };
};