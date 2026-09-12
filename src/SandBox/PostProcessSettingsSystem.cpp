#include "pch.h"
#include "PostProcessSettingsSystem.h"

#include "Component/PostProcessComponent.h"
#include "Component/TextComponent.h"
#include "PostProcessSettingsComponent.h"
#include "Manager/ComponentManager.h"
#include "Manager/GameManager.h"

PostProcessSettingsSystem::PostProcessSettingsSystem()
{
	m_hashCode = typeid(PostProcessComponent).hash_code();
}

void PostProcessSettingsSystem::Init(GameManager* _gameManager)
{
}

void PostProcessSettingsSystem::Update(GameManager* _gameManager)
{
	ComponentManager* componentManager = _gameManager->GComponentManager();

	Vector<PostProcessComponent*> shaders;

	PostProcessComponent* shaderToSet = nullptr;

	PostProcessSettingsComponent* setting = nullptr;

	for (auto entity : m_entities)
	{
		PostProcessComponent* shaderEntity = componentManager->GComponent<PostProcessComponent>(entity);
		if (shaderEntity)
			shaders.push_back(shaderEntity);
		PostProcessSettingsComponent* settingEntity = componentManager->GComponent<PostProcessSettingsComponent>(entity);
		if (settingEntity)
			setting = settingEntity;
	}	

	if (setting == nullptr)
		return;
	if (setting->nextShader)
	{
		setting->zOrder++;
		setting->nextShader = false;
	}
	if (setting->previousShader)
	{
		if (setting->zOrder < 1)
			setting->zOrder = 0;
		else
		{
			setting->zOrder--;
		}
		setting->previousShader = false;
	}

	for (auto shader : shaders)
	{
		if (shader->zOrder == setting->zOrder)
			shaderToSet = shader;
	}

	if (shaderToSet == nullptr)
		return;

	if (setting->addZOrder)
	{
		setting->zOrder++;
		shaderToSet->zOrder = setting->zOrder;
		setting->addZOrder = false;
	}

	if (setting->removeZOrder)
	{
		if (setting->zOrder < 1)
			setting->zOrder = 0;
		else
		{
			setting->zOrder--;
		}
		shaderToSet->zOrder = setting->zOrder;
		setting->removeZOrder = false;
	}

	if (setting->nextParam)
	{
		setting->indiceParam++;
		if (setting->indiceParam > 7)
			setting->indiceParam = 0;
		setting->nextParam = false;
	}
	if (setting->previousParam)
	{
		if (setting->indiceParam == 0)
			setting->indiceParam = 7;
		else
		{
			setting->indiceParam--;		
		}
		setting->previousParam = false;
	}

	int multiplier = 0;
	
	if (setting->more)
	{
		multiplier = 10;
		setting->more = false;
	}
	
	if (setting->less)
	{
		multiplier = -10;
		setting->less = false;
	}

	if (setting->multiplier)
	{
		multiplier = multiplier * 100;
		setting->multiplier = false;
	}

	if (setting->text == nullptr)
		return;

	std::wstring ws;

	setting->text->text = std::to_wstring(setting->zOrder);

	switch (setting->indiceParam)
	{
	case 0:
		shaderToSet->params0.w += .01f * multiplier;
		setting->text->text += L" : 0 : ";
		ws = std::to_wstring(shaderToSet->params0.w);
		break;
	case 1:
		shaderToSet->params0.x += .01f * multiplier;
		setting->text->text += L" : 1 : ";
		ws = std::to_wstring(shaderToSet->params0.x);
		break;
	case 2:
		shaderToSet->params0.y += .01f * multiplier;
		setting->text->text += L" : 2 : ";
		ws = std::to_wstring(shaderToSet->params0.y);
		break;
	case 3:
		shaderToSet->params0.z += .01f * multiplier;
		setting->text->text += L" : 3 : ";
		ws = std::to_wstring(shaderToSet->params0.z);
		break;
	case 4:
		shaderToSet->params1.w += .01f * multiplier;
		setting->text->text += L" : 4 : ";
		ws = std::to_wstring(shaderToSet->params1.w);
		break;
	case 5:
		shaderToSet->params1.x += .01f * multiplier;
		setting->text->text += L" : 5 : ";
		ws = std::to_wstring(shaderToSet->params1.x);
		break;
	case 6:
		shaderToSet->params1.y += .01f * multiplier;
		setting->text->text += L" : 6 : ";
		ws = std::to_wstring(shaderToSet->params1.y);
		break;
	case 7:
		shaderToSet->params1.z += .01f * multiplier;
		setting->text->text += L" : 7 : ";
		ws = std::to_wstring(shaderToSet->params1.z);
		break;
	default:
		break;
	}
	setting->text->text += ws;
}
