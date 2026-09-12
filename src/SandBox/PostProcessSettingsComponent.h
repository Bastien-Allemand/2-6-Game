#pragma once
struct TextComponent;

struct PostProcessSettingsComponent
{
	uint32 zOrder = 0;

	bool nextShader = false;
	bool previousShader = false;

	bool nextParam = false;
	bool previousParam = false;
	uint8 indiceParam = 0;

	bool addZOrder = false;
	bool removeZOrder = false;

	bool more = false;
	bool less = false;
	bool multiplier = false;

	TextComponent* text = nullptr;
};