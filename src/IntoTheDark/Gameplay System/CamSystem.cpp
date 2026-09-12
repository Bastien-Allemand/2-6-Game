#include "pch.h"
#include "CamSystem.h"
#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Manager/InputManager.h"

#include "Gameplay Component/CamComponent.h"
#include "Gameplay Component/MechanicComponent.h"


#include "Component/TransformComponent.h"
#include "Component/CameraComponent.h"
#include "Component/UITransformComponent.h"
#include "Component/UIImageComponent.h"
#include "Component/TextComponent.h"
#include "Component/MeshComponent.h"
#include "Gameplay Component/PhoneComponent.h"
#include "Font.h"

#include "Gameplay Component/MovementComponent.h"

#include "Generator/CameraGenerator.h"

CamSystem::CamSystem(uint32 _id)
{
	m_hashCode = typeid(CamComponent).hash_code();
	m_playerId = _id;
}

void CamSystem::Init(GameManager* _gameManager)
{
	m_compManager = _gameManager->GComponentManager();
	m_camGen = new CameraGenerator();
	m_camGen->InitResource(_gameManager);
	m_input = InputManager::GInstance();
	m_playerTransform = &m_compManager->GComponent<TransformComponent>(m_playerId)->localTransform;

	Font* arial = new Font;

	m_static = _gameManager->AddNewEntity();
	UITransformComponent* uitrans = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(m_static);
	m_imageStatic = _gameManager->GComponentManager()->AddComponent<UIImageComponent>(m_static);
	m_imageStatic->texturePath = L"../../res/Texture/vhs-broken.gif";
	m_imageStatic->InitImage();
	uitrans->anchoredPosition = { 0,0 };
	uitrans->anchorMax = { 1.5f,1.5f };

	uint32 textId = _gameManager->AddNewEntity();
	UITransformComponent* uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(textId);
	uiTransform->anchorMin = { 0.1f,0.1f };
	uiTransform->anchorMax = { 0.1f,0.1f };
	m_textComponent = _gameManager->GComponentManager()->AddComponent<TextComponent>(textId);
	m_textComponent->pathTexture = new WString(L"../../res/Render/arial.dds");
	arial->LoadFontData(m_textComponent, L"../../res/Render/arial.fnt");



	m_imageStatic->visible = false;
}

void CamSystem::Update(GameManager* _gameManager)
{
	if (_gameManager->GCDeltaTime() == 0.f)
	{
		m_textComponent->text = L"";
		return;
	}

	if (false)
	{
		ComponentPool<CamComponent>* camPool = m_compManager->GPool<CamComponent>();
		for (uint32 id : camPool->GEntityIds())
		{
			CamComponent* cam = camPool->GComponent(id);
			cam->batterylevel = 100;
			cam->isDeployed = false;
			MeshComponent* mesh = m_compManager->GComponent<MeshComponent>(id);
			mesh->visible = false;
		}
	}

	if (m_input->IsKeyPressed('F'))
	{

			if (m_camMode)
			{
				//remove cam mode
				m_compManager->GComponent<CameraComponent>(m_playerId)->swapTothisCamera = true;
				m_compManager->GComponent<MovementComponent>(m_playerId)->isActive = true;
				m_textComponent->text = L"";
				m_camMode = false;
				MechanicComponent* mech = m_compManager->GComponent<MechanicComponent>(m_playerId);				
				mech->camMode = false;
			}
			else
			{
				//activate cam mode
				if (m_deployedCams.size() > 0)
				{
					bool battery = false;
					MechanicComponent* mech = m_compManager->GComponent<MechanicComponent>(m_playerId);
					if (mech->left == mech->PHONE)
					{
						PhoneComponent* phone = m_compManager->GComponent<PhoneComponent>(mech->idLeft);
						if (phone->batteryLvl > 0)
						{
							battery = true;
						}
					}
					if (mech->right == mech->PHONE && !battery)
					{
						PhoneComponent* phone = m_compManager->GComponent<PhoneComponent>(mech->idRight);
						if (phone->batteryLvl > 0)
						{
							battery = true;
						}
					}
					if (battery)
					{
						m_compManager->GComponent<CameraComponent>(m_deployedCams[m_currentCamIndex])->swapTothisCamera = true;
						m_compManager->GComponent<MovementComponent>(m_playerId)->isActive = false;
						m_camMode = true;
						mech->camMode = true;
					}
				}
			}
	}
	m_imageStatic->visible = false;

	if (m_camMode)
	{
		if (m_input->IsKeyPressed(VK_LEFT))
		{
			if (m_deployedCams.size() > m_currentCamIndex + 1)
			{
				m_currentCamIndex++;
				m_compManager->GComponent<CameraComponent>(m_deployedCams[m_currentCamIndex])->swapTothisCamera = true;
			}
		}
		if (m_input->IsKeyPressed(VK_RIGHT))
		{
			if (m_currentCamIndex > 0)
			{
				m_currentCamIndex--;
				m_compManager->GComponent<CameraComponent>(m_deployedCams[m_currentCamIndex])->swapTothisCamera = true;
			}
		}
		CamComponent* battery = m_compManager->GComponent<CamComponent>(m_deployedCams[m_currentCamIndex]);
		battery->batterylevel -= _gameManager->GCDeltaTime() * 2;
		if (battery->batterylevel <= 0)
		{
			battery->batterylevel = 0;
			m_imageStatic->visible = true;

		}
		m_textComponent->text = L"Cam :" + std::to_wstring(m_currentCamIndex) + L" Battery : " + std::to_wstring((int)battery->batterylevel) + L"%";
		MechanicComponent* hands = m_compManager->GComponent<MechanicComponent>(m_playerId);
		if (hands->left == hands->PHONE)
		{
			PhoneComponent* phone = m_compManager->GComponent<PhoneComponent>(hands->idLeft);
			if (phone->batteryLvl < 0)
			{
				m_compManager->GComponent<CameraComponent>(m_playerId)->swapTothisCamera = true;
				m_compManager->GComponent<MovementComponent>(m_playerId)->isActive = true;
				m_textComponent->text = L"";
				m_camMode = false;
				hands->camMode = false;
			}
		}
		else if (hands->right == hands->PHONE)
		{
			PhoneComponent* phone = m_compManager->GComponent<PhoneComponent>(hands->idRight);
			if (phone->batteryLvl < 0)
			{
				m_compManager->GComponent<CameraComponent>(m_playerId)->swapTothisCamera = true;
				m_compManager->GComponent<MovementComponent>(m_playerId)->isActive = true;
				m_textComponent->text = L"";
				m_camMode = false;
				hands->camMode = false;
			}
		}
	}
	else
	{
		MechanicComponent* hands = m_compManager->GComponent<MechanicComponent>(m_playerId);
		if (hands->left == hands->CAMERA)
		{
			if (hands->idLeft == MAX_VALUE)
			{
				if (m_undeployedLeftCams == MAX_VALUE)
				{
					m_undeployedLeftCams = m_camGen->BuildCamera();
				}
				hands->idLeft = m_undeployedLeftCams;
			}
		}
		if (hands->right == hands->CAMERA)
		{
			if (hands->idRight == MAX_VALUE)
			{
				if (m_undeployedRightCams == MAX_VALUE)
				{
					m_undeployedRightCams = m_camGen->BuildCamera();
				}
				hands->idRight = m_undeployedRightCams;
			}
		}
	}


	if (m_input->IsKeyPressed(VK_LBUTTON) && !m_camMode)
	{
		MechanicComponent* hands = m_compManager->GComponent<MechanicComponent>(m_playerId);
		if (hands->left == hands->NONE)
		{
			uint32 pickup = MAX_VALUE;
			Vector3f closest = {-1,-1,-1};
			for (uint32 id : m_deployedCams)
			{
				TransformComponent* transform = m_compManager->GComponent<TransformComponent>(id);
				Vector3f dist = (transform->localTransform.position - m_playerTransform->position);
				dist.x = std::abs(dist.x);
				dist.y = std::abs(dist.y);
				dist.z = std::abs(dist.z);

				if (dist < 1)
				{
					if (closest.x == -1)
					{
						pickup = id;
						closest = dist;
					}
					else
					{
						if (closest > dist)
						{
							pickup = id;
							closest = dist;
						}
					}
				}
			}
			if (pickup != MAX_VALUE)
			{
				m_compManager->GComponent<MeshComponent>(pickup)->visible = false;
				m_undeployedLeftCams = pickup;
				auto it = find(m_deployedCams.begin(), m_deployedCams.end(), pickup);
				m_deployedCams.erase(it);
				hands->left = hands->CAMERA;
				hands->idLeft = m_undeployedLeftCams;
			}

		}
		else if (hands->left == hands->CAMERA)
		{
			if (m_undeployedLeftCams != MAX_VALUE)
			{
				m_camGen->DeployCamera(m_playerTransform->position + Vector3f(0, -0.8, 0), m_playerTransform->quaternion, m_undeployedLeftCams);
				m_deployedCams.push_back(m_undeployedLeftCams);
				m_undeployedLeftCams = MAX_VALUE;
			}
			else
			{
				m_undeployedLeftCams = m_camGen->BuildCamera();
				m_camGen->DeployCamera(m_playerTransform->position + Vector3f(0, -0.8, 0), m_playerTransform->quaternion, m_undeployedLeftCams);
				m_deployedCams.push_back(m_undeployedLeftCams);
				m_undeployedLeftCams = MAX_VALUE;
			}
			hands->left = hands->NONE;
			hands->idLeft = MAX_VALUE;
		}

	}

	if (m_input->IsKeyPressed(VK_RBUTTON) && !m_camMode )
	{
		MechanicComponent* hands = m_compManager->GComponent<MechanicComponent>(m_playerId);
		if (hands->right == hands->NONE)
		{
			uint32 pickup = MAX_VALUE;
			Vector3f closest = { -1,-1,-1 };
			for (uint32 id : m_deployedCams)
			{
				TransformComponent* transform = m_compManager->GComponent<TransformComponent>(id);
				Vector3f dist = (transform->localTransform.position - m_playerTransform->position);
				dist.x = std::abs(dist.x);
				dist.y = std::abs(dist.y);
				dist.z = std::abs(dist.z);

				if (dist < 1)
				{
					if (closest.x == -1)
					{
						pickup = id;
						closest = dist;
					}
					else
					{
						if (closest > dist)
						{
							pickup = id;
							closest = dist;
						}
					}
				}
			}
			if (pickup != MAX_VALUE)
			{
				m_compManager->GComponent<MeshComponent>(pickup)->visible = false;
				auto it = find(m_deployedCams.begin(), m_deployedCams.end(), pickup);
				m_deployedCams.erase(it);
				m_undeployedRightCams = pickup;
				hands->right = hands->CAMERA;
				hands->idRight = m_undeployedRightCams;
			}
		}
		else if (hands->right == hands->CAMERA)
		{
			if (m_undeployedRightCams != MAX_VALUE)
			{
				m_camGen->DeployCamera(m_playerTransform->position + Vector3f(0, -0.8, 0), m_playerTransform->quaternion, m_undeployedRightCams);
				m_deployedCams.push_back(m_undeployedRightCams);
				m_undeployedRightCams = MAX_VALUE;
			}
			else
			{
				m_undeployedRightCams = m_camGen->BuildCamera();
				m_camGen->DeployCamera(m_playerTransform->position + Vector3f(0, -0.8, 0), m_playerTransform->quaternion, m_undeployedRightCams);
				m_deployedCams.push_back(m_undeployedRightCams);
				m_undeployedRightCams = MAX_VALUE;
			}
			hands->right = hands->NONE;
			hands->idRight = MAX_VALUE;
		}
	}
    MechanicComponent* mech = m_compManager->GComponent<MechanicComponent>(m_playerId);
    if (mech != nullptr)
    {
					mech->camMode = m_camMode;
    }
}