#include "pch.h"
#include "SoundSystem.h"
#include "Audio/AudioManager.h"
#include "Manager/GameManager.h"
#include "Sound.h"

void SoundSystem::Init(GameManager* _gameManager)
{
	m_audioManager = _gameManager->GAudioManager();
	m_data = new Sound;
	m_data->path = "../../res/Sound/AmbientRainThunder.wav";
	m_data->volume = 0.1f;
	m_audioManager->LoadAudio(m_data);
	m_audioManager->Loop(&m_data->sound);
}

void SoundSystem::Update(GameManager* _gameManager)
{

	if (m_playeingrain && _gameManager->GCDeltaTime() == 0.f)
	{
		m_audioManager->Pause(&m_data->sound);
		m_playeingrain = false;
	}
	else if (!m_playeingrain && _gameManager->GCDeltaTime() != 0.f)
	{
		m_audioManager->Play(&m_data->sound);
		m_playeingrain = true;
	}
}
