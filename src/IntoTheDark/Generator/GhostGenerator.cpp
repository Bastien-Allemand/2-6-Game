#include "pch.h"
#include "GhostGenerator.h"
#include "Manager/ComponentManager.h"
#include "Manager/GameManager.h"

#include "IRenderer.h"

#include "Component/TransformComponent.h"
#include "Component/MeshComponent.h"
#include "Component/PathfindingMapComponent.h"
#include "Component/PathfindingEntityMovementComponent.h"
#include "Gameplay Component/GhostStatusComponent.h"
#include "Gameplay System/GhostFlashSystem.h"

#include "Mesh.h"
#include "Texture.h"
#include "Geometry.h"
#include "GeometryFactory.h"

#include "Core/Utils.h"

GhostGenerator::~GhostGenerator()
{
	delete m_texGhost;
	m_meshGhost.clear();

	m_texGhost = nullptr;
}

GhostGenerator::GhostGenerator()
{
}

void GhostGenerator::InitResource(GameManager* _gameManager)
{
	m_gameManager = _gameManager;
	ComponentManager* componentManager = m_gameManager->GComponentManager();

	Vector<Geometry> ghostGeo = GeometryFactory::LoadGeometry("../../res/Obj/Ghost.obj");

	m_texGhost = _gameManager->GRenderEngine()->LoadTexture(L"../../res/Obj/Ghost.jpg");

	for (Geometry geo : ghostGeo)
	{
		Mesh tempMesh;
		m_gameManager->GRenderEngine()->InitMesh(tempMesh, geo);
		m_meshGhost.push_back(tempMesh);
	}

	for (size_t i = 0; i < m_meshGhost.size(); i++)
	{
		GhostObj temp;
		temp.id = m_gameManager->AddNewEntity();
		temp.name = m_meshGhost[i].name;
		m_ghostId.push_back(temp);

		componentManager->AddComponent<TransformComponent>(m_ghostId.back().id);

		MeshComponent* meshComp = componentManager->AddComponent<MeshComponent>(m_ghostId.back().id);
		meshComp->mesh = &m_meshGhost[i];
		meshComp->texture = m_texGhost;
		meshComp->visible = (i == 0);
	}
	GhostStatusComponent* StatusComp = componentManager->AddComponent<GhostStatusComponent>(m_ghostId.back().id);
	
}

uint32 GhostGenerator::BuildGhost()
{
	const size_t frameCount = (m_ghostId.size() < 6) ? m_ghostId.size() : 6;
	if (frameCount == 0)
	{
		return 0;
	}

	const uint32 id = m_ghostId[m_currentFrame].id;
	m_currentFrame = (m_currentFrame + 1) % static_cast<uint32>(frameCount);
	return id;
}

void GhostGenerator::DeployGhost(Vector3f _pos, Quaternion _orientation, uint32 _id)
{
	ComponentManager* componentManager = m_gameManager->GComponentManager();

	for (size_t i = 0; i < m_ghostId.size(); i++)
	{
		const uint32 entityId = m_ghostId[i].id;

		TransformComponent* transform = componentManager->GComponent<TransformComponent>(entityId);
		if (transform)
		{
			transform->localTransform.position = _pos;
			transform->localTransform.SQuat(_orientation);
		}

		MeshComponent* meshComp = componentManager->GComponent<MeshComponent>(entityId);
		if (meshComp)
		{
			meshComp->visible = (entityId == _id);
		}
	}
}

void GhostGenerator::SetPathfindingMap(PathfindingMapComponent* _map)
{
	if (m_gameManager == nullptr || _map == nullptr)
		return;

	ComponentManager* componentManager = m_gameManager->GComponentManager();
	for (size_t i = 0; i < m_ghostId.size(); ++i)
	{
		PathfindingEntityMovementComponent* pathComp =
			componentManager->AddComponent<PathfindingEntityMovementComponent>(m_ghostId[i].id);

		pathComp->Map = _map;
		pathComp->EntityTile = nullptr;
		pathComp->EntityTarget = nullptr;
		pathComp->Path.clear();
		pathComp->Update = true;
	}
}

Vector<GhostObj> GhostGenerator::GGhostID()
{
	return m_ghostId;
}
void GhostGenerator::HideGhost()
{
	if (m_gameManager == nullptr)
		return;

	ComponentManager* componentManager = m_gameManager->GComponentManager();
	for (size_t i = 0; i < m_ghostId.size(); ++i)
	{
		MeshComponent* meshComp = componentManager->GComponent<MeshComponent>(m_ghostId[i].id);
		if (meshComp != nullptr)
		{
			meshComp->visible = false;
		}
	}
}
