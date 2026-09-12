#pragma once
#include "ISystem.h"

class ComponentManager;

class GhostMovemmentSystem : public ISystem
{
public:
	GhostMovemmentSystem(uint32 _id);
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;

	static void StunGhost(uint32 _ghostId, float _duration);

private:
	ComponentManager* m_componentManager = nullptr;
	bool m_hasBeenSet = false;
	uint32 m_index = MAX_VALUE;
	uint32 m_firstGhostIndex = MAX_VALUE;
	float m_moveSpeed = 1.0f;
	float m_arrivalThreshold = 0.00001f;
	float m_maxsound = 10;

	static float m_stunDuration;
	static uint32 m_stunnedGhostId;
};