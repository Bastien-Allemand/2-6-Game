#pragma once
enum Ends
{
	START,
	INPLAY,
	WIN,
	LOSE
};

struct EndComponent
{

	Ends ending = Ends::START;

	bool resetDrawer = false;
	bool resetPhone = false;
	bool resetCam = false;
	bool resetmech = false;
};

