#include "pch.h"
#include "Inputs.h"
#include "Component/InputComponent.h"
#include "Component/TransformComponent.h"
#include "MovementComponent.h"
#include "Component/MeshComponent.h"
#include "Component/ColliderComponent.h"
#include "Component/PostProcessComponent.h"
#include "ProjectilComponent.h"
#include "TorchComponent.h"
#include "ComponentPool.h"
#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "PostProcessSettingsComponent.h"

void MoveLeft(uint32 entity, GameManager* _gameManager)
{
	TransformComponent* transform = _gameManager->GComponentManager()->GComponent<TransformComponent>(entity);
	transform->localTransform.MoveRight(-3 * _gameManager->GCDeltaTime());
}

void MoveRight(uint32 entity, GameManager* _gameManager)
{
	TransformComponent* transform = _gameManager->GComponentManager()->GComponent<TransformComponent>(entity);
	transform->localTransform.MoveRight(3 * _gameManager->GCDeltaTime());
}

void MoveFoward(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.MoveFoward(3 * _gameManager->GCDeltaTime());
}

void MoveBackward(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.MoveFoward(-3 * _gameManager->GCDeltaTime());
}

void MoveUp(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.MoveUp(1 * _gameManager->GCDeltaTime());
}

void MoveDown(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.MoveUp(-1 * _gameManager->GCDeltaTime());
}

void TurnLeft(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.AddYPR(-1 * _gameManager->GCDeltaTime(), 0, 0);
}

void TurnRight(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.AddYPR(1 * _gameManager->GCDeltaTime(), 0, 0);
}

void TurnUp(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.AddYPR(0, -1 * _gameManager->GCDeltaTime(), 0);
}

void TurnDown(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);
	transform->localTransform.AddYPR(0, 1 * _gameManager->GCDeltaTime(), 0);
}

void SlowDown(uint32 entity, GameManager* _gameManager)
{
	float speedTime = _gameManager->GCSpeedTime() - 0.1f;
	if (speedTime < 0)
	{
		speedTime = 0;
	}
	_gameManager->SSpeedTime(speedTime);
}

void SpeedUp(uint32 entity, GameManager* _gameManager)
{
	float speedTime = _gameManager->GCSpeedTime() + 0.1f;
	_gameManager->SSpeedTime(speedTime);
}

void Mouselock(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	MovementComponent* movement = componentManager->GComponent<MovementComponent>(entity);
	movement->lockCursor = !movement->lockCursor;
}

void SpawnProjectil(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* transform = componentManager->GComponent<TransformComponent>(entity);

	uint32 id = _gameManager->AddNewEntity();

	TransformComponent* projectilTransform = componentManager->AddComponent<TransformComponent>(id);

	ProjectilComponent* projectilComponent = componentManager->AddComponent<ProjectilComponent>(id);
	projectilComponent->toSpawn = true;
}

void PickupTorch(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* playerTransform = componentManager->GComponent<TransformComponent>(entity);
	if (!playerTransform)
		return;

	ComponentPool<TorchComponent>* torchPool = componentManager->GPool<TorchComponent>();
	Vector<uint32> torchEntities = torchPool->GEntityIds();

	for (uint32 torchEntity : torchEntities)
	{
		TorchComponent* torch = componentManager->GComponent<TorchComponent>(torchEntity);
		if (!torch || torch->isPickedUp)
			continue;

		TransformComponent* torchTransform = componentManager->GComponent<TransformComponent>(torchEntity);
		if (!torchTransform)
			continue;

		Vector3f diff = playerTransform->localTransform.position - torchTransform->localTransform.position;
		float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;

		if (distSq < torch->pickupRange * torch->pickupRange)
		{
			torch->isPickedUp = true;
			torch->ownerEntity = entity;
			break;
		}
	}
}

void ToggleTorchLight(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();

	ComponentPool<TorchComponent>* torchPool = componentManager->GPool<TorchComponent>();
	Vector<uint32> torchEntities = torchPool->GEntityIds();

	for (uint32 torchEntity : torchEntities)
	{
		TorchComponent* torch = componentManager->GComponent<TorchComponent>(torchEntity);
		if (torch && torch->isPickedUp && torch->ownerEntity == entity)
		{
			torch->isLightOn = !torch->isLightOn;
			break;
		}
	}
}

void PlaceTorch(uint32 entity, GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	TransformComponent* playerTransform = componentManager->GComponent<TransformComponent>(entity);
	if (!playerTransform)
		return;

	// Trouver la torche tenue par ce joueur
	ComponentPool<TorchComponent>* torchPool = componentManager->GPool<TorchComponent>();
	Vector<uint32> torchEntities = torchPool->GEntityIds();

	uint32 heldTorchEntity = 0;
	TorchComponent* heldTorch = nullptr;
	for (uint32 torchEntity : torchEntities)
	{
		TorchComponent* torch = componentManager->GComponent<TorchComponent>(torchEntity);
		if (torch && torch->isPickedUp && torch->ownerEntity == entity)
		{
			heldTorchEntity = torchEntity;
			heldTorch = torch;
			break;
		}
	}
	if (!heldTorch)
		return;

	// Raycast depuis la caméra vers l'avant
	DirectX::XMVECTOR rayOrigin = XMLoadFloat3(&playerTransform->localTransform.position);
	DirectX::XMVECTOR rayDir = XMLoadFloat3(&playerTransform->localTransform.forward);
	rayDir = DirectX::XMVector3Normalize(rayDir);

	float closestDist = heldTorch->placeRange + 1.0f;
	bool hitFound = false;

	// Tester contre tous les colliders de la scène
	ComponentPool<ColliderComponent>* colliderPool = componentManager->GPool<ColliderComponent>();
	Vector<uint32> colliderEntities = colliderPool->GEntityIds();

	for (uint32 colEntity : colliderEntities)
	{
		// Ne pas tester contre la torche elle-même ni contre le joueur
		if (colEntity == heldTorchEntity || colEntity == entity)
			continue;

		ColliderComponent* collider = componentManager->GComponent<ColliderComponent>(colEntity);
		TransformComponent* colTransform = componentManager->GComponent<TransformComponent>(colEntity);
		if (!collider || !colTransform)
			continue;

		collider->Updatebound(*colTransform);

		float dist = 0.0f;
		bool hit = false;

		if (collider->colliderType == ColliderComponent::BOX && collider->boundBox)
		{
			hit = collider->boundBox->Intersects(rayOrigin, rayDir, dist);
		}
		else if (collider->colliderType == ColliderComponent::SPHERE && collider->boundSphere)
		{
			hit = collider->boundSphere->Intersects(rayOrigin, rayDir, dist);
		}

		if (hit && dist > 0.0f && dist < closestDist && dist <= heldTorch->placeRange)
		{
			closestDist = dist;
			hitFound = true;
		}
	}

	if (!hitFound)
		return;

	// Calculer le point d'impact et poser la torche
	DirectX::XMVECTOR hitPoint = DirectX::XMVectorAdd(rayOrigin, DirectX::XMVectorScale(rayDir, closestDist));
	Vector3f hitPos;
	XMStoreFloat3(&hitPos, hitPoint);

	TransformComponent* torchTransform = componentManager->GComponent<TransformComponent>(heldTorchEntity);
	if (!torchTransform)
		return;

	torchTransform->localTransform.position = hitPos;
	torchTransform->localTransform.scale = { 0.2f, 0.6f, 0.2f };
	torchTransform->localTransform.SYPR(0, 0, 0);

	// Réinitialiser l'état de la torche
	heldTorch->isPickedUp = false;
	heldTorch->isLightOn = false;
	heldTorch->ownerEntity = 0;
	heldTorch->stressLevel = 0.0f;

	// Remettre les post-process à leurs valeurs normales
	if (heldTorch->gameShaderEntity != 0)
	{
		PostProcessComponent* ppGame = componentManager->GComponent<PostProcessComponent>(heldTorch->gameShaderEntity);
		if (ppGame)
			ppGame->params0 = { 1.0f, 1.5f, 1.0f, 0.0f };
	}
	if (heldTorch->celShadingEntity != 0)
	{
		PostProcessComponent* ppCel = componentManager->GComponent<PostProcessComponent>(heldTorch->celShadingEntity);
		if (ppCel)
		{
			ppCel->params0 = { 6.f, .2f, 0.5f, 0.5f };
			ppCel->params1 = { 0.5f, 1.f, 1.f, 0.f };
		}
	}
}

void NextShader(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->nextShader = true;
	_Log("NextShader");
}

void PreviousShader(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->previousShader = true;
	_Log("PreviousShader");
}

void NextParam(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->nextParam = true;
	_Log("NextParam");
}

void PreviousParam(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->previousParam = true;
	_Log("PreviousParam");
}

void AddZOrder(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->addZOrder = true;
	_Log("AddZOrder");
}

void RemoveZOrder(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->removeZOrder = true;
	_Log("RemoveZOrder");
}

void AddMoreShader(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->more = true;
	_Log("+Shader");
}

void AddLessShader(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->less = true;
	_Log("-Shader");
}

void MultiplierShader(uint32 entity, GameManager* _gameManager) 
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	PostProcessSettingsComponent* postProcessSettings = componentManager->GComponent<PostProcessSettingsComponent>(entity);
	postProcessSettings->multiplier = true;
	_Log("*Shader");
}