#include "pch.h"
#include "App.h"

#include "Manager/GameManager.h"
#include "Manager/SystemManager.h"
#include "Manager/ComponentManager.h"

#include "Generator/MapGenerator.h"
#include "Generator/PlayerGenerator.h"
#include "Generator/GhostGenerator.h"

#include "Gameplay System/MovementSystem.h"
#include "Gameplay System/CamSystem.h"
#include "Gameplay System/BatterySystem.h"
#include "Gameplay System/GhostMovemmentSystem.h"
#include "Gameplay System/DrawerSystem.h"
#include "Gameplay System/SoundSystem.h"
#include "Gameplay System/MenuSystem.h"
#include "Gameplay System/GhostAnimSystem.h"
#include "Gameplay System/PhoneSystem.h"
#include "Gameplay System/SanitySystem.h"

#include "System/PathfindingSystem.h"

#include "Component/LightComponent.h"
#include "Cbuffers.h"

void App::Initialize(GameManager* _gameManager)
{
	_gameManager->GSystemManager()->AddSystem(new MenuSystem);
	_gameManager->GSystemManager()->AddSystem(new MovementSystem);
	_gameManager->GSystemManager()->AddSystem(new PathfindingSystem);
	_gameManager->GSystemManager()->AddSystem(new SoundSystem);
	m_playerGen = new PlayerGenerator;
	uint32 playerid = _gameManager->AddNewEntity();
	m_playerGen->BuildFirstPlayer(playerid);
	_gameManager->GSystemManager()->AddSystem(new CamSystem(playerid));
	_gameManager->GSystemManager()->AddSystem(new BatterySystem(playerid));
	m_ghostGen = new GhostGenerator;
	m_ghostGen->InitResource(_gameManager);
	m_ghostGen->BuildGhost();
	_gameManager->GSystemManager()->AddSystem(new GhostMovemmentSystem(m_ghostGen->GGhostID()[0].id));

	_gameManager->GSystemManager()->AddSystem(new PhoneSystem(playerid, m_ghostGen->GId()));
	_gameManager->GSystemManager()->AddSystem(new SanitySystem(playerid, m_ghostGen->GId()));

	_gameManager->GSystemManager()->AddSystem(new DrawerSystem(playerid));

	m_mapGen = new MapGenerator;
	m_mapGen->BuildFirstMap();
	m_ghostGen->SetPathfindingMap(m_mapGen->GetPathfindingMap());
	_gameManager->GSystemManager()->AddSystem(new GhostAnimSystem(playerid, m_ghostGen));

	m_lightId = _gameManager->AddNewEntity();
	LightComponent* ambient = _gameManager->GComponentManager()->AddComponent<LightComponent>(m_lightId);
	ambient->type = LightComponent::LightType::Ambient;
	m_ambientLight = new Light();
	m_ambientLight->direction = { 0,1,0 };
	m_ambientLight->strength = Vector3f(0.5f, 0.5f, 0.5f);
	ambient->LightData = m_ambientLight;
}