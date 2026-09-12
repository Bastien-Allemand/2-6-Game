#include "pch.h"
#include "GhostAnimSystem.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

#include "Generator/GhostGenerator.h"
#include "Component/TransformComponent.h"
#include "Component/PathfindingEntityMovementComponent.h"
#include "Component/PathfindingMapComponent.h"
#include "Core/Transform.h"
#include "Gameplay Component/MechanicComponent.h"

#include <queue>
#include <unordered_set>

GhostAnimSystem::GhostAnimSystem(uint32 _playerId, GhostGenerator* _ghostGen)
{
	m_playerId = _playerId;
	m_ghostGen = _ghostGen;
}

void GhostAnimSystem::Init(GameManager* _gameManager)
{
	m_compManager = _gameManager->GComponentManager();
}

void GhostAnimSystem::Update(GameManager* _gameManager)
{
	if (_gameManager->GCDeltaTime() == 0.f)	return;

	if (m_ghostGen == nullptr)
		return;

	TransformComponent* playerTransform = m_compManager->GComponent<TransformComponent>(m_playerId);
	if (playerTransform == nullptr)
		return;

	MechanicComponent* mech = m_compManager->GComponent<MechanicComponent>(m_playerId);
	if (mech == nullptr || !mech->camMode)
	{
		m_ghostGen->HideGhost();
		return;
	}

	// Spawn initial projeté sur une case walkable
	if (!m_hasGhostSpawn)
	{
		Vector3f desiredSpawnPos = playerTransform->localTransform.position;
		desiredSpawnPos += playerTransform->localTransform.right * 6.0f;
		desiredSpawnPos += playerTransform->localTransform.up * -0.8f;

		ComponentPool<PathfindingEntityMovementComponent>* pathPool = m_compManager->GPool<PathfindingEntityMovementComponent>();
		if (pathPool == nullptr || pathPool->GEntityIds().empty())
		{
			_Log("Ghost spawn waiting: no path entities");
			return;
		}

		PathfindingEntityMovementComponent* p0 = m_compManager->GComponent<PathfindingEntityMovementComponent>(pathPool->GEntityIds()[0]);
		if (p0 == nullptr || p0->Map == nullptr)
		{
			_Log("Ghost spawn waiting: path map null");
			return;
		}

		PathfindingMapComponent* map = p0->Map;

		auto FindClosestWalkable = [](PathfindingMapComponent* _map, const Vector3f& _pos) -> Node<Tile>*
		{
			Node<Tile>* best = nullptr;
			float bestDistSq = FLT_MAX;

			for (size_t i = 0; i < _map->Map.size(); ++i)
			{
				Node<Tile>* n = _map->Map[i];
				if (n == nullptr || n->Data == nullptr || !n->Data->Walkable)
					continue;
				float dx = n->Data->pos.x - _pos.x;
				float dy = n->Data->pos.y - _pos.y;
				float dz = n->Data->pos.z - _pos.z;
				float d3 = dx * dx + dy * dy + dz * dz;
				if (d3 < bestDistSq)
				{
					bestDistSq = d3;
					best = n;
				}
			}
			return best;
		};

		auto HasPath = [](Node<Tile>* _from, Node<Tile>* _to) -> bool
		{
			if (_from == nullptr || _to == nullptr) return false;
			if (_from == _to) return true;

			std::queue<Node<Tile>*> q;
			std::unordered_set<Node<Tile>*> visited;

			q.push(_from);
			visited.insert(_from);

			while (!q.empty())
			{
				Node<Tile>* cur = q.front();
				q.pop();

				for (Node<Tile>* n : cur->Neighbors)
				{
					if (n == nullptr || n->Data == nullptr || !n->Data->Walkable)
						continue;
					if (visited.find(n) != visited.end())
						continue;
					if (n == _to)
						return true;

					visited.insert(n);
					q.push(n);
				}
			}
			return false;
		};

		Node<Tile>* playerNode = FindClosestWalkable(map, playerTransform->localTransform.position);
		Node<Tile>* bestSpawn = nullptr;
		float bestDistSq = FLT_MAX;

		for (size_t i = 0; i < map->Map.size(); i++)
		{
			Node<Tile>* n = map->Map[i];
			if (n == nullptr || n->Data == nullptr || !n->Data->Walkable)
				continue;
			if (n->Neighbors.empty())
				continue;
			if (!HasPath(n, playerNode))
				continue;

			float dx = n->Data->pos.x - desiredSpawnPos.x;
			float dy = n->Data->pos.y - desiredSpawnPos.y;
			float dz = n->Data->pos.z - desiredSpawnPos.z;
			float d3 = dx * dx + dz * dz + dy * dy;

			if (d3 < bestDistSq)
			{
				bestDistSq = d3;
				bestSpawn = n;
			}
		}

		if (bestSpawn != nullptr)
		{
			m_ghostSpawnPos = { bestSpawn->Data->pos.x, bestSpawn->Data->pos.y, bestSpawn->Data->pos.z };
			_Log("Ghost spawn tile: (" + std::to_string(bestSpawn->Data->pos.x) + "," + std::to_string(bestSpawn->Data->pos.y) + "," + std::to_string(bestSpawn->Data->pos.z) + ")");
		}
		else if (playerNode != nullptr)
		{
			// fallback safe: case du joueur (au moins connectée)
			m_ghostSpawnPos = playerNode->Data->pos;
			_Log("Ghost spawn fallback to player tile");
		}
		else
		{
			_Log("Ghost spawn failed: no valid walkable tile");
			return;
		}

		m_hasGhostSpawn = true;
	}

	m_animTimer += _gameManager->GCDeltaTime();
	if (m_animTimer < m_frameDuration)
		return;

	m_animTimer -= m_frameDuration;

	const uint32 ghostFrameId = m_ghostGen->BuildGhost();
	if (ghostFrameId == MAX_VALUE)
		return;

	Vector3f forwardXZ = playerTransform->localTransform.forward;
	forwardXZ.y = 0.0f;
	if (Length(forwardXZ) <= 0.0001f)
		forwardXZ = VEC3_FOWARD;
	else
		forwardXZ = Normalize(forwardXZ);

	const float yawRad = std::atan2(forwardXZ.x, forwardXZ.z);
	const float yawDeg = yawRad * (180.0f / 3.14159265359f);

	Transform yawOnlyRotation;
	yawOnlyRotation.SWorldRotation(yawDeg, 0.0f, 0.0f);

	// Position pilote: entité ghost pathfinding (déplacée par GhostMovemmentSystem)
	Vector3f deployPos = m_ghostSpawnPos;
	ComponentPool<PathfindingEntityMovementComponent>* pathPool = m_compManager->GPool<PathfindingEntityMovementComponent>();
	if (pathPool != nullptr)
	{
		Vector<uint32> ids = pathPool->GEntityIds();
		if (!ids.empty())
		{
			TransformComponent* driverTransform = m_compManager->GComponent<TransformComponent>(ids[0]);
			if (driverTransform != nullptr)
			{
				const Vector3f& p = driverTransform->localTransform.position;
				const bool isDriverUninitialized = (std::abs(p.x) < 0.0001f && std::abs(p.y) < 0.0001f && std::abs(p.z) < 0.0001f);

				if (!isDriverUninitialized)
					deployPos = p;
				else
					_Log("Ghost driver still at (0,0,0), keeping walkable spawn");
			}
		}
	}

	m_ghostGen->DeployGhost(deployPos, yawOnlyRotation.quaternion, ghostFrameId);
}