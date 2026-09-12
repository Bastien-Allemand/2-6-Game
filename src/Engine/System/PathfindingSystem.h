#pragma once
#include "ISystem.h"

struct PathfindingMapComponent;
struct PathfindingEntityMovementComponent;

class ComponentManager;

class PathfindingSystem : public ISystem
{
public:
	PathfindingSystem();
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;
private:
	bool AStar(PathfindingEntityMovementComponent* _entity);
	void GetTilePath(PathfindingEntityMovementComponent* _entity);
	void RoamMode(PathfindingEntityMovementComponent* _entity);



	ComponentManager* m_componentManager = nullptr;
};