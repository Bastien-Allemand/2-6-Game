#pragma once
#include "ISystem.h"

class PostProcessSettingsSystem : public ISystem
{
public:
	PostProcessSettingsSystem();
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;
};

