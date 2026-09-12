#include "pch.h"
#include "CameraVisibilitySystem.h"
#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Component/CameraComponent.h"
#include "Component/MeshComponent.h"
#include  "IntoTheDark/Gameplay Component/CamComponent.h"

CameraVisibilitySystem::CameraVisibilitySystem()
{
    m_hashCode = typeid(CameraComponent).hash_code();
}

void CameraVisibilitySystem::Init(GameManager* _gameManager)
{
    m_componentManager = _gameManager->GComponentManager();
}

void CameraVisibilitySystem::Update(GameManager* _gameManager)
{

    bool isInCamMode = false;

    ComponentPool<CameraComponent>* camPool = m_componentManager->GPool<CameraComponent>();
    for (uint32 id : camPool->GEntityIds())
    {
        CameraComponent* cam = m_componentManager->GComponent<CameraComponent>(id);
        CamComponent* sec = m_componentManager->GComponent<CamComponent>(id);

      
        if (cam && sec && cam->swapTothisCamera && sec->isDeployed)
        {
            isInCamMode = true;
            break;
        }
    }


    ComponentPool<MeshComponent>* meshPool = m_componentManager->GPool<MeshComponent>();
    for (uint32 id : meshPool->GEntityIds())
    {
        MeshComponent* mesh = m_componentManager->GComponent<MeshComponent>(id);
        if (mesh && mesh->invisibleMesh)
            mesh->visible = isInCamMode;
    }
}