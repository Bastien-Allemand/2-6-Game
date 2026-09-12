#pragma once
class PlayerGenerator
{
public:
	PlayerGenerator();

	void BuildFirstPlayer(uint32 _id);

	uint32 GetId();
private:
	uint32 m_playerId;

	uint32 m_cameraId;
};

