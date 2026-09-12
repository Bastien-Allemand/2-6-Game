#include "pch.h"
#include "MovementSystem.h"
#include "Gameplay Component/MovementComponent.h"
#include "Component/TransformComponent.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Manager/InputManager.h"
#include "Audio/AudioManager.h"
#include "Audio/Sound.h"
#include "Core/Platform/IWindow.h"
#include "Gameplay Component/KeyBindComponent.h"

bool MovementSystem::s_hasNewSound = false;
Vector3f MovementSystem::s_lastSoundPos = { 0, 0, 0 };

MovementSystem::MovementSystem()
{
	m_hashCode = typeid(MovementComponent).hash_code();
}

bool MovementSystem::ConsumeLastSound(Vector3f& _outSoundPos)
{
	if (!s_hasNewSound)
		return false;

	_outSoundPos = s_lastSoundPos;
	s_hasNewSound = false;
	return true;
}

void MovementSystem::Init(GameManager* _gameManager)
{
	m_componentManager = _gameManager->GComponentManager();
	m_input = InputManager::GInstance();
	m_audioManager = _gameManager->GAudioManager();
	Walk1 = new Sound;
	Walk2 = new Sound;
	Walk3 = new Sound;
	Walk4 = new Sound;
	Walk5 = new Sound;
	Walk6 = new Sound;

	Walk1->path = "../../res/Sound/Walk1.wav";
	Walk2->path = "../../res/Sound/Walk2.wav";
	Walk3->path = "../../res/Sound/Walk3.wav";
	Walk4->path = "../../res/Sound/Walk4.wav";
	Walk5->path = "../../res/Sound/Walk5.wav";
	Walk6->path = "../../res/Sound/Walk6.wav";

	Walk1->volume = 0.1f;
	Walk2->volume = 0.1f;
	Walk3->volume = 0.1f;
	Walk4->volume = 0.1f;
	Walk5->volume = 0.1f;
	Walk6->volume = 0.1f;

	m_audioManager->LoadAudio(Walk1);
	m_audioManager->LoadAudio(Walk2);
	m_audioManager->LoadAudio(Walk3);
	m_audioManager->LoadAudio(Walk4);
	m_audioManager->LoadAudio(Walk5);
	m_audioManager->LoadAudio(Walk6);

}

void MovementSystem::Update(GameManager* _gameManager)
{
	for (uint32 entityId : m_entities)
	{
		MovementComponent* movement = m_componentManager->GComponent<MovementComponent>(entityId);
		Vector2i currentMousePos = _gameManager->GMousePosition();
		if (!_gameManager->GWindow()->GcIsFocused())
		{
			m_previousMousePos = currentMousePos;
			if (movement->visibleMouse)
			{
				movement->visibleMouse = false;
				_gameManager->GWindow()->SHideCursor(movement->visibleMouse);
			}
			return;
		}
		if (!movement->visibleMouse)
		{
			movement->visibleMouse = true;
			_gameManager->GWindow()->SHideCursor(movement->visibleMouse);
		}
		if (!movement->isActive)
			continue;

		Vector2f mouseDelta = { (float)currentMousePos.x - (float)m_previousMousePos.x,  (float)currentMousePos.y - (float)m_previousMousePos.y };
		TransformComponent* transform = m_componentManager->GComponent<TransformComponent>(entityId);
		if (transform == nullptr)
			continue;

		float newPitch = movement->m_pitch + mouseDelta.y * movement->m_sensitivity;
		movement->m_pitch = std::clamp(newPitch, -PI * 0.5f, PI * 0.5f);
		movement->m_yaw += mouseDelta.x * movement->m_sensitivity;

		transform->localTransform.SWorldRotation(movement->m_yaw, movement->m_pitch, 0);

		for (TransformComponent* transformId : transform->children)
		{
			transformId->localTransform.SWorldRotation(movement->m_yaw, movement->m_pitch, 0);
		}
		m_previousMousePos = currentMousePos;

		if (movement->lockCursor)
		{
			_gameManager->SMousePosition(Vector2i(_gameManager->GWindow()->GcWidth() / 2, _gameManager->GWindow()->GcHeight() / 2));
			m_previousMousePos = _gameManager->GMousePosition();
		}
		KeyBindComponent* keybind = m_componentManager->GComponent<KeyBindComponent>(entityId);
		bool move = false;
		if (keybind->Keybinds == keybind->QWERTY)
		{
			if (m_input->IsKeyDown('W'))
			{
				Vector3f projetForward = { transform->localTransform.forward.x, 0.0f, transform->localTransform.forward.z };
				Vector3f change = Normalize(projetForward) * movement->speed * _gameManager->GCDeltaTime();
				transform->localTransform.position += change;
				move = true;
			}
			if (m_input->IsKeyDown('A'))
			{
				Vector3f change;
				Vector3f projetForward = { transform->localTransform.forward.x ,0,transform->localTransform.forward.z };
				change = Normalize(transform->localTransform.right) * -movement->speed * _gameManager->GCDeltaTime();
				change.y = 0;
				transform->localTransform.position += change;
				move = true;
			}
		}
		else if (keybind->Keybinds == keybind->AZERTY)
		{
			if (m_input->IsKeyDown('Z'))
			{
				Vector3f change;
				Vector3f projetForward = { transform->localTransform.forward.x ,0,transform->localTransform.forward.z };
				change = Normalize(projetForward) * movement->speed * _gameManager->GCDeltaTime();
				change.y = 0;
				transform->localTransform.position += change;
				move = true;
			}
			if (m_input->IsKeyDown('Q'))
			{
				Vector3f projetRight = { transform->localTransform.right.x, 0.0f, transform->localTransform.right.z };
				Vector3f change = Normalize(projetRight) * -movement->speed * _gameManager->GCDeltaTime();
				transform->localTransform.position += change;
				move = true;
			}
		}

		if (m_input->IsKeyDown('S'))
		{
			Vector3f projetForward = { transform->localTransform.forward.x, 0.0f, transform->localTransform.forward.z };
			Vector3f change = Normalize(projetForward) * -movement->speed * _gameManager->GCDeltaTime();
			transform->localTransform.position += change;
			move = true;
		}

		if (m_input->IsKeyDown('D'))
		{
			Vector3f change;
			change = Normalize(transform->localTransform.right) * movement->speed * _gameManager->GCDeltaTime();
			change.y = 0;
			transform->localTransform.position += change;
			move = true;
		}

		for (TransformComponent* transformId : transform->children)
		{
			transformId->localTransform.position = transform->localTransform.position;
		}

		delay -= _gameManager->GCDeltaTime();
		if (move == true && delay < 0)
		{
			int rdm = rand() % 6;
			switch (rdm)
			{
			case 0:
				_gameManager->GAudioManager()->Play(&Walk1->sound);
				break;
			case 1:
				_gameManager->GAudioManager()->Play(&Walk2->sound);
				break;
			case 2:
				_gameManager->GAudioManager()->Play(&Walk3->sound);
				break;
			case 3:
				_gameManager->GAudioManager()->Play(&Walk4->sound);
				break;
			case 4:
				_gameManager->GAudioManager()->Play(&Walk5->sound);
				break;
			case 5:
				_gameManager->GAudioManager()->Play(&Walk6->sound);
				break;
			default:
				_gameManager->GAudioManager()->Play(&Walk1->sound);
				break;
			}
			delay = 0.5f;

			s_lastSoundPos = transform->localTransform.position;
			s_hasNewSound = true;

			_gameManager->GAudioManager()->SListenerPosition(transform->localTransform.position);
			_gameManager->GAudioManager()->SListenerDirection(transform->localTransform.forward);

		}
	}
}
