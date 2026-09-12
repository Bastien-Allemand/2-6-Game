#pragma once
#include "ISystem.h"

class MechanicComponent;
class InputManager;
class ComponentManager;

class BatterySystem : public ISystem
{
public:
	BatterySystem(uint32  _id);

	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;


private:
	uint32 m_playerId;
	MechanicComponent* m_playerMech = nullptr;
	InputManager* m_input = nullptr;
	ComponentManager* m_comp;
};

