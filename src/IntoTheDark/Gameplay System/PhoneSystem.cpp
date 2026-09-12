#include "pch.h"
#include "PhoneSystem.h"

#include "Gameplay Component/GhostStatusComponent.h"
#include "Gameplay Component/PhoneTorchComponent.h"
#include "Gameplay Component/EndComponent.h"     

#include "Component/ColliderComponent.h"
#include "Gameplay Component/PhoneComponent.h"
#include "Generator/PhoneGenerator.h"
#include "Gameplay System/GhostMovemmentSystem.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Manager/InputManager.h"

#include "ComponentPool.h"                       
#include "IRenderer.h"

#include "Gameplay Component/MechanicComponent.h"
#include "Gameplay Component/KeyBindComponent.h"

#include "Component/TransformComponent.h"
#include "Component/MeshComponent.h"
#include "Component/TextComponent.h"
#include "Component/UITransformComponent.h"
#include "Component/CameraComponent.h"
#include "Render/Camera.h"
#include "Font.h"
#include "Mesh.h"
#include "Audio/AudioManager.h"
#include "Audio/Sound.h"	

PhoneSystem::PhoneSystem(uint32 _id, uint32 _ghost)
{
	m_hashCode = typeid(PhoneComponent).hash_code();
	m_playerId = _id;
	m_ghostId = _ghost;
}

void PhoneSystem::Init(GameManager* _gameManager)
{
	m_phoneGen = new PhoneGenerator;
	m_phoneGen->InitResource();
	m_comp = _gameManager->GComponentManager();
	m_input = InputManager::GInstance();

	m_phonesId.push_back(m_phoneGen->BuildPhone());
	m_phonesId.push_back(m_phoneGen->BuildPhone());

	m_deployed.push_back(false);
	m_deployed.push_back(false);

	m_held.push_back(false);
	m_held.push_back(false);


	Font* arial = new Font;

	uint32 textId = _gameManager->AddNewEntity();
	UITransformComponent* uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(textId);
	uiTransform->anchorMin = { 0.1f,0.1f };
	uiTransform->anchorMax = { 0.1f,0.1f };
	uiTransform->anchoredPosition = { -120,580 };
	m_left = _gameManager->GComponentManager()->AddComponent<TextComponent>(textId);
	m_left->pathTexture = new WString(L"../../res/Render/arial.dds");
	arial->LoadFontData(m_left, L"../../res/Render/arial.fnt");

	textId = _gameManager->AddNewEntity();
	uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(textId);
	uiTransform->anchorMin = { 0.1f,0.1f };
	uiTransform->anchorMax = { 0.1f,0.1f };
	uiTransform->anchoredPosition = { 1500,580 };
	m_right = _gameManager->GComponentManager()->AddComponent<TextComponent>(textId);
	m_right->pathTexture = new WString(L"../../res/Render/arial.dds");
	arial->LoadFontData(m_right, L"../../res/Render/arial.fnt");

	m_ringtone = new Sound;
	m_ringtone->volume = 0.1f;
	m_ringtone->path = "../../res/Sound/ring.mp3";

	_gameManager->GAudioManager()->LoadAudio(m_ringtone);
	_gameManager->GAudioManager()->Loop(&m_ringtone->sound);
}

void PhoneSystem::Update(GameManager* _gameManager)
{
	ComponentPool<EndComponent>* endPool = m_comp->GPool<EndComponent>();
	EndComponent* endState = nullptr;
	if (endPool)
	{
		Vector<uint32> endEntities = endPool->GEntityIds();
		if (endEntities.size() > 0)
		{
			endState = endPool->GComponent(endEntities[0]);
		}
	}
	bool resetphone = false;
	for (uint32 id : endPool->GEntityIds() )
	{
		EndComponent* end = endPool->GComponent(id);
		resetphone = end->resetPhone;
		end->resetPhone = false;
	}
	if (resetphone)
	{
		for (uint32 id : m_phonesId)
		{
			PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(id);
			phone->batteryLvl = 100;
			m_deployed[0] = false;
			m_deployed[1] = false;
			m_held[0] = false;
			m_held[1] = false;
			MechanicComponent* mech = m_comp->GComponent<MechanicComponent>(m_playerId);
			mech->idLeft = m_phonesId[0];
			mech->left = mech->PHONE;
			mech->idRight = MAX_VALUE;
			mech->right = mech->NONE;
		}
	}

	if (_gameManager->GCDeltaTime() == 0.f || endState == nullptr || endState->ending != INPLAY)
	{
		m_left->text = L"";
		m_right->text = L"";

		if (playing)
		{
			playing = false;
			_gameManager->GAudioManager()->Pause(&m_ringtone->sound);
		}
		return;
	}

	MechanicComponent* mech = m_comp->GComponent<MechanicComponent>(m_playerId);
	mech->lightOnLeft = false;
	mech->lightOnRight = false;
	if (m_input->IsKeyPressed(VK_LBUTTON) && !mech->camMode)
	{

		if (mech->left == mech->PHONE)
		{
			PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(mech->idLeft);
			phone->hit = false;
			if (phone->batteryLvl >= 22)
			{
				phone->hit = true;
				GhostMovemmentSystem::StunGhost(m_ghostId, 2.f);
				mech->lightOnLeft = true;

				DirectX::BoundingFrustum camFrustum;
				Camera* camera = _gameManager->GRenderEngine()->GCamera();

				DirectX::XMMATRIX proj = DirectX::XMMatrixPerspectiveFovLH(
					camera->fov,
					_gameManager->GRenderEngine()->GCAspectRatio(),
					camera->nearPlane,
					4
				);

				DirectX::BoundingFrustum::CreateFromMatrix(camFrustum, proj);

				Matrix view = _gameManager->GRenderEngine()->BuildViewMatrix();
				Matrix invView = DirectX::XMMatrixInverse(nullptr, view);
				camFrustum.Transform(camFrustum, invView);

				MeshComponent* mesh = m_comp->GComponent<MeshComponent>(m_ghostId);
				DirectX::BoundingBox* box = mesh->mesh->GBounds();
				TransformComponent* transformComponent = m_comp->GComponent<TransformComponent>(m_ghostId);
				box->Center = transformComponent->BuildworldTransfrom().position + mesh->mesh->GCCenterOffset();

				if (camFrustum.Intersects(*box))
				{
					phone->hit = true;
				}

				phone->batteryLvl -= 22;
			}
		}
			
		else if (mech->left == mech->NONE)
		{
			int index = -1 ;
			Vector3f closest = { -1,-1,-1 };
			for (int i = 0; i < m_phonesId.size(); i++)
			{
				if (!m_deployed[i])
					continue;

				TransformComponent* transform = m_comp->GComponent<TransformComponent>(m_phonesId[i]);
				TransformComponent* playerTransform = m_comp->GComponent<TransformComponent>(m_playerId);
				Vector3f dist = (transform->localTransform.position - playerTransform->localTransform.position);
				dist.x = std::abs(dist.x);
				dist.y = std::abs(dist.y);
				dist.z = std::abs(dist.z);

				if (dist < 1)
				{
					if (closest.x == -1)
					{
						index = i;
						closest = dist;
					}
					else
					{
						if (closest > dist)
						{
							index = i;
							closest = dist;
						}
					}
				}
			}
			if (index != -1)
			{
				m_comp->GComponent<MeshComponent>(m_phonesId[index])->visible = false;
				m_deployed[index] = false;
				mech->left = mech->PHONE;
				mech->idLeft = m_phonesId[index];
			}
		}
	}

	if (m_input->IsKeyPressed(VK_RBUTTON) && !mech->camMode)
	{

		if (mech->right == mech->PHONE)
		{
			PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(mech->idRight);
			phone->hit = false;
			if (phone->batteryLvl >= 22)
			{
				phone->hit = true;
				GhostMovemmentSystem::StunGhost(m_ghostId, 2.f);

				mech->lightOnRight = true;

				DirectX::BoundingFrustum camFrustum;
				Camera* camera = _gameManager->GRenderEngine()->GCamera();

				DirectX::XMMATRIX proj = DirectX::XMMatrixPerspectiveFovLH(
					camera->fov,
					_gameManager->GRenderEngine()->GCAspectRatio(),
					camera->nearPlane,
					4
				);

				DirectX::BoundingFrustum::CreateFromMatrix(camFrustum, proj);

				Matrix view = _gameManager->GRenderEngine()->BuildViewMatrix();
				Matrix invView = DirectX::XMMatrixInverse(nullptr, view);
				camFrustum.Transform(camFrustum, invView);

				MeshComponent* mesh = m_comp->GComponent<MeshComponent>(m_ghostId);
				DirectX::BoundingBox* box = mesh->mesh->GBounds();
				TransformComponent* transformComponent = m_comp->GComponent<TransformComponent>(m_ghostId);
				box->Center = transformComponent->BuildworldTransfrom().position + mesh->mesh->GCCenterOffset();

				if (camFrustum.Intersects(*box))
				{
					phone->hit = true;
				}

				phone->batteryLvl -= 22;
			}
		}
		else if (mech->right == mech->NONE)
		{
			int index = -1;
			Vector3f closest = { -1,-1,-1 };
			for (int i = 0; i < m_phonesId.size(); i++)
			{
				if (!m_deployed[i])
					continue;

				TransformComponent* transform = m_comp->GComponent<TransformComponent>(m_phonesId[i]);
				TransformComponent* playerTransform = m_comp->GComponent<TransformComponent>(m_playerId);
				Vector3f dist = (transform->localTransform.position - playerTransform->localTransform.position);
				dist.x = std::abs(dist.x);
				dist.y = std::abs(dist.y);
				dist.z = std::abs(dist.z);

				if (dist < 1)
				{
					if (closest.x == -1)
					{
						index = i;
						closest = dist;
					}
					else
					{
						if (closest > dist)
						{
							index = i;
							closest = dist;
						}
					}
				}
			}
			if (index != -1)
			{
				m_comp->GComponent<MeshComponent>(m_phonesId[index])->visible = false;
				m_deployed[index] = false;
				mech->right = mech->PHONE;
				mech->idRight = m_phonesId[index];
			}
		}
	}

	KeyBindComponent* keybind = m_comp->GComponent<KeyBindComponent>(m_playerId);

	if (keybind->Keybinds == keybind->AZERTY)
	{
		if (m_input->IsKeyPressed('A'))
		{
			TransformComponent* transform = m_comp->GComponent<TransformComponent>(m_playerId);
			if (mech->left == mech->PHONE)
			{
				if (m_deployed[0] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[0], transform->localTransform.position + Vector3f(0, -1.8f, 0), transform->localTransform.quaternion);
					mech->left = mech->NONE;
					mech->idLeft = MAX_VALUE;
					m_deployed[0] = true;
				}
				else if (m_deployed[1] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[1], transform->localTransform.position + Vector3f(0, -1.8f, 0), transform->localTransform.quaternion);
					mech->left = mech->NONE;
					mech->idLeft = MAX_VALUE;
					m_deployed[1] = true;
				}

			}
			else if (mech->right == mech->PHONE)
			{
				if (m_deployed[0] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[0], transform->localTransform.position + Vector3f(0, -1.8f, 0), transform->localTransform.quaternion);
					mech->right = mech->NONE;
					m_deployed[0] = true;
				}
				else if (m_deployed[1] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[1], transform->localTransform.position + Vector3f(0, -1.8f, 0), transform->localTransform.quaternion);
					mech->right = mech->NONE;
					m_deployed[1] = true;
				}
			}
			else if (mech->left == mech->NONE)
			{
				uint32 pickup = MAX_VALUE;
				Vector3f closest = { -1,-1,-1 };
			}
		}
	}
	else if (keybind->Keybinds == keybind->QWERTY)
	{
		if (m_input->IsKeyPressed('Q'))
		{
			TransformComponent* transform = m_comp->GComponent<TransformComponent>(m_playerId);
			if (mech->left == mech->PHONE)
			{
				if (m_deployed[0] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[0], transform->localTransform.position + Vector3f(0, -1.2f, 0), transform->localTransform.quaternion);
					mech->left = mech->NONE;
					mech->idLeft = MAX_VALUE;
					m_deployed[0] = true;
				}
				else if (m_deployed[1] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[1], transform->localTransform.position + Vector3f(0, -1.2f, 0), transform->localTransform.quaternion);
					mech->left = mech->NONE;
					mech->idLeft = MAX_VALUE;
					m_deployed[1] = true;
				}

			}
			else if (mech->right == mech->PHONE)
			{
				if (m_deployed[0] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[0], transform->localTransform.position + Vector3f(0, -1.2f, 0), transform->localTransform.quaternion);
					mech->right = mech->NONE;
					m_deployed[0] = true;
				}
				else if (m_deployed[1] != true)
				{
					m_phoneGen->DeployPhone(m_phonesId[1], transform->localTransform.position + Vector3f(0, -1.2f, 0), transform->localTransform.quaternion);
					mech->right = mech->NONE;
					m_deployed[1] = true;
				}
			}
		}
	}

	if (mech->left == mech->PHONE)
	{

		mech->idLeft = m_phonesId[0];

		PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(mech->idLeft);
		if (mech->camMode)
		{
			phone->batteryLvl -= _gameManager->GCDeltaTime() / 2.5f;
		}
		m_left->text = L"" + std::to_wstring((int)phone->batteryLvl) + L"%";
		if (m_input->IsKeyDown('G'))
		{
			if (m_deployed[0])
			{
				PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(m_phonesId[0]);
				phone->ringing = true;
			}
			else if (m_deployed[1])
			{
				PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(m_phonesId[1]);
				phone->ringing = true;
			}
		}
	}
	else
	{
		m_left->text = L"";
	}

	if (mech->right == mech->PHONE)
	{
			mech->idRight = m_phonesId[1];
		PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(mech->idRight);
		if (mech->camMode)
		{
			phone->batteryLvl -= _gameManager->GCDeltaTime() / 2.5f;
		}
		m_right->text = L"" + std::to_wstring((int)phone->batteryLvl) + L"%";

		if (m_input->IsKeyDown('G'))
		{
			if (m_deployed[0])
			{
				PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(m_phonesId[0]);

				if (phone->batteryLvl > 0)
				{
					phone->ringing = true;
					phone->batteryLvl -= _gameManager->GCDeltaTime();
				}
			}
			else if (m_deployed[1])
			{
				PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(m_phonesId[1]);
				if (phone->batteryLvl > 0)
				{
					phone->ringing = true;
					phone->batteryLvl -= _gameManager->GCDeltaTime();
				}
			}
		}
	}
	else
	{
		m_right->text = L"";
	}

	bool active = false;
	for (int i = 0; i < m_phonesId.size(); i++)
	{
		PhoneComponent* phone = m_comp->GComponent<PhoneComponent>(m_phonesId[i]);
		if (phone->ringing)
		{
			if (!playing)
			{
				//faire prendre en compte la position
				m_ringtone->pos = m_comp->GComponent<TransformComponent>(m_phonesId[i])->localTransform.position;
				//_gameManager->GAudioManager()->LoadAudio(m_ringtone);
				_gameManager->GAudioManager()->Play(&m_ringtone->sound);
				playing = true;
			}
			active = true;
			phone->ringing = false;
		}
	}

	if (!active)
	{
		playing = false;
		_gameManager->GAudioManager()->Pause(&m_ringtone->sound);
	}
}
