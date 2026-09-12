#pragma once
struct MovementComponent
{
	bool isActive = true;
	bool lockCursor = true;

	float m_sensitivity = 0.001f;

	bool visibleMouse = true;

	float m_yaw = 0.0f;
	float m_pitch = 0.0f;

	float speed = 5;
};

