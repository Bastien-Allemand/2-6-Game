#pragma once
#include "ISystem.h"
class ComponentManager;
class CameraVisibilitySystem : public ISystem
{
public:
    CameraVisibilitySystem();
    void Init(GameManager* _gameManager) override;
    void Update(GameManager* _gameManager) override;
private:
    ComponentManager* m_componentManager = nullptr;
};