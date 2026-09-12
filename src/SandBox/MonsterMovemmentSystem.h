#pragma once
#include "ISystem.h"

class ComponentManager;

class MonsterMovemmentSystem : public ISystem
{
public:
	MonsterMovemmentSystem();
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;
private:
	ComponentManager* m_componentManager = nullptr;
	float m_moveSpeed = 2.5f;
	float m_arrivalThreshold = 0.1f;
};

