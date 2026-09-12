#include "pch.h"
#include "MechanicSystem.h"
#include "Gameplay Component/MechanicComponent.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Manager/InputManager.h"

#include "Audio/AudioManager.h"

#include "IRenderer.h"

#include "Texture.h"
#include "Component/UITransformComponent.h"
#include "Component/UIImageComponent.h"
#include "Component/TransformComponent.h"
#include "Component/MeshComponent.h"
#include "Component/LightComponent.h"

#include "ComponentPool.h"
#include "Gameplay Component/EndComponent.h"

#include "Cbuffers.h"

#include "Geometry.h"
#include "GeometryFactory.h"
#include "Mesh.h"
#include "Core/Utils.h"

MechanicSystem::MechanicSystem()
{
	m_hashCode = typeid(MechanicComponent).hash_code();

}

void MechanicSystem::Init(GameManager* _gameManager)
{
	m_compManager = _gameManager->GComponentManager();
	m_input = InputManager::GInstance();

	Mesh* meshPhone = new Mesh;
	Geometry geo = GeometryFactory::LoadGeometry("../../res/Obj/Phone.obj")[0];
	_gameManager->GRenderEngine()->InitMesh(*meshPhone, geo);

	Mesh* meshCam = new Mesh;
	geo = GeometryFactory::LoadGeometry("../../res/Obj/Camera.obj")[0];
	_gameManager->GRenderEngine()->InitMesh(*meshCam, geo);

	Mesh* meshBattery = new Mesh;
	geo = GeometryFactory::LoadGeometry("../../res/Obj/Battery.obj")[0];
	_gameManager->GRenderEngine()->InitMesh(*meshBattery, geo);

	Mesh* meshLeftHand = new Mesh;
	geo = GeometryFactory::LoadGeometry("../../res/Obj/Left_hand.obj")[0];
	_gameManager->GRenderEngine()->InitMesh(*meshLeftHand, geo);

	Mesh* meshRightHand = new Mesh;
	geo = GeometryFactory::LoadGeometry("../../res/Obj/Right_hand.obj")[0];
	_gameManager->GRenderEngine()->InitMesh(*meshRightHand, geo);

	//Talkie
	//Hand

	Texture* texPhone = new Texture;
	texPhone = _gameManager->GRenderEngine()->LoadTexture(L"../../res/Obj/PhoneTexture.png");

	Texture* texCam = new Texture;
	texCam = _gameManager->GRenderEngine()->LoadTexture(L"../../res/Obj/cam.dds");

	Texture* texBattery = new Texture;
	texBattery = _gameManager->GRenderEngine()->LoadTexture(L"../../res/Obj/Texturebattery.png");
	
	//Talkie
	//Hand

	m_leftPhone = _gameManager->AddNewEntity();
	TransformComponent* phoneLeftTransform = m_compManager->AddComponent<TransformComponent>(m_leftPhone);
	MeshComponent* meshCompLeft =  m_compManager->AddComponent<MeshComponent>(m_leftPhone);
	meshCompLeft->mesh = meshPhone;
	meshCompLeft->texture = texPhone;
	meshCompLeft->visible = false;

	m_rightPhone = _gameManager->AddNewEntity();
	TransformComponent* phoneRightTransform = m_compManager->AddComponent<TransformComponent>(m_rightPhone);
	MeshComponent* meshCompRight =  m_compManager->AddComponent<MeshComponent>(m_rightPhone);
	meshCompRight->mesh = meshPhone;
	meshCompRight->texture = texPhone;
	meshCompRight->visible = false;

	m_leftCam = _gameManager->AddNewEntity();
	m_compManager->AddComponent<TransformComponent>(m_leftCam)->localTransform.SScale(0.1f, 0.1f, 0.1f);
	meshCompLeft = m_compManager->AddComponent<MeshComponent>(m_leftCam);
	meshCompLeft->mesh = meshCam;
	meshCompLeft->texture = texCam;
	meshCompLeft->visible = false;

	m_rightCam = _gameManager->AddNewEntity();
	m_compManager->AddComponent<TransformComponent>(m_rightCam)->localTransform.SScale(0.1f, 0.1f, 0.1f);
	meshCompRight = m_compManager->AddComponent<MeshComponent>(m_rightCam);
	meshCompRight->mesh = meshCam;
	meshCompRight->texture = texCam;
	meshCompRight->visible = false;

	m_leftBattery = _gameManager->AddNewEntity();
	m_compManager->AddComponent<TransformComponent>(m_leftBattery)->localTransform.SScale(0.1f, 0.1f, 0.1f);
	meshCompLeft = m_compManager->AddComponent<MeshComponent>(m_leftBattery);
	meshCompLeft->mesh = meshBattery;
	meshCompLeft->texture = texBattery;
	meshCompLeft->visible = false;

	m_rightBattery = _gameManager->AddNewEntity();
	m_compManager->AddComponent<TransformComponent>(m_rightBattery)->localTransform.SScale(0.1f, 0.1f, 0.1f);
	meshCompRight = m_compManager->AddComponent<MeshComponent>(m_rightBattery);
	meshCompRight->mesh = meshBattery;
	meshCompRight->texture = texBattery;
	meshCompRight->visible = false;

	m_leftHand = _gameManager->AddNewEntity();
	m_compManager->AddComponent<TransformComponent>(m_leftHand);
	meshCompLeft = m_compManager->AddComponent<MeshComponent>(m_leftHand);
	meshCompLeft->mesh = meshLeftHand;
	meshCompLeft->texture = nullptr;
	meshCompLeft->visible = false;

	m_rightHand = _gameManager->AddNewEntity();
	m_compManager->AddComponent<TransformComponent>(m_rightHand);
	meshCompRight = m_compManager->AddComponent<MeshComponent>(m_rightHand);
	meshCompRight->mesh = meshRightHand;
	meshCompRight->texture = nullptr;
	meshCompRight->visible = false;

	//init light of phone
	LightComponent* phoneLightRight = m_compManager->AddComponent<LightComponent>(m_rightPhone);
	phoneLightRight->type = LightComponent::LightType::Spot;
	Light* lightRight = new Light();
	lightRight->strength = Vector3f(0, 0, 0);
	lightRight->direction = { 0, 0, 1 };
	lightRight->position = phoneRightTransform->localTransform.position;
	lightRight->falloffStart = 1.0f;
	lightRight->falloffEnd = 15.0f;
	lightRight->spotPower = 32.0f;
	phoneLightRight->LightData = lightRight;

	LightComponent* phoneLightLeft = m_compManager->AddComponent<LightComponent>(m_leftPhone);
	phoneLightLeft->type = LightComponent::LightType::Spot;
	Light* lightLeft = new Light();
	lightLeft->strength = Vector3f(0, 0, 0);
	lightLeft->direction = { 0, 0, 1 };
	lightLeft->position = phoneLeftTransform->localTransform.position;
	lightLeft->falloffStart = 1.0f;
	lightLeft->falloffEnd = 15.0f;
	lightLeft->spotPower = 32.0f;
	phoneLightLeft->LightData = lightLeft;

	//battery left and right
	//Talkie left and right
	//Hand left and right
}

void MechanicSystem::Update(GameManager* _gameManager)
{
	if (_gameManager->GCDeltaTime() == 0.f)	return;

	for (uint32 id : m_entities)
	{
		MechanicComponent* mech = m_compManager->GComponent<MechanicComponent>(id);
		TransformComponent* playertransform = m_compManager->GComponent<TransformComponent>(id);

		MeshComponent* mesh = m_compManager->GComponent<MeshComponent>(m_rightPhone);
		mesh->visible = false;

		mesh = m_compManager->GComponent<MeshComponent>(m_leftPhone);
		mesh->visible = false;

		mesh = m_compManager->GComponent<MeshComponent>(m_rightCam);
		mesh->visible = false;

		mesh = m_compManager->GComponent<MeshComponent>(m_leftCam);
		mesh->visible = false;

		mesh = m_compManager->GComponent<MeshComponent>(m_rightBattery);
		mesh->visible = false;

		mesh = m_compManager->GComponent<MeshComponent>(m_leftBattery);
		mesh->visible = false;

		mesh = m_compManager->GComponent<MeshComponent>(m_rightHand);
		mesh->visible = false;

		mesh = m_compManager->GComponent<MeshComponent>(m_leftHand);
		mesh->visible = false;

		if (mech->camMode)
		{
			mech->lightOnLeft = false;
			mech->lightOnRight = false;			
			continue;
		}

		LightOn(mech, playertransform);

		UpdateLeft(id, mech, playertransform);
		UpdateRight(id, mech, playertransform);
	}
}

void MechanicSystem::UpdateLeft(uint32 _id, MechanicComponent* _mech, TransformComponent* _playerTransform)
{
	Vector3f left;
	left = _playerTransform->localTransform.position;
	left += _playerTransform->localTransform.forward * 1.5f;
	left += _playerTransform->localTransform.right * -0.72f;   // <- inversé + légèrement plus extérieur
	left += _playerTransform->localTransform.up * -0.4f;

	if (_mech->left == _mech->NONE)
	{
		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_leftHand);
		transformComp->localTransform.position = left;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		transformComp->localTransform.AddWorldRotation(PI, 0.0f, 0.0f);

		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_leftHand);
		meshComp->visible = true;
	}
	if (_mech->left == _mech->PHONE)
	{
		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_leftPhone);
		transformComp->localTransform.position = left;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_leftPhone);
		meshComp->visible = true;
	}
	if (_mech->left == _mech->CAMERA)
	{
		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_leftCam);
		transformComp->localTransform.position = left;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_leftCam);
		meshComp->visible = true;
	}
	if (_mech->left == _mech->BATTERY)
	{
		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_leftBattery);
		transformComp->localTransform.position = left;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_leftBattery);
		meshComp->visible = true;
	}
}

void MechanicSystem::UpdateRight(uint32 _id, MechanicComponent* _mech, TransformComponent* _playerTransform)
{
	Vector3f right;
	right = _playerTransform->localTransform.position;
	right += _playerTransform->localTransform.forward * 1.5f;
	right += _playerTransform->localTransform.right * 0.72f; // <- inversé + légèrement plus extérieur
	right += _playerTransform->localTransform.up * -0.4f;

	if (_mech->right == _mech->NONE)
	{

		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_rightHand);
		transformComp->localTransform.position = right;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		transformComp->localTransform.AddWorldRotation(PI, 0.0f, 0.0f);

		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_rightHand);
		meshComp->visible = true;
	}
	if (_mech->right == _mech->PHONE)
	{	
		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_rightPhone);
		transformComp->localTransform.position = right;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_rightPhone);
		meshComp->visible = true;
	}
	if (_mech->right == _mech->CAMERA)
	{
		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_rightCam);
		transformComp->localTransform.position = right;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_rightCam);
		meshComp->visible = true;
	}
	if (_mech->right == _mech->BATTERY)
	{
		TransformComponent* transformComp = m_compManager->GComponent<TransformComponent>(m_rightBattery);
		transformComp->localTransform.position = right;
		transformComp->localTransform.SQuat(_playerTransform->localTransform.quaternion);
		MeshComponent* meshComp = m_compManager->GComponent<MeshComponent>(m_rightBattery);
		meshComp->visible = true;
	}
}

void MechanicSystem::LightOn(MechanicComponent* _mech, TransformComponent* _playerTransform)
{
	TransformComponent* phoneLeftTransform = m_compManager->GComponent<TransformComponent>(m_leftPhone);
	TransformComponent* phoneRightTransform = m_compManager->GComponent<TransformComponent>(m_rightPhone);

	LightComponent* lightLeft = m_compManager->GComponent<LightComponent>(m_leftPhone);
	LightComponent* lightRight = m_compManager->GComponent<LightComponent>(m_rightPhone);

	if (lightLeft && lightLeft->LightData)
	{
		if (_mech->lightOnLeft)
		{
			lightLeft->LightData->strength = Vector3f(2.0f, 1.8f, 1.4f);
			lightLeft->LightData->direction = Normalize(_playerTransform->localTransform.forward);
			lightLeft->LightData->position = phoneLeftTransform->localTransform.position;
			lightLeft->LightData->falloffStart = 0.5f;
			lightLeft->LightData->falloffEnd = 20.0f;
			lightLeft->LightData->spotPower = 8.0f;
		}		
		else
		{
			lightLeft->LightData->strength = Vector3f(0, 0, 0);
		}
	}

	if (lightRight && lightRight->LightData)
	{
		if (_mech->lightOnRight)
		{
			lightRight->LightData->strength = Vector3f(2.0f, 1.8f, 1.4f);
			lightRight->LightData->direction = Normalize(_playerTransform->localTransform.forward);
			lightRight->LightData->position = phoneRightTransform->localTransform.position;
			lightRight->LightData->falloffStart = 0.5f;
			lightRight->LightData->falloffEnd = 20.0f;
			lightRight->LightData->spotPower = 8.0f;
		}
		
		else
		{
			lightRight->LightData->strength = Vector3f(0, 0, 0);
		}
	}
}
