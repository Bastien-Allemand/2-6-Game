#include "pch.h"
#include "PathfindingSystem.h"

#include "Component/PathfindingMapComponent.h"
#include "Component/PathfindingEntityMovementComponent.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

#include <queue>
#include <limits>
#include <cmath>
#include <algorithm>

struct CompareTileAStar {
	bool operator()(Node<Tile>* a, Node<Tile>* b) const {
		if (a->Data->TotalCost == b->Data->TotalCost) {
			if (a->Data->pos.x != b->Data->pos.x)
				return a->Data->pos.x > b->Data->pos.x;
			if (a->Data->pos.y != b->Data->pos.y)
				return a->Data->pos.y > b->Data->pos.y;
			return a->Data->pos.z > b->Data->pos.z;
		}
		return a->Data->TotalCost > b->Data->TotalCost;
	}
};

PathfindingSystem::PathfindingSystem()
{
	m_hashCode = typeid(PathfindingEntityMovementComponent).hash_code();
}

void PathfindingSystem::Init(GameManager* _gameManager)
{
	m_componentManager = _gameManager->GComponentManager();
}

void PathfindingSystem::Update(GameManager* _gameManager)
{
	for (uint32 entityID : m_entities)
	{
		PathfindingEntityMovementComponent* entity = m_componentManager->GComponent<PathfindingEntityMovementComponent>(entityID);
		if (entity == nullptr || entity->Map == nullptr || entity->EntityTile == nullptr || entity->EntityTarget == nullptr)
			continue;

		if (!entity->Update)
			continue;

		entity->Path.clear();
		if (AStar(entity))
		{
			GetTilePath(entity);
			entity->Update = false;
		}
	}
}

bool PathfindingSystem::AStar(PathfindingEntityMovementComponent* _entity)
{
	std::priority_queue<Node<Tile>*, std::vector<Node<Tile>*>, CompareTileAStar> priority;
	const float INF = std::numeric_limits<float>::infinity();

	for (size_t i = 0; i < _entity->Map->Map.size(); ++i) 
	{
		Node<Tile>* node = _entity->Map->Map[i];
		node->CameFrom = nullptr;
		node->Visited = false;

		int dx = node->Data->pos.x - _entity->EntityTarget->Data->pos.x;
		int dz = node->Data->pos.z - _entity->EntityTarget->Data->pos.z;
		int dy = node->Data->pos.y - _entity->EntityTarget->Data->pos.y;

		node->Data->DistanceToEnd = static_cast<float>(abs(dx) + abs(dy) + abs(dz));
		node->Data->DistanceToStart = INF;
		node->Data->TotalCost = INF;
	}

	_entity->EntityTile->Data->DistanceToStart = 0.0f;

	{
		int sx = _entity->EntityTile->Data->pos.x;
		int sz = _entity->EntityTile->Data->pos.z;
		int sy = _entity->EntityTile->Data->pos.y;
		int dx = sx - _entity->EntityTarget->Data->pos.x;
		int dz = sz - _entity->EntityTarget->Data->pos.z;
		int dy = sy - _entity->EntityTarget->Data->pos.y;
		_entity->EntityTile->Data->DistanceToEnd = static_cast<float>(abs(dx) + abs(dy) + abs(dz));
		_entity->EntityTile->Data->TotalCost = _entity->EntityTile->Data->DistanceToStart + _entity->EntityTile->Data->DistanceToEnd;
		_entity->EntityTile->Visited = false;
		_entity->EntityTile->CameFrom = nullptr;
	}

	priority.push(_entity->EntityTile);

	while (!priority.empty()) {
		Node<Tile>* front = priority.top();
		priority.pop();

		if (front == _entity->EntityTarget) {
			return true;
		}

		if (front->Visited) {
			continue;
		}
		front->Visited = true;

		for (size_t i = 0; i < front->Neighbors.size(); ++i) {
			Node<Tile>* neighbor = front->Neighbors[i];

			if (neighbor == nullptr) continue;
			if (neighbor->Visited) continue;
			if (!neighbor->Data->Walkable) continue;
			if (neighbor->Data->Player && neighbor != _entity->EntityTarget) continue;

			int dX = abs(front->Data->pos.x - neighbor->Data->pos.x);
			int dZ = abs(front->Data->pos.z - neighbor->Data->pos.z);
			int dY = abs(front->Data->pos.y - neighbor->Data->pos.y);

			float dist_base_move = (dX == 1 && dY == 1 && dZ == 1) ? std::sqrt(3.0f) : 1.0f;
			float newDist = front->Data->DistanceToStart + dist_base_move;

			if (newDist < neighbor->Data->DistanceToStart) {
				neighbor->Data->DistanceToStart = newDist;
				neighbor->Data->TotalCost = newDist + neighbor->Data->DistanceToEnd;
				neighbor->CameFrom = front;
				priority.push(neighbor);
			}
		}
	}
	return false;
}

void PathfindingSystem::GetTilePath(PathfindingEntityMovementComponent* _entity)
{
	std::vector<Node<Tile>*> path;
	Node<Tile>* current = _entity->EntityTarget;

	while (current != nullptr) {
		path.push_back(current);
		current->Data->Way = true;
		if (current == _entity->EntityTile) break;
		current = current->CameFrom;
	}

	std::reverse(path.begin(), path.end());

	if (!path.empty() && path[0] == _entity->EntityTile) {
		_entity->Path = path;
	}
}

void PathfindingSystem::RoamMode(PathfindingEntityMovementComponent* _entity)
{
	if (_entity->Map == nullptr || _entity->Map->Map.empty())
		return;


	Vector<Node<Tile>*> walkables;
	for (Node<Tile>* n : _entity->Map->Map)
	{
		if (n && n->Data && n->Data->Walkable)
			walkables.push_back(n);
	}

	if (walkables.empty())
		return;


	Node<Tile>* chosen = nullptr;
	int attempts = 0;
	do {
		int idx = std::rand() % static_cast<int>(walkables.size());
		chosen = walkables[idx];
		attempts++;
	} while (chosen == _entity->EntityTile && attempts < 10);

	_entity->RoamTarget = chosen;
	_entity->EntityTarget = chosen;
	_entity->Update = true;
}
