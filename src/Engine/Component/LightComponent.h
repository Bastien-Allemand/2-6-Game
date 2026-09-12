#pragma once

struct Light;
struct LightComponent
{
public:
	enum LightType
	{
		Ambient,
		Directional,
		Point,
		Spot
	};
	
	LightType type = LightType::Ambient;

	Light* LightData = nullptr;

	bool initialize = false;
};

