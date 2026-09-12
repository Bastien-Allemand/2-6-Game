#include "pch.h"
#include "BatterySystem.h"

#include "Manager/GameManager.h"
#include "Manager/InputManager.h"
#include "Manager/ComponentManager.h"

#include "Component/TransformComponent.h" 
#include "Gameplay Component/MechanicComponent.h"
#include "Gameplay Component/CamComponent.h"


BatterySystem::BatterySystem(uint32 _id)
{
	m_playerId = _id;
}

void BatterySystem::Init(GameManager* _gameManager)
{
	m_input = InputManager::GInstance();
	m_comp = _gameManager->GComponentManager();
}

void BatterySystem::Update(GameManager* _gameManager)
{
	if (_gameManager->GCDeltaTime() == 0.f)	return;

	//uninitialise
	if (m_playerMech == nullptr)
	{
		m_playerMech = m_comp->GComponent<MechanicComponent>(m_playerId);
		if (m_playerMech == nullptr) return;
	}

	if (m_input->IsKeyPressed(VK_LBUTTON))
	{
		if (m_playerMech->left == m_playerMech->BATTERY)
		{
			//can replenish if cam or talkie
			if (m_playerMech->right == m_playerMech->CAMERA)
			{
				CamComponent* camComp = m_comp->GComponent<CamComponent>(m_playerMech->idRight);
				camComp->batterylevel = 100;
				m_playerMech->left = m_playerMech->NONE;
			}
		}
	}
	else if (m_input->IsKeyPressed(VK_RBUTTON))
	{
		if (m_playerMech->right == m_playerMech->BATTERY)
		{
			//can replenish if cam or talkie
			if (m_playerMech->left == m_playerMech->CAMERA)
			{
				CamComponent* camComp = m_comp->GComponent<CamComponent>(m_playerMech->idLeft);
				camComp->batterylevel = 100;
				m_playerMech->right = m_playerMech->NONE;
			}
		}
	}

}
