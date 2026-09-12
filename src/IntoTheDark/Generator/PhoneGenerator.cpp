#include "pch.h"
#include "PhoneGenerator.h"

#include "Mesh.h"
#include "Geometry.h"
#include "GeometryFactory.h"

#include "Component/TransformComponent.h"
#include "Component/MeshComponent.h"

#include "Gameplay Component/PhoneComponent.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "IRenderer.h"

void PhoneGenerator::InitResource()
{
	m_gameManager = GameManager::GInstance();
	m_comp = m_gameManager->GComponentManager();
	Geometry geo = GeometryFactory::LoadGeometry("../../res/Obj/Phone.obj")[0];
	m_phoneMesh = new Mesh;
	m_gameManager->GRenderEngine()->InitMesh(*m_phoneMesh, geo);
}

uint32 PhoneGenerator::BuildPhone()
{
	if (m_phoneMesh == nullptr)
		return 0;

	uint32 phoneId = m_gameManager->AddNewEntity();

	MeshComponent* mesh = m_comp->AddComponent<MeshComponent>(phoneId);
	mesh->mesh = m_phoneMesh;
	mesh->texture = nullptr;
	mesh->visible = false;
	m_comp->AddComponent<TransformComponent>(phoneId);
	m_comp->AddComponent<PhoneComponent>(phoneId);

	return phoneId;
}

void PhoneGenerator::DeployPhone(uint32 _id,Vector3f _pos,Quaternion _quat)
{
	TransformComponent* transform = m_comp->GComponent<TransformComponent>(_id);
	transform->localTransform.position = _pos;
	transform->localTransform.SQuat(_quat);

	MeshComponent* mesh = m_comp->GComponent<MeshComponent>(_id);
	mesh->visible = true;
}



