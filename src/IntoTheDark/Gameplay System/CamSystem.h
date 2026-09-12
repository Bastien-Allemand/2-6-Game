#pragma once
#include "ISystem.h"
struct CamComponent;
class ComponentManager;
class CameraGenerator;
class InputManager;
class Transform;
struct TextComponent;
struct UIImageComponent;

class CamSystem : public ISystem
{
public:
	CamSystem(uint32 _id);
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;

	bool m_camMode = false;


private:
	uint32 m_playerId;
	int m_currentCamIndex = 0;
	uint32 m_undeployedLeftCams = MAX_VALUE;
	uint32 m_undeployedRightCams = MAX_VALUE;
	bool left;
	Vector<uint32> m_deployedCams;

	TextComponent* m_textComponent = nullptr;

	ComponentManager* m_compManager;
	CameraGenerator* m_camGen;
	Transform* m_playerTransform;
	InputManager* m_input;

	uint32 m_static;
	UIImageComponent* m_imageStatic;

};

