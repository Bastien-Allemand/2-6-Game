#pragma once

struct Sound;
class Audio;
#include "miniaudio.h"

class AudioManager
{
public:
	AudioManager();
	void LoadAudio(Sound* sound);
	void UnloadAudio(Sound* _sound);
	ma_result Play(ma_sound* _sound);
	ma_result Play(const char* _path);
	ma_result PlayAtPosition(const char* _path, const Vector3f& _position);

	void SListenerPosition(Vector3f _position);
	void SListenerDirection(Vector3f _direction);

	ma_result Pause(ma_sound* _sound);
	void Loop(ma_sound* _sound);
private:
	Audio* m_audio;
	Vector<ma_sound*> m_activeSounds;
	Vector<ma_sound*> m_spatializedActiveSounds;
};

