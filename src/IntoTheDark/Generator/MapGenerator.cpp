#include "pch.h"
#include "MapGenerator.h"
#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"

#include "IRenderer.h"

#include "Component/TransformComponent.h"
#include "Component/ColliderComponent.h"
#include "Component/MeshComponent.h"
#include "Component/PhysicComponent.h"
#include "Component/PathfindingMapComponent.h"

#include "Gameplay Component/DrawerComponent.h"

#include "Mesh.h"
#include "Geometry.h"
#include "GeometryFactory.h"
#include "Texture.h"

#include "Core/Utils.h"
#include "File.h"

MapGenerator::MapGenerator()
{

}

void MapGenerator::BuildFirstMap()
{
	GameManager* gameManager = GameManager::GInstance();
	ComponentManager* componentManager = gameManager->GComponentManager();

	Vector<Geometry> mapGeometrys = GeometryFactory::LoadGeometry("../../res/Obj/Map.obj");

	m_debug = gameManager->GRenderEngine()->LoadTexture(L"../../res/Texture/vhs-broken.gif");

	for (Geometry geo : mapGeometrys)
	{
		Mesh tempMesh;
		gameManager->GRenderEngine()->InitMesh(tempMesh, geo);
		m_mapMesh.push_back(tempMesh);
	}

	for (size_t i = 0; i < m_mapMesh.size(); i++)
	{
		MapObj temp;
		temp.id = gameManager->AddNewEntity();
		temp.name = m_mapMesh[i].name;
		m_mapId.push_back(temp);

		TransformComponent* transform = componentManager->AddComponent<TransformComponent>(m_mapId.back().id);
		if (temp.name[0] != '@')
		{
			ColliderComponent* collider = componentManager->AddComponent<ColliderComponent>(m_mapId.back().id);
			collider->flag = 1;
			collider->colliderType = collider->BOX;
			collider->centerOffset = m_mapMesh[i].GCCenterOffset();
			collider->boundBox = m_mapMesh[i].GBounds();
			collider->isTrigger = true;
		}
		if (temp.name[0] == '$')
		{
			componentManager->AddComponent<DrawerComponent>(m_mapId.back().id);
		}

		MeshComponent* meshComp = componentManager->AddComponent<MeshComponent>(m_mapId.back().id);
		meshComp->mesh = &m_mapMesh[i];
		//meshComp->texture = m_debug;
	}
}

PathfindingMapComponent* MapGenerator::GetPathfindingMap()
{
	if (m_pathfindingMap == nullptr)
	{
		BuildMapFromObjPathfinding();
	}
	return m_pathfindingMap;
}

bool MapGenerator::BuildMapFromObjPathfinding()
{
	GameManager* gameManager = GameManager::GInstance();
	ComponentManager* componentManager = gameManager->GComponentManager();

	if (m_pathfindingMap == nullptr)
	{
		uint32 ownerId = gameManager->AddNewEntity();
		m_pathfindingMap = componentManager->AddComponent<PathfindingMapComponent>(ownerId);
	}
	else
	{
		for (Node<Tile>* node : m_pathfindingMap->Map)
		{
			if (node != nullptr)
			{
				delete node->Data;
				delete node;
			}
		}
		m_pathfindingMap->Map.clear();
	}

	File file("../../res/Obj/Pathfinding.obj", File::Type::READ_ONLY);
	if (!file.IsOpened())
		return false;

	while (!file.IsEnd())
	{
		String line = file.ReadLine();

		Vector<String> data = EmptyRemover(SplitString(line));
		if (data.empty())
			continue;
		if (!data[0].empty() && data[0][0] == '#')
			continue;

		if (data[0] == "v")
		{
			if (data.size() < 4)
				continue;

			Node<Tile>* node = new Node<Tile>;
			node->Data = new Tile;

			float x = std::stof(data[1].c_str());
			float y = std::stof(data[2].c_str());
			float z = std::stof(data[3].c_str());

			node->Data->pos = { x, y, z };
			m_pathfindingMap->Map.push_back(node);
		}
		else if (data[0] == "l")
		{
			if (data.size() < 3)
				continue;

			int first = std::stoi(data[1].c_str()) - 1;
			int second = std::stoi(data[2].c_str()) - 1;

			if (first < 0 || second < 0)
				continue;
			if (first >= static_cast<int>(m_pathfindingMap->Map.size()) || second >= static_cast<int>(m_pathfindingMap->Map.size()))
				continue;

			m_pathfindingMap->Map[first]->Neighbors.push_back(m_pathfindingMap->Map[second]);
			m_pathfindingMap->Map[second]->Neighbors.push_back(m_pathfindingMap->Map[first]);
		}
	}

	return true;
}