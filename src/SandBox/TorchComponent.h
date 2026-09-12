#pragma once

struct TorchComponent
{
public:
	bool isPickedUp = false;
	bool isLightOn = false;
	uint32 ownerEntity = 0;
	float pickupRange = 3.0f;
	float placeRange = 5.0f;  // distance max pour poser la torche

	// Stress effect (0 = calme, 1 = stress max)
	float stressLevel = 0.0f;
	float stressIncreaseSpeed = 0.4f;
	float stressDecreaseSpeed = 0.8f;

	// Entity IDs des post-process à modifier
	uint32 gameShaderEntity = 0;
	uint32 celShadingEntity = 0;
};