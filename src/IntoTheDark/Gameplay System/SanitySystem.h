#pragma once
#include "ISystem.h"

class ComponentManager;

class SanitySystem : public ISystem
{
public:
	SanitySystem(uint32 _playerId, uint32 _ghostId);

	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;

private:
	uint32 m_playerId = MAX_VALUE;
	uint32 m_ghostId = MAX_VALUE;
	ComponentManager* m_comp = nullptr;

	float m_flashlightGainPerSecond = 0.020f;
	float m_camGainPerSecond = 0.015f;
	float m_ghostProximityGainPerSecond = 0.020f;
	float m_ghostMaxInfluenceDistance = 12.0f;

	float m_ghostTouchDistance = 1.8f;
};