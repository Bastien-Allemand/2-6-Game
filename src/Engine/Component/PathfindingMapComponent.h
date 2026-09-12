#pragma once
struct Tile {
	Vector3f pos;
	bool Walkable = true;
	bool Player = false;

	float DistanceToEnd = 0.f;
	float DistanceToStart = 0.f;
	float TotalCost;

	bool Way;
	Tile* WayFrom;
	
};

template<typename T>
struct Node {
	T* Data;

	bool Visited = false;
	Node* CameFrom = nullptr;
	Vector<Node<Tile>*> Neighbors;
};

struct PathfindingMapComponent
{
	Vector<Node<Tile>*> Map;
};