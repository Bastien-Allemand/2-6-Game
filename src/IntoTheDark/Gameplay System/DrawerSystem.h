#pragma once
#include "ISystem.h"

class InputManager;
class ComponentManager;
struct TextComponent;


class DrawerSystem : public ISystem
{
public:
	DrawerSystem(uint32 _id);
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;


private:
	bool first = false;
	uint32 m_playerId;
	InputManager* m_input;
	ComponentManager* m_comp;

	TextComponent* m_textComponent = nullptr;
	TextComponent* m_notify = nullptr;
	float m_popuptimer = 0;
	int m_battery = 4;
	int m_phone = 1;
	int m_camera = 3;

	float m_timer = 50.0f;
	float m_timerReset = m_timer;
	float m_timerElapsed = 35.0f;
};

