#pragma once
#include "ISystem.h"
class GameManager;
class ComponentManager;
class PlayerSystem : public ISystem
{
public:
	PlayerSystem();
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;
private:
	ComponentManager* m_componentManager;
};

