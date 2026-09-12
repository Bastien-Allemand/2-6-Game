#include "pch.h"
#include "DrawerSystem.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Manager/InputManager.h"

#include "Component/ColliderComponent.h"

#include "Gameplay Component/DrawerComponent.h"
#include "Gameplay Component/MechanicComponent.h"
#include "Gameplay Component/EndComponent.h"

#include "Component/TextComponent.h"
#include "Component/UITransformComponent.h"
#include "Font.h"

#include "Audio/AudioManager.h"


DrawerSystem::DrawerSystem(uint32 _id)
{
	m_hashCode = typeid(DrawerComponent).hash_code();
	m_playerId = _id;
}

void DrawerSystem::Init(GameManager* _gameManager)
{
	m_comp = _gameManager->GComponentManager();
	m_input = InputManager::GInstance();

	uint32 textId = _gameManager->AddNewEntity();
	UITransformComponent* uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(textId);
	m_notify = _gameManager->GComponentManager()->AddComponent<TextComponent>(textId);
	m_notify->pathTexture = new WString(L"../../res/Render/arial.dds");
	uiTransform->anchorMin = { 0.1f,0.1f };
	uiTransform->anchorMax = { 0.1f,0.1f };

	textId = _gameManager->AddNewEntity();
	uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(textId);
	m_textComponent = _gameManager->GComponentManager()->AddComponent<TextComponent>(textId);
	m_textComponent->pathTexture = new WString(L"../../res/Render/arial.dds");

	Font* arial = new Font;
	arial->LoadFontData(m_textComponent, L"../../res/Render/arial.fnt");
	arial->LoadFontData(m_notify, L"../../res/Render/arial.fnt");

}

void DrawerSystem::Update(GameManager* _gameManager) 
{
	if (_gameManager->GCDeltaTime() == 0.f)	return;

	float dt = _gameManager->GCDeltaTime();
	ComponentPool<EndComponent>* endpool = m_comp->GPool<EndComponent>();

	for (uint32 id : endpool->GEntityIds())
	{
		EndComponent* end = endpool->GComponent(id);
		if (end->resetDrawer)
		{
			first = false;
			end->resetDrawer = false;
		}
	}

	if (!first)
	{
		for (uint32 id : m_entities)
		{
			DrawerComponent* drawer = m_comp->GComponent<DrawerComponent>(id);
			drawer->content = NOTHING;
			drawer->interacted = false;
		}
		m_battery = 4;
		m_camera = 3;
		m_phone = 1;
		for (int i = 0; i < m_battery + m_camera + m_phone;)
		{

			int index = rand() % m_entities.size();
			DrawerComponent* drawer = m_comp->GComponent<DrawerComponent>(m_entities[index]);
			if (drawer->content != NOTHING)
			{
				continue;
			}
			else if (m_camera > 0)
			{
				drawer->content = CAMERA;
				m_camera--;
			}
			else if (m_battery > 0)
			{
				drawer->content = BATTERY;
				m_battery--;
			}
			else if (m_phone > 0)
			{
				drawer->content = PHONE;
				m_phone--;
			}
		}
		first = true;
	}
	m_textComponent->text = L"";
	for (uint32 entity : m_entities )
	{
		ColliderComponent* collider = m_comp->GComponent<ColliderComponent>(entity);

		for (uint32 collidedwith : collider->collideWith)
		{
			if (collidedwith == m_playerId)
			{
				MechanicComponent* mech = m_comp->GComponent<MechanicComponent>(m_playerId);
				DrawerComponent* drawer = m_comp->GComponent<DrawerComponent>(entity);
				m_textComponent->text = L"Use Empty Hand to loot";
				if (drawer->interacted)
				{
					m_textComponent->text = L"Empty";
					if (drawer->content == BATTERY)
					{
						m_textComponent->text = L"You can Only Hold 1 Battery";
					}
				}	
				
				//collided with player
				if(m_input->IsKeyDown(VK_LBUTTON) && mech->left == mech->NONE)
				{
					m_timer -= m_timerElapsed * dt;
			
					if (m_timer > 0)
						continue;

					_gameManager->GAudioManager()->Play("../../res/Sound/Looting.wav");
					if (drawer->content == BATTERY && mech->right == mech->BATTERY)
					{
						drawer->interacted = true;
						continue;
					}
					mech->left = (MechanicComponent::hold)drawer->content;
					switch (drawer->content)
					{
					case NOTHING:
						break;
					case CAMERA:
						m_notify->text = L"You got a Camera";
						m_popuptimer = 1.f;
						break;
					case PHONE:
						m_notify->text = L"You got a Phone";
						m_popuptimer = 1.f;
						break;
					case BATTERY:
						m_notify->text = L"You got a Battery";
						m_popuptimer = 1.f;
						break;
					default:
						break;
					}
					drawer->content = NOTHING;
					drawer->interacted = true;

				}
				else if (m_input->IsKeyDown(VK_RBUTTON) && mech->right == mech->NONE)
				{
					m_timer -= m_timerElapsed * dt;

					if (m_timer > 0)
						return;
					_gameManager->GAudioManager()->Play("../../res/Sound/Looting.wav");
					if (drawer->content == BATTERY && mech->left == mech->BATTERY)
					{
						drawer->interacted = true;
						continue;
					}
					mech->right = (MechanicComponent::hold)drawer->content;
					switch (drawer->content)
					{
					case NOTHING:
						break;
					case CAMERA:
						m_notify->text = L"You got a Camera";
						m_popuptimer = 1.f;
						break;
					case PHONE:
						m_notify->text = L"You got a Phone";
						m_popuptimer = 1.f;
						break;
					case BATTERY:
						m_notify->text = L"You got a Battery";
						m_popuptimer = 1.f;
						break;
					default:
						break;
					}
					drawer->content = NOTHING;
					drawer->interacted = true;

				}

				m_timer = m_timerReset;
			}
		}
	}
	m_popuptimer -= _gameManager->GCDeltaTime();
	if (m_popuptimer < 0 )
	{
		m_popuptimer = 0;
		m_notify->text = L"";
	}
}
