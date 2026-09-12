#include "pch.h"
#include "App.h"

#include "Manager/GameManager.h"
#include "Manager/ComponentManager.h"
#include "Manager/SystemManager.h"

#include "IRenderer.h"

#include "Inputs.h"

#include "Component/CameraComponent.h"
#include "Component/TransformComponent.h"
#include "Component/InputComponent.h"
#include "Component/ColliderComponent.h"
#include "Component/PhysicComponent.h"

#include "Component/ParticleComponent.h"
#include "Component/ParticleEmitterComponent.h"

#include "Component/LightComponent.h"
#include "Cbuffers.h"

#include "ProjectilSystem.h"

#include "MovementSystem.h"
#include "MovementComponent.h"

#include "Font.h"
#include "Component/UITransformComponent.h"
#include "Component/UIImageComponent.h"
#include "Component/TextComponent.h"

#include "Component/PostProcessComponent.h"

#include "Mesh.h"
#include "Geometry.h"
#include "GeometryFactory.h"
#include "Component/MeshComponent.h"

// --- Ajout torche ---
#include "TorchComponent.h"
#include "TorchSystem.h"

#include "CamSwapSystem.h"

#include "PostProcessSettingsSystem.h"
#include "PostProcessSettingsComponent.h"
#include "AudioManager.h"
#include "Sound.h"

#include "Manager/ResourceManager.h"

#include "Core/Utils.h"

#include "Component/PathfindingMapComponent.h"
#include "Component/PathfindingEntityMovementComponent.h"
#include "MonsterMovemmentSystem.h"

void App::Initialize(GameManager* _gameManager)
{
	SystemManager* systemManager = _gameManager->GSystemManager();
	CamSwapSystem* camSwapSystem = new CamSwapSystem();
	systemManager->AddSystem(new MovementSystem());
	systemManager->AddSystem(camSwapSystem);
	systemManager->AddSystem(new ProjectilSystem());
	systemManager->AddSystem(new TorchSystem());
	systemManager->AddSystem(new PostProcessSettingsSystem());
	systemManager->AddSystem(new MonsterMovemmentSystem());
	//init meshs and texture
	Geometry m_geometry2;
	
	m_geometry2 = GeometryFactory::BuildPlane(20, 20);
	m_mesh2 = new Mesh();
	_gameManager->GRenderEngine()->InitMesh(*m_mesh2, m_geometry2);

	Geometry m_geometry;
	m_geometry = GeometryFactory::BuildBox(1, 1, 1);
	m_mesh = new Mesh();
	_gameManager->GRenderEngine()->InitMesh(*m_mesh, m_geometry);

	Geometry m_geometry3;
	m_geometry3 = GeometryFactory::BuildSphere(16, 16,1);
	m_mesh3 = new Mesh();
	_gameManager->GRenderEngine()->InitMesh(*m_mesh3, m_geometry3);

	Geometry m_geometry4;
	m_geometry4 = GeometryFactory::BuildCylinder(16, 1);
	m_mesh4 = new Mesh();
	_gameManager->GRenderEngine()->InitMesh(*m_mesh4, m_geometry4);

	String path = ResourceManager::GetPath("Render/Test.dds");
	WString Wpath = CTWStr(path.c_str());
	m_texture = _gameManager->GRenderEngine()->LoadTexture(Wpath);
	//m_texture = _gameManager->GRenderEngine()->LoadTexture(L"../../res/Render/Test.dds");
	//camera 
	uint32 Cameraid = _gameManager->AddNewEntity();
	camSwapSystem->playerid = Cameraid;
	TransformComponent* transform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(Cameraid);
	transform->localTransform.position = Vector3f(0.0f, -4.0f, -18.0f);
	CameraComponent* camera = _gameManager->GComponentManager()->AddComponent<CameraComponent>(Cameraid);
	camera->swapTothisCamera = true;
 _gameManager->GRenderEngine()->SCameraTransform(&transform->localTransform);
	_gameManager->GRenderEngine()->SCamera(camera->camera);
	MovementComponent* movement = _gameManager->GComponentManager()->AddComponent<MovementComponent>(Cameraid);
	movement->isActive = true;
	movement->lockCursor = true;
	DirectX::BoundingBox playerHitbox;
	playerHitbox.Center = { 0,0,0 };
	playerHitbox.Extents = { 0.5f,1,0.5f };
	IInputComponent* input = _gameManager->GComponentManager()->AddComponent<IInputComponent>(Cameraid);
	{
		input->actions.push_back(MoveLeft);
		input->actions.push_back(MoveRight);
		input->actions.push_back(MoveFoward);
		input->actions.push_back(MoveBackward);
		input->actions.push_back(MoveUp);
		input->actions.push_back(MoveDown);
		input->actions.push_back(TurnLeft);
		input->actions.push_back(TurnRight);
		input->actions.push_back(TurnUp);
		input->actions.push_back(TurnDown);
		input->actions.push_back(SlowDown);
		input->actions.push_back(Mouselock);
		input->actions.push_back(SpeedUp);
		input->actions.push_back(SpawnProjectil);
		input->actions.push_back(PickupTorch);       // index 14
		input->actions.push_back(ToggleTorchLight);  // index 15
		input->actions.push_back(PlaceTorch);        // index 16

		input->conditions.push_back({ Condition::DOWN, 'W', 2 });
		input->conditions.push_back({ Condition::DOWN, 'Z', 2 });
		input->conditions.push_back({ Condition::DOWN, 'A', 0 });
		input->conditions.push_back({ Condition::DOWN, 'Q', 0 });
		input->conditions.push_back({ Condition::DOWN, 'S', 3 });
		input->conditions.push_back({ Condition::DOWN, 'D', 1 });
		input->conditions.push_back({ Condition::DOWN, VK_SPACE, 4 });
		input->conditions.push_back({ Condition::DOWN, VK_CONTROL, 5 });
		input->conditions.push_back({ Condition::DOWN, VK_LEFT, 6 });
		input->conditions.push_back({ Condition::DOWN, VK_RIGHT, 7 });
		input->conditions.push_back({ Condition::DOWN, VK_UP, 8 });
		input->conditions.push_back({ Condition::DOWN, VK_DOWN, 9 });
		input->conditions.push_back({ Condition::DOWN, 'P', 10 });
		input->conditions.push_back({ Condition::PRESSED, VK_ESCAPE, 11 });
		input->conditions.push_back({ Condition::DOWN, 'O', 12 });
		input->conditions.push_back({ Condition::PRESSED, VK_LBUTTON,13 });
		input->conditions.push_back({ Condition::PRESSED, 'E', 14 });
		input->conditions.push_back({ Condition::PRESSED, VK_RBUTTON, 15 });
		input->conditions.push_back({ Condition::PRESSED, 'G', 16 });  // Poser la torche
	}

	LightComponent* ambient = _gameManager->GComponentManager()->AddComponent<LightComponent>(Cameraid);
	ambient->type = LightComponent::LightType::Ambient;
	m_light = new Light();
	m_light->direction = { 0,1,0 };
	m_light->strength = Vector3f(0.5f, 0.5f, 0.5f);
	ambient->LightData = m_light;

	uint32 dirLightId = _gameManager->AddNewEntity();
	LightComponent* dirLightComp = _gameManager->GComponentManager()->AddComponent<LightComponent>(dirLightId);
	dirLightComp->type = LightComponent::LightType::Directional;
	m_light2 = new Light();
	m_light2->strength = Vector3f(0.45f, 0.45f, 0.55f);
	m_light2->direction = Vector3f(-0.3f, -1.0f, 0.2f);
	m_light2->falloffStart = 0.0f;
	m_light2->falloffEnd = 0.0f;
	m_light2->spotPower = 1.0f;
	dirLightComp->LightData = m_light2;

	uint32 pointLightId = _gameManager->AddNewEntity();
	TransformComponent* pointLightTransform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(pointLightId);
	pointLightTransform->localTransform.position = Vector3f(0.0f, -7.0f, 0.0f);

	LightComponent* pointLightComp = _gameManager->GComponentManager()->AddComponent<LightComponent>(pointLightId);
	pointLightComp->type = LightComponent::LightType::Point;
	m_light3 = new Light();
	m_light3->strength = Vector3f(1.6f, 0.35f, 0.35f);
	m_light3->position = pointLightTransform->localTransform.position;
	m_light3->falloffStart = 1.0f;
	m_light3->falloffEnd = 12.0f;
	m_light3->spotPower = 1.0f;
	pointLightComp->LightData = m_light3;

	//ground entity
	uint32 id = _gameManager->AddNewEntity();
	TransformComponent* transform2 = _gameManager->GComponentManager()->AddComponent<TransformComponent>(id);
	transform2->localTransform.position = Vector3f(0, -10, 0);
	transform2->localTransform.SYPR(0, 0, 0);
	MeshComponent* mesh = _gameManager->GComponentManager()->AddComponent<MeshComponent>(id);
	mesh->mesh = m_mesh2;
	mesh->texture = m_texture;

	ColliderComponent* collider = _gameManager->GComponentManager()->AddComponent<ColliderComponent>(id);

	DirectX::BoundingBox box;
	box.Center = { 0,0,0 };
	box.Extents = { 5,0.5f,5 };

	collider->boundBox = new DirectX::BoundingBox(box);
	collider->isTrigger = true;
	collider->colliderType = ColliderComponent::BOX;

	//cube entity
	id = _gameManager->AddNewEntity();

	transform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(id);
	transform->localTransform.position = Vector3f(0, -5, 0);
	transform->localTransform.SYPR(0, 0, 0);

	mesh = _gameManager->GComponentManager()->AddComponent<MeshComponent>(id);
	mesh->mesh = m_mesh;
	mesh->texture = m_texture;

	collider = _gameManager->GComponentManager()->AddComponent<ColliderComponent>(id);

	box.Center = { 0,0,0 };
	box.Extents = { 0.5f,0.5f,0.5f };

	collider->boundBox = new DirectX::BoundingBox(box);
	collider->isTrigger = true;
	collider->colliderType = ColliderComponent::BOX;

	PhysicComponent* physic = _gameManager->GComponentManager()->AddComponent<PhysicComponent>(id);
	physic->mainForce = { 0, -1.0f, 0 };
	physic->isKinetic = true;

	//sphere entity
	id = _gameManager->AddNewEntity();
	transform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(id);
	transform->localTransform.position = Vector3f(1, 0, 1);
	transform->localTransform.SYPR(0, 0, 0);
	mesh = _gameManager->GComponentManager()->AddComponent<MeshComponent>(id);
	mesh->mesh = m_mesh3;
	mesh->texture = m_texture;

	collider = _gameManager->GComponentManager()->AddComponent<ColliderComponent>(id);

	DirectX::BoundingSphere sphere;
	sphere.Center = { 0,0,0 };
	sphere.Radius = 1.f;

	collider->boundSphere = new DirectX::BoundingSphere(sphere);
	collider->isTrigger = true;
	collider->colliderType = ColliderComponent::SPHERE;

	physic = _gameManager->GComponentManager()->AddComponent<PhysicComponent>(id);
	physic->mainForce = { 0, -1.0f, 0 };
	physic->isKinetic = true;

	//cylinder entity
	id = _gameManager->AddNewEntity();
	transform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(id);
	transform->localTransform.position = Vector3f(-1, 0, -1);
	transform->localTransform.SYPR(0, 0, 0);
	mesh = _gameManager->GComponentManager()->AddComponent<MeshComponent>(id);
	mesh->mesh = m_mesh4;
	mesh->texture = m_texture;

	collider = _gameManager->GComponentManager()->AddComponent<ColliderComponent>(id);

	box.Center = { 0,0,0 };
	box.Extents = { 0.5f,0.5f,0.5f };

	collider->boundBox = new DirectX::BoundingBox(box);
	collider->isTrigger = true;
	collider->colliderType = ColliderComponent::BOX;

	physic = _gameManager->GComponentManager()->AddComponent<PhysicComponent>(id);
	physic->isKinetic = true;

	// === TORCH ENTITY (par terre, ramassable) ===
	uint32 torchId = _gameManager->AddNewEntity();
	TransformComponent* torchTransform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(torchId);
	torchTransform->localTransform.position = Vector3f(3, -9.5f, 2);
	torchTransform->localTransform.scale = { 0.2f, 0.6f, 0.2f };
	torchTransform->localTransform.SYPR(0, 0, 0);

	MeshComponent* torchMesh = _gameManager->GComponentManager()->AddComponent<MeshComponent>(torchId);
	torchMesh->mesh = m_mesh4;
	torchMesh->texture = m_texture;

	TorchComponent* torchComp = _gameManager->GComponentManager()->AddComponent<TorchComponent>(torchId);
	torchComp->pickupRange = 3.0f;
	torchComp->placeRange = 5.0f;

	LightComponent* torchLight = _gameManager->GComponentManager()->AddComponent<LightComponent>(torchId);
	torchLight->type = LightComponent::LightType::Spot;
	m_torchLight = new Light();
	m_torchLight->strength = Vector3f(0, 0, 0);
	m_torchLight->direction = { 0, 0, 1 };
	m_torchLight->position = torchTransform->localTransform.position;
	m_torchLight->falloffStart = 1.0f;
	m_torchLight->falloffEnd = 15.0f;
	m_torchLight->spotPower = 32.0f;
	torchLight->LightData = m_torchLight;

	// juste après la création de torchComp
	torchComp->isPickedUp = false;
	torchComp->ownerEntity = Cameraid;
	torchComp->isLightOn = false;

	m_torchLight->strength = Vector3f(8.0f, 7.5f, 6.5f);
	m_torchLight->direction = Vector3f(0.0f, 0.0f, 1.0f);
	m_torchLight->falloffStart = 0.5f;
	m_torchLight->falloffEnd = 25.0f;
	m_torchLight->spotPower = 4.0f;

	// test directionnelle très visible
	m_light2->strength = Vector3f(0.9f, 0.9f, 1.0f);
	m_light2->direction = Vector3f(-0.3f, -1.0f, 0.2f);

	// test point light très proche de la scène
	m_light3->strength = Vector3f(8.0f, 8.0f, 8.0f);
	pointLightTransform->localTransform.position = Vector3f(0.0f, -4.0f, 2.0f);
	m_light3->position = pointLightTransform->localTransform.position;
	m_light3->falloffStart = 0.5f;
	m_light3->falloffEnd = 18.0f;

	/*uint32 testId = _gameManager->GNewEntityId();
	TransformComponent* testTransform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(testId);
	testTransform->localTransform.position = Vector3f(0, 2, 0);

	LightComponent* testLight = _gameManager->GComponentManager()->AddComponent<LightComponent>(testId);
	testLight->type = LightComponent::LightType::Point;
	testLight->LightData = new Light;
	testLight->LightData->strength = { 0.1f,0.1f,0.5 };*/

	//particule entity
	id = _gameManager->AddNewEntity();
	transform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(id);
	ParticleEmitterComponent* emitter = _gameManager->GComponentManager()->AddComponent<ParticleEmitterComponent>(id);
	emitter->spawnRate = 1000.f;
	emitter->maxParticles = 10000;
	emitter->shape = EmitterShape::SPHERE;
	emitter->m_pathTexture = new WString(L"../../res/Render/Particule.dds");
	emitter->shapeRadius = 100.f;
	emitter->maxVelocity = { 2,2,2 };
	emitter->minVelocity = { 1,1,1 };
	emitter->direction = { 0,-1,0 };
	emitter->force = 0.1f;
	ParticleComponent* particule = _gameManager->GComponentManager()->AddComponent<ParticleComponent>(id);
	particule->gpuResource = _gameManager->GRenderEngine()->CreateParticleSystem(emitter->maxParticles);
	particule->isInitialized = true;

	/*Font* arial = new Font;

	uint32 textId = _gameManager->GNewEntityId();
	UITransformComponent* uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(textId);
	TextComponent* text = _gameManager->GComponentManager()->AddComponent<TextComponent>(textId);
	text->pathTexture = new WString(L"../../res/Render/arial.dds");
	arial->LoadFontData(text, L"../../res/Render/arial.fnt");
	text->text = L"Hello World!";*/

	/*Texture* test = _gameManager->GRenderEngine()->LoadTexture(L"../../res/Render/Test.dds");
	uint32 testId = _gameManager->GNewEntityId();
	UITransformComponent* uiTransformTest = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(testId);
	UIImageComponent* image = _gameManager->GComponentManager()->AddComponent<UIImageComponent>(testId);
	image->texture = test;
	uiTransformTest->anchoredPosition = { 100,100 };*/

	// --- Cel-shading (contours) ---
	uint32 celId = _gameManager->AddNewEntity();
	PostProcessComponent* postProcessCelShading = _gameManager->GComponentManager()->AddComponent<PostProcessComponent>(celId);
	postProcessCelShading->isActive = false;
	postProcessCelShading->shaderPath = new WString(L"../../res/Shaders/Cel-shading.hlsl");
	postProcessCelShading->params0 = { 6.f, .2f, 0.5f, 0.5f };
	postProcessCelShading->params1 = { 0.5f, 1.f, 1.f, 0.f };
	postProcessCelShading->zOrder = 0;
	postProcessCelShading->postProcessResource = _gameManager->GRenderEngine()->CreatePostProcessSystem();

	// --- GameShader (saturation, luminosité, contraste) ---
	uint32 ppId2 = _gameManager->AddNewEntity();
	PostProcessComponent* ppContrast = _gameManager->GComponentManager()->AddComponent<PostProcessComponent>(ppId2);
	ppContrast->isActive = false;
	ppContrast->shaderPath = new WString(L"../../res/Shaders/GameShader.hlsl");
	ppContrast->params0 = { 1.0f, 1.5f, 1.0f, 0.0f };
	ppContrast->zOrder = 1;
	ppContrast->postProcessResource = _gameManager->GRenderEngine()->CreatePostProcessSystem();

	// --- Lier les post-process à la torche pour l'effet de stress ---
	torchComp->gameShaderEntity = ppId2;
	torchComp->celShadingEntity = celId;





	//Post Process Settings
	uint32 settingId = _gameManager->AddNewEntity();

	Font* arial = new Font;
	UITransformComponent* uiTransform = _gameManager->GComponentManager()->AddComponent<UITransformComponent>(settingId);
	
	TextComponent* paramSettingText = _gameManager->GComponentManager()->AddComponent<TextComponent>(settingId);
	paramSettingText->pathTexture = new WString(L"../../res/Render/arial.dds");
	arial->LoadFontData(paramSettingText, L"../../res/Render/arial.fnt");
	paramSettingText->text = L"Hello World!";

	PostProcessSettingsComponent* paramSetting = _gameManager->GComponentManager()->AddComponent<PostProcessSettingsComponent>(settingId);
	paramSetting->text = paramSettingText;

	PostProcessComponent* initSetting = _gameManager->GComponentManager()->AddComponent<PostProcessComponent>(settingId);
	initSetting->isActive = false;
	initSetting->zOrder = -1;

	IInputComponent* inputPostProcessSetting = _gameManager->GComponentManager()->AddComponent<IInputComponent>(settingId);

	{
		inputPostProcessSetting->actions.push_back(NextShader);       // index 0
		inputPostProcessSetting->actions.push_back(PreviousShader);   // index 1
		inputPostProcessSetting->actions.push_back(NextParam);        // index 2
		inputPostProcessSetting->actions.push_back(PreviousParam);    // index 3
		inputPostProcessSetting->actions.push_back(AddZOrder);        // index 4
		inputPostProcessSetting->actions.push_back(RemoveZOrder);     // index 5
		inputPostProcessSetting->actions.push_back(AddMoreShader);    // index 6
		inputPostProcessSetting->actions.push_back(AddLessShader);    // index 7
		inputPostProcessSetting->actions.push_back(MultiplierShader); // index 8

		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_NUMPAD6, 0 }); 
		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_NUMPAD4, 1 }); 
		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_NUMPAD8, 2 }); 
		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_NUMPAD2, 3 }); 
		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_NUMPAD9, 4 }); 
		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_NUMPAD3, 5 }); 
		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_ADD, 6 });	  
		inputPostProcessSetting->conditions.push_back({ Condition::PRESSED, VK_SUBTRACT, 7 });
		inputPostProcessSetting->conditions.push_back({ Condition::DOWN, VK_MULTIPLY, 8 });
	}
	// --- Post-Process 3 : Blur (zOrder 2 = appliqué en dernier) ---
	uint32 ppId4 = _gameManager->AddNewEntity();
	PostProcessComponent* ppBlur2 = _gameManager->GComponentManager()->AddComponent<PostProcessComponent>(ppId4);
	ppBlur2->isActive = false;
	ppBlur2->shaderPath = new WString(L"../../res/Shaders/Blur.hlsl");
	ppBlur2->params0 = { 0.f, 0.0f, 0.0f, 0.0f };
	ppBlur2->zOrder = 3;
	ppBlur2->postProcessResource = _gameManager->GRenderEngine()->CreatePostProcessSystem();
	ppBlur2->isActive = false; // Désactive le flou au départ

	Sound* sound = new Sound;
	sound->path = "../../res/Sound/test.mp3";
	_gameManager->GAudioManager()->LoadAudio(sound);
	_gameManager->GAudioManager()->Play(&sound->sound);

	auto SpawnTestBox = [&](const Vector3f& pos, const Vector3f& scale)
	{
		uint32 e = _gameManager->AddNewEntity();
		TransformComponent* t = _gameManager->GComponentManager()->AddComponent<TransformComponent>(e);
		t->localTransform.position = pos;
		t->localTransform.scale = scale;
		t->localTransform.SYPR(0, 0, 0);

		MeshComponent* m = _gameManager->GComponentManager()->AddComponent<MeshComponent>(e);
		m->mesh = m_mesh;
		m->texture = m_texture;
	};

	SpawnTestBox(Vector3f( 2.0f, -8.5f,  0.0f), Vector3f(1.0f, 3.0f, 1.0f));
	SpawnTestBox(Vector3f(-2.0f, -8.5f,  0.0f), Vector3f(1.0f, 3.0f, 1.0f));
	SpawnTestBox(Vector3f( 0.0f, -8.5f,  2.0f), Vector3f(1.0f, 3.0f, 1.0f));
	SpawnTestBox(Vector3f( 0.0f, -8.5f, -2.0f), Vector3f(1.0f, 3.0f, 1.0f));
	SpawnTestBox(Vector3f(0.0f, -5.5f, 0.0f), Vector3f(6.0f, 0.5f, 6.0f));

	// --- TEST PATHFINDING : un cube suit la case la plus proche de la caméra ---
	uint32 mapEntity = _gameManager->AddNewEntity();
	PathfindingMapComponent* mapComp = _gameManager->GComponentManager()->AddComponent<PathfindingMapComponent>(mapEntity);

	const int gridW = 20;
	const int gridH = 20;
	const float cellSize = 1.0f;
	const float mapY = -9.5f;
	const float originX = -10.0f;
	const float originZ = -10.0f;

	mapComp->Map.resize(gridH);
	for (int gy = 0; gy < gridH; ++gy)
	{
		mapComp->Map[gy].resize(gridW);
		for (int gx = 0; gx < gridW; ++gx)
		{
			Tile* t = new Tile();
			t->gridX = gx;
			t->gridY = gy;
			t->gridZ = 0;
			t->X = originX + (float)gx * cellSize;
			t->Y = mapY;
			t->Z = originZ + (float)gy * cellSize;
			t->Walkable = true;
			t->Player = false;

			Node<Tile>* n = new Node<Tile>();
			n->Data = t;

			mapComp->Map[gy][gx] = n;
		}
	}

	for (int gy = 0; gy < gridH; ++gy)
	{
		for (int gx = 0; gx < gridW; ++gx)
		{
			Node<Tile>* n = mapComp->Map[gy][gx];

			for (int oy = -1; oy <= 1; ++oy)
			{
				for (int ox = -1; ox <= 1; ++ox)
				{
					if (ox == 0 && oy == 0) continue;

					int nx = gx + ox;
					int ny = gy + oy;

					if (nx < 0 || ny < 0 || nx >= gridW || ny >= gridH)
						continue;

					n->Neighbors.push_back(mapComp->Map[ny][nx]);
				}
			}
		}
	}

	auto FindClosestNode = [&](const Vector3f& pos) -> Node<Tile>*
	{
		Node<Tile>* best = nullptr;
		float bestDistSq = FLT_MAX;

		for (int gy = 0; gy < gridH; ++gy)
		{
			for (int gx = 0; gx < gridW; ++gx)
			{
				Node<Tile>* n = mapComp->Map[gy][gx];
				float dx = n->Data->X - pos.x;
				float dz = n->Data->Z - pos.z;
				float distSq = dx * dx + dz * dz;

				if (distSq < bestDistSq)
				{
					bestDistSq = distSq;
					best = n;
				}
			}
		}
		return best;
	};

	uint32 monsterId = _gameManager->AddNewEntity();
	TransformComponent* monsterTransform = _gameManager->GComponentManager()->AddComponent<TransformComponent>(monsterId);
	monsterTransform->localTransform.position = Vector3f(8.0f, mapY, 8.0f);
	monsterTransform->localTransform.scale = Vector3f(0.8f, 0.8f, 0.8f);
	monsterTransform->localTransform.SYPR(0, 0, 0);

	MeshComponent* monsterMesh = _gameManager->GComponentManager()->AddComponent<MeshComponent>(monsterId);
	monsterMesh->mesh = m_mesh;
	monsterMesh->texture = m_texture;

	PathfindingEntityMovementComponent* monsterPath = _gameManager->GComponentManager()->AddComponent<PathfindingEntityMovementComponent>(monsterId);
	monsterPath->Map = mapComp;
	monsterPath->EntityTile = FindClosestNode(monsterTransform->localTransform.position);

	TransformComponent* camTr = _gameManager->GComponentManager()->GComponent<TransformComponent>(Cameraid);
	monsterPath->EntityTarget = FindClosestNode(camTr->localTransform.position);
	monsterPath->Update = true;
}

App::~App()
{
	delete m_mesh;
	delete m_mesh2;
	delete m_mesh3;
	delete m_mesh4;
	delete m_light;
	delete m_light2;
	delete m_light3;
	delete m_torchLight;
}