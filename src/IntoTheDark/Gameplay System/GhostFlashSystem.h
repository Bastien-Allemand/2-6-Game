#pragma once
#include "ISystem.h"
class ComponentManager;
class PathfindingEntityMovementComponent;
class TransformComponent;
class GhostFlashSystem :public ISystem 
{
public:
	GhostFlashSystem();
	void Init(GameManager* _gameManager)override;
	void Update(GameManager* _gameManager) override;
	void RepopRandom(uint32 _ghostId, PathfindingEntityMovementComponent* _pathComp,TransformComponent* _tf);
private:
	ComponentManager* m_componentManager;
};

