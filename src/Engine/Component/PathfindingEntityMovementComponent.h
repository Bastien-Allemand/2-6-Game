#pragma once

struct Tile;
template<typename T>
struct Node;
struct PathfindingMapComponent;

struct PathfindingEntityMovementComponent
{
	PathfindingMapComponent* Map;

	Vector<Node<Tile>*> Path;

	Node<Tile>* EntityTile;
	Node<Tile>* EntityTarget;

	enum class AIState { Roam, Audio, Chase };
	AIState State = AIState::Roam;

	bool Update = true;
	Node<Tile>* RoamTarget = nullptr;
	Node<Tile>* AudioTarget = nullptr;
};