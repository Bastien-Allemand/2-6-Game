#include "pch.h"
#include "PlayerGenerator.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

#include "Component/TransformComponent.h"
#include "Component/CameraComponent.h"
#include "Component/MeshComponent.h"
#include "Component/ColliderComponent.h"
#include "Component/PhysicComponent.h"
#include "Gameplay Component/MovementComponent.h"

#include "Gameplay System/MechanicSystem.h"
#include "Gameplay Component/MechanicComponent.h"
#include "Gameplay Component/PlayerComponent.h"
#include "Gameplay Component/KeyBindComponent.h"

PlayerGenerator::PlayerGenerator()
{
}

void PlayerGenerator::BuildFirstPlayer(uint32 _id)
{
	GameManager* gameManager = GameManager::GInstance();
	ComponentManager* componentManager = gameManager->GComponentManager();
	gameManager->GSystemManager()->AddSystem(new MechanicSystem);

	uint32 playerId = _id;
	m_playerId = _id;
	TransformComponent* transform = componentManager->AddComponent<TransformComponent>(playerId);
	transform->localTransform.position = { 0.0f, 0.0f, 0.0f };
	CameraComponent* cam = componentManager->AddComponent<CameraComponent>(playerId);
	cam->swapTothisCamera = true;
	ColliderComponent* collide = componentManager->AddComponent<ColliderComponent>(playerId);
	DirectX::BoundingBox* box = new DirectX::BoundingBox;
	box->Extents = { 0.5f,1.4f,0.5f };
	box->Center = { 0,0,0 };
	collide->boundBox = box;
	collide->colliderType = collide->BOX;
	collide->isTrigger = true;

	componentManager->AddComponent<KeyBindComponent>(playerId);

	PhysicComponent* physic = componentManager->AddComponent<PhysicComponent>(playerId);
	MovementComponent* movement = componentManager->AddComponent<MovementComponent>(playerId);
	MechanicComponent* mech = componentManager->AddComponent<MechanicComponent>(playerId);
	mech->left = mech->PHONE;

	PlayerComponent* player = componentManager->AddComponent<PlayerComponent>(playerId);
	player->sanityLevel = 0.f;
	player->otherID = MAX_VALUE;
}

uint32 PlayerGenerator::GetId()
{
	return m_playerId;
}
