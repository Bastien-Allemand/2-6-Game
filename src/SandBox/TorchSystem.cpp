#include "pch.h"
#include "TorchSystem.h"

#include "TorchComponent.h"
#include "Component/TransformComponent.h"
#include "Component/MeshComponent.h"
#include "Component/LightComponent.h"
#include "Component/PostProcessComponent.h"
#include "Manager/ComponentManager.h"
#include "Manager/GameManager.h"
#include "Cbuffers.h"

#include <algorithm>

TorchSystem::TorchSystem()
{
	m_hashCode = typeid(TorchComponent).hash_code();
}

void TorchSystem::Init(GameManager* _gameManager)
{
}

static float Lerp(float a, float b, float t)
{
	return a + (b - a) * t;
}

void TorchSystem::Update(GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();
	float dt = _gameManager->GCDeltaTime();

	for (auto entity : m_entities)
	{
		TorchComponent* torch = componentManager->GComponent<TorchComponent>(entity);
		if (!torch || !torch->isPickedUp || torch->ownerEntity == 0)
			continue;

		TransformComponent* ownerTransform = componentManager->GComponent<TransformComponent>(torch->ownerEntity);
		TransformComponent* torchTransform = componentManager->GComponent<TransformComponent>(entity);
		if (!ownerTransform || !torchTransform)
			continue;

		// --- Positionner la torche (main droite) ---
		Vector3f rightOffset = ownerTransform->localTransform.right * 0.4f;
		Vector3f downOffset = ownerTransform->localTransform.up * -0.3f;
		Vector3f forwardOffset = ownerTransform->localTransform.forward * 0.6f;

		torchTransform->localTransform.position =
			ownerTransform->localTransform.position + rightOffset + downOffset + forwardOffset;
		torchTransform->localTransform.quaternion = ownerTransform->localTransform.quaternion;
		torchTransform->localTransform.scale = { 0.15f, 0.5f, 0.15f };

		// --- Gérer le spotlight ---
		LightComponent* light = componentManager->GComponent<LightComponent>(entity);
		if (light && light->LightData)
		{
			if (torch->isLightOn && light->LightData)
			{
				light->LightData->strength = Vector3f(2.0f, 1.8f, 1.4f);
				light->LightData->direction = Normalize(ownerTransform->localTransform.forward);
				light->LightData->position = torchTransform->localTransform.position;
				light->LightData->falloffStart = 0.5f;
				light->LightData->falloffEnd = 20.0f;
				light->LightData->spotPower = 8.0f;
			}
			else
			{
				light->LightData->strength = Vector3f(0, 0, 0);
			}
		}

		// --- Mise à jour du stress ---
		if (torch->isLightOn)
		{
			// Lumière allumée : stress diminue
			torch->stressLevel -= torch->stressDecreaseSpeed * dt;
		}
		else
		{
			// Dans le noir : stress augmente
			torch->stressLevel += torch->stressIncreaseSpeed * dt;
		}
		torch->stressLevel = std::clamp(torch->stressLevel, 0.0f, 1.0f);

		float s = torch->stressLevel;

		// --- GameShader : désaturation + luminosité basse + contraste fort ---
		// Normal:  saturation=1.0  luminosité=1.5  contraste=1.0
		// Stress:  saturation=0.15 luminosité=0.3  contraste=2.0
		if (torch->gameShaderEntity != 0)
		{
			PostProcessComponent* ppGame = componentManager->GComponent<PostProcessComponent>(torch->gameShaderEntity);
			if (ppGame)
			{
				ppGame->params0.x = Lerp(1.0f, 0.15f, s);  // saturation
				ppGame->params0.y = Lerp(1.5f, 0.3f, s);   // luminosité
				ppGame->params0.z = Lerp(1.0f, 2.0f, s);   // contraste
			}
		}

		// --- Cel-shading : contours plus agressifs + couleur contours rouge ---
		// Normal: edgeThreshold=0.2  edgeMultiplier=1.0  edgeColor=(0.5,0.5,0.5)
		// Stress: edgeThreshold=0.04 edgeMultiplier=3.5  edgeColor=(0.3,0.0,0.0) rouge sombre
		if (torch->celShadingEntity != 0)
		{
			PostProcessComponent* ppCel = componentManager->GComponent<PostProcessComponent>(torch->celShadingEntity);
			if (ppCel)
			{
				ppCel->params0.y = Lerp(0.2f, 0.04f, s);   // edgeThreshold
				ppCel->params0.z = Lerp(0.5f, 0.35f, s);    // edgeColor.r
				ppCel->params0.w = Lerp(0.5f, 0.05f, s);    // edgeColor.g
				ppCel->params1.x = Lerp(0.5f, 0.05f, s);    // edgeColor.b
				ppCel->params1.y = Lerp(1.0f, 3.5f, s);    // edgeMultiplier
			}
		}
	}
}