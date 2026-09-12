#include "pch.h"
#include "MenuSystem.h"

#include "Gameplay Component/MovementComponent.h"
#include "Gameplay Component/PlayerComponent.h"

#include "Manager/ComponentManager.h"
#include "Manager/GameManager.h"
#include "Manager/InputManager.h"
#include "ComponentPool.h"

#include "Component/UIImageComponent.h"
#include "Component/UITransformComponent.h"
#include "Component/TextComponent.h"
#include "Component/TransformComponent.h"
#include "Component/PathfindingMapComponent.h"
#include "Component/PathfindingEntityMovementComponent.h"

#include "Gameplay Component/KeyBindComponent.h"
#include "Gameplay Component/EndComponent.h"
#include "Gameplay Component/MechanicComponent.h"

#include "Audio/AudioManager.h"
#include "Audio/Sound.h"

#include "Font.h"

MenuSystem::MenuSystem()
{

}

void MenuSystem::Init(GameManager* _gameManager)
{
	m_comp = _gameManager->GComponentManager();
	m_input = InputManager::GInstance();

	
	//pause
	uint32 id = _gameManager->AddNewEntity();
	UITransformComponent* transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,0 };
	transform->anchorMax = { 1.5f,1.5f };
	m_pauseResume = m_comp->AddComponent<UIImageComponent>(id);
	m_pauseResume->texturePath = L"../../res/Texture/housebackgroundresume.png";
	m_pauseResume->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,0 };
	transform->anchorMax = { 1.5f,1.5f };
	m_pauseOption = m_comp->AddComponent<UIImageComponent>(id);
	m_pauseOption->texturePath = L"../../res/Texture/housebackgroundoption.png";
	m_pauseOption->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,0 };
	transform->anchorMax = { 1.5f,1.5f };
	m_pauseQuit = m_comp->AddComponent<UIImageComponent>(id);
	m_pauseQuit->texturePath = L"../../res/Texture/housebackgroundquit.png";
	m_pauseQuit->visible = false;
	//start
	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,0 };
	transform->anchorMax = { 1.5f,1.5f };
	m_startPlay = m_comp->AddComponent<UIImageComponent>(id);
	m_startPlay->texturePath = L"../../res/Texture/MenuStartStartButton.png";
	m_startPlay->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,0 };
	transform->anchorMax = { 1.5f,1.5f };
	m_startQuit = m_comp->AddComponent<UIImageComponent>(id);
	m_startQuit->texturePath = L"../../res/Texture/MenuStartQuitButton.png";
	m_startQuit->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,0 };
	transform->anchorMax = { 1.5f,1.5f };
	m_startOption = m_comp->AddComponent<UIImageComponent>(id);
	m_startOption->texturePath = L"../../res/Texture/MenuStartOptionButton.png";
	m_startOption->visible = false;
	//option
	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,50 };
	transform->anchorMax = { 1.4f,1.5f };
	m_qwerty = m_comp->AddComponent<UIImageComponent>(id);
	m_qwerty->texturePath = L"../../res/Texture/KeyBindsQWERTY.png";
	m_qwerty->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,50 };
	transform->anchorMax = { 1.4f,1.5f };
	m_azerty = m_comp->AddComponent<UIImageComponent>(id);
	m_azerty->texturePath = L"../../res/Texture/KeyBindsAzerty.png";
	m_azerty->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,-28 };
	transform->anchorMax = { 1.5f,1.4f };
	m_gameOver = m_comp->AddComponent<UIImageComponent>(id);
	m_gameOver->texturePath = L"../../res/Texture/GameOver.png";
	m_gameOver->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,-28 };
	transform->anchorMax = { 1.5f,1.4f };
	m_win = m_comp->AddComponent<UIImageComponent>(id);
	m_win->texturePath = L"../../res/Texture/Win.png";
	m_win->visible = false;

	id = _gameManager->AddNewEntity();
	transform = m_comp->AddComponent<UITransformComponent>(id);
	transform->anchoredPosition = { 0,0 };
	transform->anchorMax = { 1.5f,1.5f };
	m_screamer = m_comp->AddComponent<UIImageComponent>(id);
	m_screamer->texturePath = L"../../res/Texture/jumpscare.tiff";
	m_screamer->visible = false;

	Font* arial = new Font;

	uint32 textId = _gameManager->AddNewEntity();
	UITransformComponent* uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(textId);
	uiTransform->anchoredPosition = { 4,4 };
	m_txt = _gameManager->GComponentManager()->AddComponent<TextComponent>(textId);
	m_txt->pathTexture = new WString(L"../../res/Render/arial.dds");
	arial->LoadFontData(m_txt, L"../../res/Render/arial.fnt");

	id = _gameManager->AddNewEntity();
	m_end = m_comp->AddComponent<EndComponent>(id);

	m_intro = new Sound;
	m_intro->path = "../../res/Sound/IntroVoiceline.wav";
	m_intro->volume = 0.1f; 

	m_jump = new Sound;
	m_jump->path = "../../res/Sound/Screamer.mp3";
	m_jump->volume = 0.1f;

	_gameManager->GAudioManager()->LoadAudio(m_intro);
	_gameManager->GAudioManager()->LoadAudio(m_jump);
}

void MenuSystem::Update(GameManager* _gameManager)
{
	switch (m_end->ending)
	{
	case START:
		StartGame(_gameManager);
		m_enterPlay = false;
		break;

	case INPLAY:


		InPlay(_gameManager);
		break;

	case WIN:
		m_win->visible = true;
		m_gameOver->visible = false;
		m_screamer->visible = false;
		m_enterPlay = false;
		End(_gameManager);
		break;

	case LOSE:
	{
		bool sanityLose = false;
		ComponentPool<PlayerComponent>* playerPool = m_comp->GPool<PlayerComponent>();
		if (playerPool)
		{
			for (uint32 playerId : playerPool->GEntityIds())
			{
				PlayerComponent* player = playerPool->GComponent(playerId);
				if (player && player->sanityLevel >= 100.f)
				{
					sanityLose = true;
					break;
				}
			}
		}

		_gameManager->SSpeedTime(0.0f);

		if (sanityLose)
		{
			m_win->visible = false;
			m_gameOver->visible = false;

			if (!m_sanityScreamerPlaying)
			{
				m_sanityScreamerPlaying = true;
				m_sanityScreamerTimer = m_sanityScreamerDuration;
				m_screamer->visible = true;
				_gameManager->GAudioManager()->Play(&m_jump->sound);
			}

			m_sanityScreamerTimer -= _gameManager->GCTruDeltaTime();
			if (m_sanityScreamerTimer <= 0.f)
			{
				m_screamer->visible = false;
				m_sanityScreamerPlaying = false;
				TransitionToStart(_gameManager);
			}
		}
		else
		{
			m_screamer->visible = false;
			m_gameOver->visible = true;
			End(_gameManager);
		}
		m_enterPlay = false;
	}
	break;
	}

	if (!m_paused && m_timerRunning)
		m_timer -= _gameManager->GCDeltaTime();

	if (m_timer <= 0.f && m_end->ending == INPLAY)
		m_end->ending = WIN;
}

void MenuSystem::InPlay(GameManager* _gameManager)
{
	if (!m_enterPlay)
	{
		_gameManager->GAudioManager()->Play(&m_intro->sound);
		m_enterPlay = true;
		m_end->resetDrawer = true;
		m_end->resetPhone = true;
		m_end->resetCam = true;
		m_end->resetmech = true;
	}

	if (m_input->IsKeyPressed(VK_ESCAPE))
	{
		if (m_paused)
		{
			ComponentPool<MovementComponent>* pool = m_comp->GPool<MovementComponent>();
			Vector<uint32> entities = pool->GEntityIds();
			for (uint32 entity : entities)
			{
				MovementComponent* movement = m_comp->GComponent<MovementComponent>(entity);
				movement->lockCursor = true;
				movement->isActive = true;
			}
			m_pauseResume->visible = false;
			m_pauseOption->visible = false;
			m_pauseQuit->visible = false;
			m_azerty->visible = false;
			m_qwerty->visible = false;
			_gameManager->SSpeedTime(1);
			m_paused = false;
			m_chosekeybind = false;
		}
		else
		{
			ComponentPool<MovementComponent>* pool = m_comp->GPool<MovementComponent>();
			Vector<uint32> entities = pool->GEntityIds();
			for (uint32 entity : entities)
			{
				MovementComponent* movement = m_comp->GComponent<MovementComponent>(entity);
				movement->lockCursor = false;
				movement->isActive = false;
			}
			m_pauseResume->visible = true;
			_gameManager->SSpeedTime(0);
			m_paused = true;
		}
	}
	if (m_paused)
	{
		if (m_input->IsKeyPressed(VK_DOWN) && i < 2)
			i++;
		if (m_input->IsKeyPressed(VK_UP) && i > 0)
			i--;
		switch (i)
		{
		case 0:
			m_pauseResume->visible = true;
			m_pauseOption->visible = false;
			m_pauseQuit->visible = false;
			break;
		case 1:
			m_pauseResume->visible = false;
			m_pauseOption->visible = true;
			m_pauseQuit->visible = false;
			break;
		case 2:
			m_pauseResume->visible = false;
			m_pauseOption->visible = false;
			m_pauseQuit->visible = true;
			break;
		default:
			break;
		}
		if (m_input->IsKeyPressed(VK_RETURN))
		{
			switch (i)
			{
			case 0:
			{
				ComponentPool<MovementComponent>* pool = m_comp->GPool<MovementComponent>();
				Vector<uint32> entities = pool->GEntityIds();
				for (uint32 entity : entities)
				{
					MovementComponent* movement = m_comp->GComponent<MovementComponent>(entity);
					movement->lockCursor = true;
					movement->isActive = true;
				}

				m_pauseResume->visible = false;
				m_pauseOption->visible = false;
				m_pauseQuit->visible = false;
				m_azerty->visible = false;
				m_qwerty->visible = false;
				_gameManager->SSpeedTime(1);
				m_paused = false;
				m_chosekeybind = false;
			}
			break;
			case 1:
				m_pauseResume->visible = false;
				m_pauseOption->visible = false;
				m_pauseQuit->visible = false;
				m_chosekeybind = true;
				break;
			case 2:
				TransitionToStart(_gameManager);
				break;
			default:
				break;
			}
		}
	}
	if (m_chosekeybind)
	{
		ComponentPool<KeyBindComponent>* bindpool = m_comp->GPool<KeyBindComponent>();
		m_txt->text = L"<Qwerty|Azerty>";
		if (m_input->IsKeyPressed(VK_LEFT))
		{
			ComponentPool<KeyBindComponent>* bindpool = m_comp->GPool<KeyBindComponent>();
			for (uint32 i : bindpool->GEntityIds())
			{
				KeyBindComponent* keybind = bindpool->GComponent(i);
				keybind->Keybinds = keybind->QWERTY;
			}
		}
		if (m_input->IsKeyPressed(VK_RIGHT))
		{
			
			for (uint32 i : bindpool->GEntityIds())
			{
				KeyBindComponent* keybind = bindpool->GComponent(i);
				keybind->Keybinds = keybind->AZERTY;
			}
		}
		for (uint32 i : bindpool->GEntityIds())
		{
			KeyBindComponent* keybind = bindpool->GComponent(i);
			if (keybind->Keybinds == keybind->AZERTY)
			{
				m_azerty->visible = true;
				m_qwerty->visible = false;
			}
			else if (keybind->Keybinds == keybind->QWERTY)
			{
				m_qwerty->visible = true;
				m_azerty->visible = false;
			}
		}
	}
	else
	{
		m_txt->text = L"";
	}

}

void MenuSystem::End(GameManager* _gameManager)
{
	_gameManager->SSpeedTime(0.0f);

	m_enterPlay = true;
	m_pauseResume->visible = false;
	m_pauseOption->visible = false;
	m_pauseQuit->visible = false;
	m_azerty->visible = false;
	m_qwerty->visible = false;
	m_paused = true;
	m_chosekeybind = false;

	ComponentPool<MovementComponent>* pool = m_comp->GPool<MovementComponent>();
	Vector<uint32> entities = pool->GEntityIds();
	for (uint32 entity : entities)
	{
		MovementComponent* movement = m_comp->GComponent<MovementComponent>(entity);
		movement->lockCursor = false;
		movement->isActive = false;
	}

	if (m_input->IsKeyPressed(VK_RETURN))
	{
		TransitionToStart(_gameManager);
		m_win->visible = false;
		m_gameOver->visible = false;
	}
}

void MenuSystem::StartGame(GameManager* _gameManager)
{
	m_paused = true;
	ComponentPool<MovementComponent>* pool = m_comp->GPool<MovementComponent>();
	Vector<uint32> entities = pool->GEntityIds();
	for (uint32 entity : entities)
	{
		MovementComponent* movement = m_comp->GComponent<MovementComponent>(entity);
		movement->lockCursor = false;
		movement->isActive = false;
	}
	if (m_input->IsKeyPressed(VK_ESCAPE) && m_qwerty->visible)
	{
		m_qwerty->visible = false;
	}
	if(m_input->IsKeyPressed(VK_ESCAPE) && m_azerty->visible)
	{
		m_azerty->visible = false;
	}
	else if (m_input->IsKeyPressed(VK_ESCAPE) )
	{
		_gameManager->Stop();
		
	}
	if (m_input->IsKeyPressed(VK_DOWN) && i < 2)
		i++;
	if (m_input->IsKeyPressed(VK_UP) && i > 0)
		i--;
	switch (i)
	{
	case 0:
		m_startPlay->visible = true;
		m_startOption->visible = false;
		m_startQuit->visible = false;
		break;
	case 1:
		m_startPlay->visible = false;
		m_startOption->visible = true;
		m_startQuit->visible = false;
		break;
	case 2:
		m_startPlay->visible = false;
		m_startOption->visible = false;
		m_startQuit->visible = true;
		break;
	default:
		break;
	}
	if (m_input->IsKeyPressed(VK_RETURN))
	{
		switch (i)
		{
		case 0:
		{
			TransitionToInPlay(_gameManager);
			
		}
		break;
		case 1:
			m_startPlay->visible = false;
			m_startOption->visible = false;
			m_startQuit->visible = false;
			m_chosekeybind = true;
			break;
		case 2:
			_gameManager->Stop();
			break;
		default:
			break;
		}
	}
	if (m_chosekeybind)
	{
		m_txt->text = L"<Qwerty|Azerty>";
		if (m_input->IsKeyPressed(VK_LEFT))
		{
			m_qwerty->visible = true;
			m_azerty->visible = false;
			ComponentPool<KeyBindComponent>* bindpool = m_comp->GPool<KeyBindComponent>();
			for (uint32 i : bindpool->GEntityIds())
			{
				KeyBindComponent* keybind = bindpool->GComponent(i);
				keybind->Keybinds = keybind->QWERTY;
			}
		}
		if (m_input->IsKeyPressed(VK_RIGHT))
		{
			m_azerty->visible = true;
			m_qwerty->visible = false;
			ComponentPool<KeyBindComponent>* bindpool = m_comp->GPool<KeyBindComponent>();
			for (uint32 i : bindpool->GEntityIds())
			{
				KeyBindComponent* keybind = bindpool->GComponent(i);
				keybind->Keybinds = keybind->AZERTY;
			}
		}
	}
	else
	{
		m_txt->text = L"";
	}

}

void MenuSystem::ResetTimer()
{
	m_timer = 1800.0f;
}

void MenuSystem::StartTimer()
{
	m_timerRunning = true;
}

void MenuSystem::TransitionToStart(GameManager* _gameManager)
{
	_gameManager->SSpeedTime(1.0f);
	ResetTimer();
	m_timerRunning = false;

	m_sanityScreamerPlaying = false;
	m_sanityScreamerTimer = 0.f;

	m_screamer->visible = false;
	m_end->ending = START;
	m_win->visible = false;
	m_gameOver->visible = false;
	i = 0;

	ComponentPool<PlayerComponent>* playerPool = m_comp->GPool<PlayerComponent>();
	if (playerPool)
	{
		for (uint32 playerId : playerPool->GEntityIds())
		{
			PlayerComponent* player = playerPool->GComponent(playerId);
			if (player) player->sanityLevel = 0.f;
		}
	}
}

void MenuSystem::TransitionToInPlay(GameManager* _gameManager)
{
	_gameManager->SSpeedTime(1.0f);
	i = 0;
	ResetTimer();

	ResetStartSpawns(_gameManager);

	m_end->ending = INPLAY;
	m_startPlay->visible = false;
	m_paused = false;
	StartTimer();

	ComponentPool<MovementComponent>* pool = m_comp->GPool<MovementComponent>();
	for (uint32 entity : pool->GEntityIds())
	{
		MovementComponent* movement = m_comp->GComponent<MovementComponent>(entity);
		movement->lockCursor = true;
		movement->isActive = true;
	}
}

void MenuSystem::ResetStartSpawns(GameManager* _gameManager)
{
	ComponentPool<PlayerComponent>* playerPool = m_comp->GPool<PlayerComponent>();
	if (playerPool == nullptr)
		return;

	Vector<uint32> playerIds = playerPool->GEntityIds();
	if (playerIds.empty())
		return;

	const uint32 playerId = playerIds[0];
	TransformComponent* playerTransform = m_comp->GComponent<TransformComponent>(playerId);
	if (playerTransform == nullptr)
		return;

	playerTransform->localTransform.position = { 0.0f, 0.0f, 0.0f };
	playerTransform->localTransform.SWorldRotation(0.0f, 0.0f, 0.0f);

	ComponentPool<PathfindingMapComponent>* mapPool = m_comp->GPool<PathfindingMapComponent>();
	if (mapPool == nullptr)
		return;

	Vector<uint32> mapIds = mapPool->GEntityIds();
	if (mapIds.empty())
		return;

	PathfindingMapComponent* map = mapPool->GComponent(mapIds[0]);
	if (map == nullptr || map->Map.empty())
		return;

	Node<Tile>* farthest = nullptr;
	float bestDistSq = -1.0f;
	const Vector3f playerPos = playerTransform->localTransform.position;

	for (Node<Tile>* node : map->Map)
	{
		if (node == nullptr || node->Data == nullptr || !node->Data->Walkable)
			continue;

		Vector3f d = node->Data->pos - playerPos;
		float distSq = d.x * d.x + d.y * d.y + d.z * d.z;

		if (distSq > bestDistSq)
		{
			bestDistSq = distSq;
			farthest = node;
		}
	}

	if (farthest == nullptr)
		return;

	ComponentPool<PathfindingEntityMovementComponent>* ghostPathPool = m_comp->GPool<PathfindingEntityMovementComponent>();
	if (ghostPathPool == nullptr)
		return;

	for (uint32 ghostId : ghostPathPool->GEntityIds())
	{
		TransformComponent* ghostTransform = m_comp->GComponent<TransformComponent>(ghostId);
		if (ghostTransform)
		{
			ghostTransform->localTransform.position = farthest->Data->pos;
			ghostTransform->localTransform.SWorldRotation(0.0f, 0.0f, 0.0f);
		}

		PathfindingEntityMovementComponent* path = ghostPathPool->GComponent(ghostId);
		if (path)
		{
			path->Path.clear();
			path->EntityTile = nullptr;
			path->EntityTarget = nullptr;
			path->RoamTarget = nullptr;
			path->AudioTarget = nullptr;
			path->Update = true;
		}
	}
}