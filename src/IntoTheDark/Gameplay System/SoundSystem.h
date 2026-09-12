#pragma once
#include "ISystem.h"
#include "miniaudio.h"

class AudioManager;
struct Sound;

class SoundSystem : public ISystem
{
public:
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;

private:
	AudioManager* m_audioManager;
	Sound* m_data;
	bool m_playeingrain = false;
};

 