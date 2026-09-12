#include "pch.h"
#include "SanitySystem.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "ComponentPool.h"

#include "Component/TransformComponent.h"

#include "Gameplay Component/PlayerComponent.h"
#include "Gameplay Component/MechanicComponent.h"
#include "Gameplay Component/EndComponent.h"

SanitySystem::SanitySystem(uint32 _playerId, uint32 _ghostId)
{
	m_playerId = _playerId;
	m_ghostId = _ghostId;
}

void SanitySystem::Init(GameManager* _gameManager)
{
	m_comp = _gameManager->GComponentManager();
}

void SanitySystem::Update(GameManager* _gameManager)
{
	const float dt = _gameManager->GCDeltaTime();
	if (dt <= 0.f)
		return;

	ComponentPool<EndComponent>* endPool = m_comp->GPool<EndComponent>();
	EndComponent* endState = nullptr;
	if (endPool)
	{
		Vector<uint32> endEntities = endPool->GEntityIds();
		if (!endEntities.empty())
			endState = endPool->GComponent(endEntities[0]);
	}

	if (endState == nullptr || endState->ending != INPLAY)
		return;

	PlayerComponent* player = m_comp->GComponent<PlayerComponent>(m_playerId);
	MechanicComponent* mech = m_comp->GComponent<MechanicComponent>(m_playerId);
	TransformComponent* playerTransform = m_comp->GComponent<TransformComponent>(m_playerId);
	TransformComponent* ghostTransform = m_comp->GComponent<TransformComponent>(m_ghostId);

	if (player == nullptr || mech == nullptr || playerTransform == nullptr || ghostTransform == nullptr)
		return;

	Vector3f toGhost = ghostTransform->localTransform.position - playerTransform->localTransform.position;

	Vector3f planarToGhost = toGhost;
	planarToGhost.y = 0.f;
	float planarDistance = Length(planarToGhost);

	if (planarDistance <= m_ghostTouchDistance)
	{
		player->sanityLevel = 100.f;
		endState->ending = LOSE;
		return;
	}

	float gainPerSecond = 0.f;

	if (mech->lightOnLeft || mech->lightOnRight)
		gainPerSecond += m_flashlightGainPerSecond;

	if (mech->camMode)
		gainPerSecond += m_camGainPerSecond;

	float proximityFactor = 1.f - std::clamp(planarDistance / m_ghostMaxInfluenceDistance, 0.f, 1.f);
	gainPerSecond += proximityFactor * m_ghostProximityGainPerSecond;

	player->sanityLevel += gainPerSecond * dt;
	player->sanityLevel = std::clamp(player->sanityLevel, 0.f, 100.f);

	if (player->sanityLevel >= 100.f)
	{
		player->sanityLevel = 100.f;
		endState->ending = LOSE;
	}
}