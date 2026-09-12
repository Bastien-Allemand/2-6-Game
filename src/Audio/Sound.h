#pragma once

#include "miniaudio.h"

struct Sound
{
public:
	Vector3f pos = { 0,0,0 };
	Vector3f velocity = { 0,0,0 };

	ma_sound sound;

	uint32 loadflag = MA_SOUND_FLAG_NO_SPATIALIZATION;
	String path = "";

	float volume = 1.0f;
	float pitch = 1.0f;
	float pan = 0.0f;

	ma_attenuation_model attenuation_model = ma_attenuation_model_inverse;

	float minGain = 0.0f;
	float maxGain = 1.0f;

	float minDistance = 0.5f;
	float maxDistance = 25.0f;

	float dopplerEffect = 1.0f;
};

