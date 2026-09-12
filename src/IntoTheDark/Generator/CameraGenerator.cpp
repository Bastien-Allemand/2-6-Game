#include "pch.h"
#include "CameraGenerator.h"
#include "Manager/ComponentManager.h"
#include "Manager/GameManager.h"

#include "Component/CameraComponent.h"
#include "Component/MeshComponent.h"
#include "Component/TransformComponent.h"
#include "Component/ColliderComponent.h"
#include "Gameplay Component/CamComponent.h"

#include "IRenderer.h"

#include "Mesh.h"
#include "Texture.h"
#include "Geometry.h"
#include "GeometryFactory.h"
#include "Core/Utils.h"

CameraGenerator::~CameraGenerator()
{
	delete m_texCam;
	delete m_meshCam;

	m_texCam = nullptr;
	m_meshCam = nullptr;
}

void CameraGenerator::InitResource(GameManager* _gameManager)
{
	m_meshCam = new Mesh;
	Geometry geo = GeometryFactory::LoadGeometry("../../res/Obj/Camera.obj")[0];
	_gameManager->GRenderEngine()->InitMesh(*m_meshCam, geo);
	m_texCam = new Texture;
	m_texCam = _gameManager->GRenderEngine()->LoadTexture(L"../../res/Obj/cam.dds");

	m_gameManager = _gameManager;

}

uint32 CameraGenerator::BuildCamera()
{
	m_camsId.push_back(m_gameManager->AddNewEntity());
	ComponentManager* compManager = m_gameManager->GComponentManager();

	TransformComponent* transform = compManager->AddComponent<TransformComponent>(m_camsId.back());
	transform->localTransform.SScale(0.1f, 0.1f, 0.1f);

	MeshComponent* mesh = compManager->AddComponent<MeshComponent>(m_camsId.back());
	mesh->mesh = m_meshCam;
	mesh->texture = m_texCam;
	mesh->visible = false;
	mesh->invisibleMesh = false; // <- important

	CamComponent* cam = compManager->AddComponent<CamComponent>(m_camsId.back());
	cam->isDeployed = false;
	cam->isActive = true;

	return m_camsId.back();
}

void CameraGenerator::DeployCamera(Vector3f _pos, Quaternion _orientation, uint32 _id)
{
	ComponentManager* compManager = m_gameManager->GComponentManager();

	CamComponent* cam = compManager->GComponent<CamComponent>(_id);
	if (cam == nullptr)
		return;

	MeshComponent* mesh = compManager->GComponent<MeshComponent>(_id);
	if (mesh == nullptr)
		return;

	mesh->visible = true;
	mesh->invisibleMesh = false;

	TransformComponent* transform = compManager->GComponent<TransformComponent>(_id);
	if (transform == nullptr)
		return;

	transform->localTransform.SPosition(_pos.x, _pos.y, _pos.z);

	float yaw = atan2(2.0f * (_orientation.w * _orientation.y + _orientation.x * _orientation.z),
		1.0f - 2.0f * (_orientation.y * _orientation.y + _orientation.x * _orientation.x));
	transform->localTransform.SYPR(yaw, 0, 0);

	ColliderComponent* collider = compManager->AddComponent<ColliderComponent>(_id);
	collider->colliderType = collider->BOX;
	collider->boundBox = new DirectX::BoundingBox;
	collider->boundBox->Extents = m_meshCam->GBounds()->Extents;
	collider->boundBox->Center = m_meshCam->GBounds()->Center;
	
	compManager->AddComponent<CameraComponent>(_id);

	cam->isDeployed = true;
}
