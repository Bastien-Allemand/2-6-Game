#pragma once
struct KeyBindComponent
{
public:
	enum layout
	{
		QWERTY,
		AZERTY
	};
	layout Keybinds = QWERTY;
};

