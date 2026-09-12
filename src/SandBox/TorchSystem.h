#pragma once
#include "ISystem.h"

class TorchSystem : public ISystem
{
public:
	TorchSystem();
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;
};