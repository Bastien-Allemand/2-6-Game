#pragma once
#include "ISystem.h"
class PhoneGenerator;
class ComponentManager;
class InputManager;

struct Sound;
struct TextComponent;

class PhoneSystem : public ISystem
{
public:
	PhoneSystem(uint32 _id,uint32 _ghost);

	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;
private:
	uint32 m_playerId;
	uint32 m_ghostId;
	PhoneGenerator* m_phoneGen;
	ComponentManager* m_comp;
	InputManager* m_input;
	Vector<uint32> m_phonesId;
	Vector<bool> m_deployed;
	Vector<bool> m_held;

	TextComponent* m_left;
	TextComponent* m_right;

	Sound* m_ringtone;
	bool playing = false;
};

