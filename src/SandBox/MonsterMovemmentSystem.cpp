#include "pch.h"
#include "MonsterMovemmentSystem.h"

#include "Component/PathfindingEntityMovementComponent.h"
#include "Component/PathfindingMapComponent.h"
#include "Component/TransformComponent.h"
#include "Component/CameraComponent.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

MonsterMovemmentSystem::MonsterMovemmentSystem()
{
	m_hashCode = typeid(PathfindingEntityMovementComponent).hash_code();
}

void MonsterMovemmentSystem::Init(GameManager* _gameManager)
{
	m_componentManager = _gameManager->GComponentManager();
}

void MonsterMovemmentSystem::Update(GameManager* _gameManager)
{
	ComponentPool<CameraComponent>* camPool = m_componentManager->GPool<CameraComponent>();
	Vector<uint32> camEntities = camPool->GEntityIds();
	if (camEntities.empty())
		return;

	uint32 cameraId = camEntities[0];
	for (uint32 id : camEntities)
	{
		CameraComponent* cam = m_componentManager->GComponent<CameraComponent>(id);
		if (cam != nullptr && cam->swapTothisCamera)
		{
			cameraId = id;
			break;
		}
	}

	TransformComponent* cameraTransform = m_componentManager->GComponent<TransformComponent>(cameraId);
	if (cameraTransform == nullptr)
		return;

	for (uint32 entityId : m_entities)
	{
		PathfindingEntityMovementComponent* pathComp = m_componentManager->GComponent<PathfindingEntityMovementComponent>(entityId);
		TransformComponent* transform = m_componentManager->GComponent<TransformComponent>(entityId);

		if (pathComp == nullptr || transform == nullptr || pathComp->Map == nullptr)
			continue;

		auto FindClosestNode = [](PathfindingMapComponent* map, const Vector3f& pos) -> Node<Tile>*
		{
			Node<Tile>* best = nullptr;
			float bestDistSq = FLT_MAX;

			for (size_t y = 0; y < map->Map.size(); ++y)
			{
				for (size_t x = 0; x < map->Map[y].size(); ++x)
				{
					Node<Tile>* n = map->Map[y][x];
					if (n == nullptr || n->Data == nullptr || !n->Data->Walkable)
						continue;

					float dx = n->Data->X - pos.x;
					float dz = n->Data->Z - pos.z;
					float distSq = dx * dx + dz * dz;

					if (distSq < bestDistSq)
					{
						bestDistSq = distSq;
						best = n;
					}
				}
			}
			return best;
		};

		Node<Tile>* closestMonsterTile = FindClosestNode(pathComp->Map, transform->localTransform.position);
		Node<Tile>* closestPlayerTile = FindClosestNode(pathComp->Map, cameraTransform->localTransform.position);

		if (closestMonsterTile == nullptr || closestPlayerTile == nullptr)
			continue;

		if (pathComp->EntityTile != closestMonsterTile || pathComp->EntityTarget != closestPlayerTile)
		{
			pathComp->EntityTile = closestMonsterTile;
			pathComp->EntityTarget = closestPlayerTile;
			pathComp->Update = true;
		}

		if (pathComp->Path.size() <= 1)
			continue;

		Node<Tile>* nextNode = pathComp->Path[1];
		if (nextNode == nullptr || nextNode->Data == nullptr)
		{
			pathComp->Path.clear();
			pathComp->Update = true;
			continue;
		}

		Vector3f targetPos = { nextNode->Data->X, nextNode->Data->Y, nextNode->Data->Z };
		Vector3f toTarget = targetPos - transform->localTransform.position;
		float distance = Length(toTarget);

		if (distance <= m_arrivalThreshold)
		{
			transform->localTransform.position = targetPos;
			pathComp->EntityTile = nextNode;
			pathComp->Path.erase(pathComp->Path.begin());

			if (pathComp->Path.size() <= 1)
				pathComp->Update = true;

			continue;
		}

		Vector3f dir = Normalize(toTarget);
		float step = m_moveSpeed * _gameManager->GCDeltaTime();
		if (step > distance) step = distance;

		transform->localTransform.position += dir * step;
	}
}
