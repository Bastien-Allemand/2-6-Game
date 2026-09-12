#include "pch.h"
#include "PlayerSystem.h"
#include "Gameplay Component/PlayerComponent.h"
#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Component/TransformComponent.h"
PlayerSystem::PlayerSystem()
{
	m_hashCode = typeid(PlayerComponent).hash_code();
}

void PlayerSystem::Init(GameManager* _gameManager)
{
	m_componentManager = _gameManager->GComponentManager();
}

void PlayerSystem::Update(GameManager* _gameManager)
{
	for (uint32 entityId : m_entities)
	{
		PlayerComponent* player = m_componentManager->GComponent<PlayerComponent>(entityId);
		TransformComponent* transform = m_componentManager->GComponent<TransformComponent>(entityId);
		TransformComponent* transformOther = m_componentManager->GComponent<TransformComponent>(player->otherID);
	}
}
