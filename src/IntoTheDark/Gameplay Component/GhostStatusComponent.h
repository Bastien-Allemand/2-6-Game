#pragma once
struct GhostStatusComponent
{
	enum class FlashEffect { None, MiniStun, FullStun };

	bool        isFlashed = false;   
	FlashEffect effect = FlashEffect::None;
	float       stunTimer = 0.f;    
	float       miniStunDuration = 0.5f;
	float       fullStunDuration = 2.0f;
};