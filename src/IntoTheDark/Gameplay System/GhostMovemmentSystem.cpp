#include "pch.h"
#include "GhostMovemmentSystem.h"

#include "Component/PathfindingEntityMovementComponent.h"
#include "Component/PathfindingMapComponent.h"
#include "Component/TransformComponent.h"
#include "Component/CameraComponent.h"
#include "Gameplay Component/GhostStatusComponent.h"
#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Generator/GhostGenerator.h"
#include "Gameplay System/MovementSystem.h"

float GhostMovemmentSystem::m_stunDuration = 0.f;
uint32 GhostMovemmentSystem::m_stunnedGhostId = MAX_VALUE;

GhostMovemmentSystem::GhostMovemmentSystem(uint32 _id)
{
	m_hashCode = typeid(PathfindingEntityMovementComponent).hash_code();
	m_firstGhostIndex = _id;
}

void GhostMovemmentSystem::Init(GameManager* _gameManager)
{
	m_componentManager = _gameManager->GComponentManager();
}

void GhostMovemmentSystem::Update(GameManager* _gameManager)
{
	if (_gameManager->GCDeltaTime() == 0.f)
	{
		return;
	}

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

	static bool hasHeardSound = false;
	static Vector3f lastHeardPos = { 0,0,0 };

	Vector3f newSoundPos;
	if (MovementSystem::ConsumeLastSound(newSoundPos))
	{
		hasHeardSound = true;
		lastHeardPos = newSoundPos;
	}

	auto FindClosestNode = [](PathfindingMapComponent* map, const Vector3f& pos) -> Node<Tile>*
		{
			Node<Tile>* best = nullptr;
			float bestDistSq = FLT_MAX;

			for (size_t i = 0; i < map->Map.size(); i++)
			{
				Node<Tile>* n = map->Map[i];
				if (n == nullptr || n->Data == nullptr || !n->Data->Walkable)
					continue;

				float dx = n->Data->pos.x - pos.x;
				float dy = n->Data->pos.y - pos.y;
				float dz = n->Data->pos.z - pos.z;
				float distSq = dx * dx + dz * dz + dy * dy;

				if (distSq < bestDistSq)
				{
					bestDistSq = distSq;
					best = n;
				}
			}
			return best;
		};

	auto GetNodeByPos = [](PathfindingMapComponent* map, Vector3f pos) -> Node<Tile>*
		{
			for (size_t y = 0; y < map->Map.size(); ++y)
			{
				Node<Tile>* n = map->Map[y];
				if (n && n->Data && n->Data->pos.x == pos.x && n->Data->pos.y == pos.y && n->Data->pos.z == pos.z)
					return n;
			}
			return nullptr;
		};

	auto HasDirectLineOrDiagonalNoObstacle = [&](PathfindingMapComponent* map, Node<Tile>* from, Node<Tile>* to) -> bool
		{
			if (map == nullptr || from == nullptr || to == nullptr || from->Data == nullptr || to->Data == nullptr)
				return false;

			float x0 = from->Data->pos.x;
			float y0 = from->Data->pos.y;
			float z0 = from->Data->pos.z;
			float x1 = to->Data->pos.x;
			float y1 = to->Data->pos.y;
			float z1 = to->Data->pos.z;

			float dx = x1 - x0;
			float dy = y1 - y0;
			float dz = z1 - z0;

			if (!(dx == 0 || dy == 0 || dz == 0 || std::abs(dx) == std::abs(dy) || std::abs(dx) == std::abs(dz) || std::abs(dz) == std::abs(dy)))
				return false;

			float stepX = (dx > 0) ? 1 : (dx < 0 ? -1 : 0);
			float stepY = (dy > 0) ? 1 : (dy < 0 ? -1 : 0);
			float stepZ = (dz > 0) ? 1 : (dz < 0 ? -1 : 0);

			float cx = x0;
			float cy = y0;
			float cz = z0;

			while (cx != x1 || cy != y1 || cz != z1)
			{
				cx += stepX;
				cy += stepY;
				cz += stepZ;

				Node<Tile>* n = GetNodeByPos(map, { cx,cy,cz });
				if (n == nullptr || n->Data == nullptr || !n->Data->Walkable)
					return false;
			}

			return true;
		};

	static Vector<uint32> stoppedLogged;
	TransformComponent* firstTransform = m_componentManager->GComponent<TransformComponent>(m_firstGhostIndex);
	for (uint32 entityId : m_entities)
	{

		PathfindingEntityMovementComponent* pathComp = m_componentManager->GComponent<PathfindingEntityMovementComponent>(entityId);
		TransformComponent* transform = m_componentManager->GComponent<TransformComponent>(entityId);
		if (entityId != m_firstGhostIndex)
		{
			transform = firstTransform;
			continue;
		}
		GhostStatusComponent* status = m_componentManager->GComponent<GhostStatusComponent>(entityId);

		if (status && status->stunTimer > 0.f)
			continue;

		if (pathComp == nullptr || transform == nullptr || pathComp->Map == nullptr)
		{
			if (std::find(stoppedLogged.begin(), stoppedLogged.end(), entityId) == stoppedLogged.end())
			{
				_Log("Ghost " + std::to_string(entityId) + " stop: missing component/map");
				stoppedLogged.push_back(entityId);
			}
			continue;
		}

		// STUN : blocage position + timer local au système (pas global)
		if (entityId == m_stunnedGhostId && m_stunDuration > 0.f)
		{
			m_stunDuration -= _gameManager->GCDeltaTime();
			if (m_stunDuration < 0.f)
				m_stunDuration = 0.f;

			pathComp->Path.clear();
			pathComp->Update = false;

			if (m_stunDuration <= 0.f)
			{
				m_stunnedGhostId = MAX_VALUE;
				pathComp->Update = true;
			}
			continue;
		}

		Node<Tile>* closestGhostTile = FindClosestNode(pathComp->Map, transform->localTransform.position);
		Node<Tile>* closestPlayerTile = FindClosestNode(pathComp->Map, cameraTransform->localTransform.position);

		if (closestGhostTile == nullptr || closestPlayerTile == nullptr)
			continue;

		Node<Tile>* targetTile = nullptr;

		bool playerVisible = HasDirectLineOrDiagonalNoObstacle(
			pathComp->Map, closestGhostTile, closestPlayerTile);

		Node<Tile>* heardTile = FindClosestNode(pathComp->Map, lastHeardPos);
		Vector3f probaTarget = heardTile->Data->pos - firstTransform->localTransform.position;
		float probaDistance = Length(probaTarget);

		float proba = 1 - probaDistance / m_maxsound;
		if (proba < 0)
			proba = 0;

		proba = proba * 40 ;
		int random = rand() % 100;
		if (!(random < proba))
			hasHeardSound = false;



		if (playerVisible || probaDistance < 1)
		{
			pathComp->State = PathfindingEntityMovementComponent::AIState::Chase;
			pathComp->AudioTarget = nullptr;
			targetTile = closestPlayerTile;

			_Log("Ghost " + std::to_string(entityId) + " [CHASE]");
		}
		else if (hasHeardSound || pathComp->AudioTarget != nullptr )
		{
			
			if (heardTile != nullptr)
			{
				pathComp->State = PathfindingEntityMovementComponent::AIState::Audio;
				pathComp->AudioTarget = heardTile;
				targetTile = heardTile;

				_Log("Ghost " + std::to_string(entityId) + " [AUDIO]");

				if (closestGhostTile == heardTile)
				{
					hasHeardSound = false;
					pathComp->AudioTarget = nullptr;
					pathComp->State = PathfindingEntityMovementComponent::AIState::Roam;
				}
			}
		}
		else if(pathComp->AudioTarget == nullptr)
		{
			pathComp->State = PathfindingEntityMovementComponent::AIState::Roam;

			if ((pathComp->RoamTarget == nullptr)|| (pathComp->Path.size() <= 1 && closestGhostTile == pathComp->RoamTarget))
			{
				m_hasBeenSet = false;
			}

			
			if (!m_hasBeenSet)
			{
				Vector<Node<Tile>*> walkables;
				for (Node<Tile>* n : pathComp->Map->Map)
					if (n && n->Data && n->Data->Walkable)
						walkables.push_back(n);
					if (!walkables.empty())
					{
						Node<Tile>* chosen = nullptr;
						int attempts = 0;
						do {
							m_index = std::rand() % walkables.size();
							chosen = walkables[m_index];
							attempts++;
						} while (chosen == closestGhostTile && attempts < 10);

						pathComp->RoamTarget = chosen;
						m_hasBeenSet = true;
					}
			}
			targetTile = pathComp->RoamTarget;

			_Log("Ghost " + std::to_string(entityId) + " [ROAM]");
		}

		if (closestGhostTile == closestPlayerTile && closestGhostTile != nullptr)
		{
			Node<Tile>* bestNeighbor = nullptr;
			float bestDistSq = FLT_MAX;

			for (Node<Tile>* n : closestGhostTile->Neighbors)
			{
				if (n == nullptr || n->Data == nullptr || !n->Data->Walkable)
					continue;

				const float dx = n->Data->pos.x - cameraTransform->localTransform.position.x;
				const float dz = n->Data->pos.z - cameraTransform->localTransform.position.z;
				const float d2 = dx * dx + dz * dz;

				if (d2 < bestDistSq)
				{
					bestDistSq = d2;
					bestNeighbor = n;
				}
			}

			if (bestNeighbor != nullptr)
				targetTile = bestNeighbor;
		}

		if ((pathComp->EntityTile != closestGhostTile || pathComp->EntityTarget != targetTile) && targetTile != nullptr)
		{
			pathComp->EntityTile = closestGhostTile;
			// pathComp->EntityTarget = targetTile; // changement target pathfinding (désactivé pendant test)
			pathComp->EntityTarget = targetTile;
			pathComp->Update = true;
		}

		if (pathComp->Path.size() <= 1)
		{
			if (pathComp->EntityTile == pathComp->EntityTarget)
				_Log("Ghost " + std::to_string(entityId) + " stop: start==target g("
					+ std::to_string(closestGhostTile->Data->pos.x) + "," + std::to_string(closestGhostTile->Data->pos.y) + "," + std::to_string(closestGhostTile->Data->pos.z)
					+ ") p(" + std::to_string(closestPlayerTile->Data->pos.x) + "," + std::to_string(closestPlayerTile->Data->pos.y) + "," + std::to_string(closestPlayerTile->Data->pos.z) + ")");

			if (std::find(stoppedLogged.begin(), stoppedLogged.end(), entityId) == stoppedLogged.end())
			{
				String reason = "Ghost " + std::to_string(entityId) + " stop: path<=1";
				if (pathComp->EntityTile && pathComp->EntityTile->Data)
				{
					reason += " tile("
						+ std::to_string(pathComp->EntityTile->Data->pos.x) + ","
						+ std::to_string(pathComp->EntityTile->Data->pos.y) + ","
						+ std::to_string(pathComp->EntityTile->Data->pos.z) + ")";
				}
				_Log(reason);
				stoppedLogged.push_back(entityId);
			}

			// Si on a atteint la cible "dernier son", on oublie ce son
			if (hasHeardSound && targetTile == pathComp->EntityTarget && targetTile == closestGhostTile)
				hasHeardSound = false;
		}

		if (pathComp->Path.size() > 1 == false)
		{
			continue;
		}
		Node<Tile>* nextNode = pathComp->Path[1];
		if (nextNode == nullptr || nextNode->Data == nullptr)
		{
			if (std::find(stoppedLogged.begin(), stoppedLogged.end(), entityId) == stoppedLogged.end())
			{
				_Log("Ghost " + std::to_string(entityId) + " stop: nextNode invalid");
				stoppedLogged.push_back(entityId);
			}

			pathComp->Path.clear();
			pathComp->Update = true;
			continue;
		}

		Vector3f targetPos = { nextNode->Data->pos.x, nextNode->Data->pos.y, nextNode->Data->pos.z };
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

		/*{
			auto it = std::find(stoppedLogged.begin(), stoppedLogged.end(), entityId);
			if (it != stoppedLogged.end())
			{
				_Log("Ghost " + std::to_string(entityId) + " resume moving");
				stoppedLogged.erase(it);
			}
		}*/
		_Log("target " + std::to_string(pathComp->EntityTarget->Data->pos.x) + ", " + std::to_string(pathComp->EntityTarget->Data->pos.z));
	}
}

void GhostMovemmentSystem::StunGhost(uint32 _ghostId, float _duration)
{
	if (m_stunDuration > 0.f)
		return;

	if (_duration <= 0.f)
		return;

	m_stunnedGhostId = _ghostId;
	m_stunDuration = _duration;
}
