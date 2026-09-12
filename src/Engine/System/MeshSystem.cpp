#include "pch.h"
#include "MeshSystem.h"

#include "Manager/GameManager.h"
#include "IRenderer.h"

#include "Component/TransformComponent.h"
#include "Component/MeshComponent.h"
#include "Manager/ComponentManager.h"
#include "Transform.h"
#include "Camera.h"
#include "Mesh.h"	

MeshSystem::MeshSystem()
{
	m_hashCode = typeid(MeshComponent).hash_code();
}
void MeshSystem::Init(GameManager* _gameManager)
{
	m_componentManager = _gameManager->GComponentManager();
	m_renderer = _gameManager->GRenderEngine();
}
void MeshSystem::Update(GameManager* _gameManager)
{
	DirectX::BoundingFrustum camFrustum;
	Camera* camera = m_renderer->GCamera();

	DirectX::XMMATRIX proj = DirectX::XMMatrixPerspectiveFovLH(
		camera->fov,
		m_renderer->GCAspectRatio(),
		camera->nearPlane,
		camera->farPlane
	);

	DirectX::BoundingFrustum::CreateFromMatrix(camFrustum, proj);

	Matrix view = m_renderer->BuildViewMatrix();
	Matrix invView = DirectX::XMMatrixInverse(nullptr, view);
	camFrustum.Transform(camFrustum, invView);

	struct VisibleItem
	{
		MeshComponent* mesh;
		Matrix world;
	};

	Vector<VisibleItem> visible;
	visible.reserve(m_entities.size());

	for (uint32 entityId : m_entities)
	{
		TransformComponent*  transformComponent = m_componentManager->GComponent<TransformComponent>(entityId);
		if (transformComponent == nullptr)	continue;

		MeshComponent* meshComponent = m_componentManager->GComponent<MeshComponent>(entityId);
		if (meshComponent == nullptr) continue;
		String name = meshComponent->mesh->name;
		if (!meshComponent->mesh->set()) continue;
		if (!meshComponent->visible) continue;
		DirectX::BoundingBox meshBounds = *meshComponent->mesh->GBounds();
		meshBounds.Center = transformComponent->BuildworldTransfrom().position + meshComponent->mesh->GCCenterOffset();

		if (camFrustum.Intersects(meshBounds))
		{
			visible.push_back({ meshComponent, transformComponent->BuildWorldMatrix() });
		}
	}

	m_renderer->BeginDraw();

	for (auto& item : visible)
	{
		m_renderer->DrawShadow(item.mesh->mesh, item.world);
	}

	for (auto& item : visible)
	{
		Texture* texture = item.mesh->texture;
		if (texture == nullptr && item.mesh->mesh != nullptr)
		{
			texture = item.mesh->mesh->GDefaultTexture();
		}

		m_renderer->Draw(item.mesh->mesh, texture, item.world);
	}
}
