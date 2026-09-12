#include "pch.h"
#include "GhostFlashSystem.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

#include "Gameplay Component/GhostStatusComponent.h"
#include "Gameplay Component/PhoneTorchComponent.h"
#include "Component/PathfindingEntityMovementComponent.h"
#include "Component/PathfindingMapComponent.h"
#include "Component/TransformComponent.h"
GhostFlashSystem::GhostFlashSystem() 
{
    m_hashCode = typeid(GhostStatusComponent).hash_code();
}

void GhostFlashSystem::Init(GameManager* _gameManager)
{
}

void GhostFlashSystem::Update(GameManager* _gameManager)
{
    float dt = _gameManager->GCDeltaTime();

    ComponentPool<GhostStatusComponent>* pool =
        m_componentManager->GPool<GhostStatusComponent>();

    for (uint32 ghostId : pool->GEntityIds())
    {
        GhostStatusComponent* status = m_componentManager->GComponent<GhostStatusComponent>(ghostId);
        PathfindingEntityMovementComponent* pathComp = m_componentManager->GComponent<PathfindingEntityMovementComponent>(ghostId);
        TransformComponent* tf = m_componentManager->GComponent<TransformComponent>(ghostId);

        if (status == nullptr)
            continue;


        if (status->isFlashed)
        {
            status->isFlashed = false;

            if (status->effect == GhostStatusComponent::FlashEffect::FullStun)
            {

                status->stunTimer = status->fullStunDuration;
                RepopRandom(ghostId, pathComp, tf);
                _Log("Ghost " + std::to_string(ghostId) + " FULL STUN + repop");
            }
            else if (status->effect == GhostStatusComponent::FlashEffect::MiniStun)
            {

                status->stunTimer = status->miniStunDuration;
                _Log("Ghost " + std::to_string(ghostId) + " MINI STUN");
            }

            if (pathComp)
            {
                pathComp->Path.clear();
                pathComp->Update = false;

                status->effect = GhostStatusComponent::FlashEffect::None;
            }

        }
        if (status->stunTimer > 0.f)
        {
            status->stunTimer -= dt;

            if (status->stunTimer <= 0.f)
            {
                status->stunTimer = 0.f;

                if (pathComp)
                {
                    pathComp->State = PathfindingEntityMovementComponent::AIState::Roam;
                    pathComp->Update = true;
                }
                _Log("Ghost " + std::to_string(ghostId) + " stun over, resuming");
            }
        }
    
    }
}
void GhostFlashSystem::RepopRandom(uint32 _ghostId, PathfindingEntityMovementComponent* _pathComp, TransformComponent* _tf)
{
    
    if (_pathComp == nullptr || _pathComp->Map == nullptr || _tf == nullptr)
        return;

    Vector<Node<Tile>*> walkables;
    for (Node<Tile>* n : _pathComp->Map->Map)
        if (n && n->Data && n->Data->Walkable && !n->Data->Player)
            walkables.push_back(n);

    if (walkables.empty())
        return;

    Node<Tile>* chosen = walkables[std::rand() % walkables.size()];
    _tf->localTransform.position = chosen->Data->pos;
    _pathComp->EntityTile = chosen;
    _pathComp->RoamTarget = nullptr;
    _pathComp->Path.clear();

}

