#include "pch.h"
#include "MovementSystem.h"
#include "MovementComponent.h"
#include "Component/TransformComponent.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

#include "Core/Platform/IWindow.h"

MovementSystem::MovementSystem()
{
	m_hashCode = typeid(MovementComponent).hash_code();
}

void MovementSystem::Init(GameManager* _gameManager)
{
	m_componentManager = _gameManager->GComponentManager();
}

void MovementSystem::Update(GameManager* _gameManager)
{
	Vector2i currentMousePos = _gameManager->GMousePosition();
	if (!_gameManager->GWindow()->GcIsFocused())
	{
		m_previousMousePos = currentMousePos;
		if (visibleMouse)
		{
			visibleMouse = false;
			_gameManager->GWindow()->SHideCursor(visibleMouse);
		}
		return;
	}
	if (!visibleMouse)
	{
		visibleMouse = true;
		_gameManager->GWindow()->SHideCursor(visibleMouse);
	}
	for (uint32 entityId : m_entities)
	{
		MovementComponent* movement = m_componentManager->GComponent<MovementComponent>(entityId);
		if (!movement->isActive)
			continue;
		Vector2f mouseDelta = { (float)currentMousePos.x - (float)m_previousMousePos.x,  (float)currentMousePos.y - (float)m_previousMousePos.y };
		TransformComponent* transform = m_componentManager->GComponent<TransformComponent>(entityId);
		if (transform == nullptr)
			continue;
		m_yaw += mouseDelta.x * m_sensitivity;
		m_pitch += mouseDelta.y * m_sensitivity;

		m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);

		transform->localTransform.SWorldRotation(m_yaw, m_pitch, 0);

		m_previousMousePos = currentMousePos;

		if (movement->lockCursor)
		{
			_gameManager->SMousePosition(Vector2i(_gameManager->GWindow()->GcWidth() / 2, _gameManager->GWindow()->GcHeight() / 2));
			m_previousMousePos = _gameManager->GMousePosition();
		}
	}
}
