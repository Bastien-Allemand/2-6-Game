#pragma once
struct MechanicComponent
{
	enum hold
	{
		NONE,
		CAMERA,
		PHONE,
		BATTERY
	};
	hold left = NONE;
	hold right = NONE;

	uint32 idLeft = MAX_VALUE;
	uint32 idRight = MAX_VALUE;

	bool lightOnLeft = false;
	bool lightOnRight = false;

	bool camMode = false;
};