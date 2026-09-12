#include "pch.h"
#include "LightSystem.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

#include "IRenderer.h"

#include "Component/LightComponent.h"
#include "Component/TransformComponent.h"

LightSystem::LightSystem()
{
	m_hashCode = typeid(LightComponent).hash_code();

}

void LightSystem::Init(GameManager* _gameManager)
{
	m_renderer = _gameManager->GRenderEngine();
	m_componentManager = _gameManager->GComponentManager();
}

void LightSystem::Update(GameManager* _gameManager)
{
	for (uint32& entityId : m_entities)
	{
		LightComponent* lightComponent = m_componentManager->GComponent<LightComponent>(entityId);
		if (!lightComponent->initialize)
		{
			if(lightComponent->type == 0)
			{
				m_renderer->SLight(lightComponent->LightData, lightComponent->type);
			}
			else
			{
				m_renderer->AddLight(lightComponent->LightData, lightComponent->type);
			}
			lightComponent->initialize = true;
		}
		TransformComponent* transformComponent = m_componentManager->GComponent<TransformComponent>(entityId);

	}
}
