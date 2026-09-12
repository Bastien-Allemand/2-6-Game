#pragma once
enum Loot
{
	NOTHING,
	CAMERA,
	PHONE,
	BATTERY,
};

struct DrawerComponent
{
	bool interacted = false;
	Loot content = NOTHING;
};

