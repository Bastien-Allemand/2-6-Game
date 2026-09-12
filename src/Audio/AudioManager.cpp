#include "pch.h"
#define MINIAUDIO_IMPLEMENTATION
#include "AudioManager.h"
#include "Sound.h"
#include "Audio.h"


void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
}

AudioManager::AudioManager()
{
	m_audio = new Audio;
}

void AudioManager::LoadAudio(Sound* _sound)
{
	ma_sound* sound = &_sound->sound;

	ma_result result = ma_sound_init_from_file(m_audio->GEngine(),_sound->path.c_str(),_sound->loadflag,NULL,NULL,&_sound->sound);

	Log(result, "Loading Audio : " + std::to_string((int)result));

	ma_sound_set_volume(sound, _sound->volume);
	ma_sound_set_pitch(sound, _sound->pitch);
	ma_sound_set_pan(sound, _sound->pan);
	ma_sound_set_position(sound, _sound->pos.x, _sound->pos.y, _sound->pos.z);
	ma_sound_set_velocity(sound, _sound->velocity.x, _sound->velocity.y, _sound->velocity.z);
	ma_sound_set_attenuation_model(sound, _sound->attenuation_model);

	ma_sound_set_min_gain(sound, _sound->minGain);
	ma_sound_set_max_gain(sound, _sound->maxGain);

	ma_sound_set_min_distance(sound, _sound->minDistance);
	ma_sound_set_max_distance(sound, _sound->maxDistance);

	ma_sound_set_doppler_factor(sound, _sound->dopplerEffect);

	m_activeSounds.push_back(sound);
}

void AudioManager::UnloadAudio(Sound* _sound)
{
	ma_sound_uninit(&_sound->sound);
}

ma_result AudioManager::Play(ma_sound* _sound)
{
	if (_sound == nullptr)
		return MA_INVALID_ARGS;

	ma_sound_seek_to_pcm_frame(_sound, 0);
	return ma_sound_start(_sound);
}

ma_result AudioManager::Play(const char* _path)
{
	return ma_engine_play_sound(m_audio->GEngine(), _path, NULL);
}

ma_result AudioManager::Pause(ma_sound* _sound)
{
	return ma_sound_stop(_sound);
}

void AudioManager::Loop(ma_sound* _sound)
{
	ma_bool32 loop = ma_sound_is_looping(_sound);
	if (loop == MA_TRUE)
		loop = MA_FALSE;
	else
		loop = MA_TRUE;
	ma_sound_set_looping(_sound,loop);
}

ma_result AudioManager::PlayAtPosition(const char* _path, const Vector3f& _position)
{
	ma_sound* sound = new ma_sound();
	ma_result result = ma_sound_init_from_file(m_audio->GEngine(), _path, 0, NULL, NULL, sound);
	if (result != MA_SUCCESS)
	{
		delete sound;
		return result;
	}

	ma_sound_set_spatialization_enabled(sound, MA_TRUE);
	ma_sound_set_attenuation_model(sound, ma_attenuation_model_inverse);
	ma_sound_set_min_distance(sound, 0.5f);
	ma_sound_set_max_distance(sound, 25.0f);
	ma_sound_set_position(sound, _position.x, _position.y, _position.z);

	result = ma_sound_start(sound);
	if (result != MA_SUCCESS)
	{
		ma_sound_uninit(sound);
		delete sound;
		return result;
	}

	m_spatializedActiveSounds.push_back(sound);
	return MA_SUCCESS;
}

void AudioManager::SListenerPosition(Vector3f _position)
{
	ma_engine_listener_set_position(m_audio->GEngine(), 0, _position.x, _position.y, _position.z);

	_Log(m_activeSounds.size());
	_Log(m_spatializedActiveSounds.size());
}

void AudioManager::SListenerDirection(Vector3f _direction)
{
	ma_engine_listener_set_direction(m_audio->GEngine(), 0, -_direction.x, _direction.y, -_direction.z);
}
