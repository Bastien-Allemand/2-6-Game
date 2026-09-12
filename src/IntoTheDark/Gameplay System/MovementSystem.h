#pragma once
#include "ISystem.h"

class GameManager;
class ComponentManager;
class InputManager;
struct Sound;
class AudioManager;

class MovementSystem : public ISystem
{
public:
	MovementSystem();
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;

	static bool ConsumeLastSound(Vector3f& _outSoundPos);


private:
	ComponentManager* m_componentManager = nullptr;
	InputManager* m_input = nullptr;
	AudioManager* m_audioManager = nullptr;
	Vector2i m_previousMousePos = { -1,-1 };
	float delay = 3;

	static bool s_hasNewSound;
	static Vector3f s_lastSoundPos;

	Sound* Walk1;
	Sound* Walk2;
	Sound* Walk3;
	Sound* Walk4;
	Sound* Walk5;
	Sound* Walk6;
};

