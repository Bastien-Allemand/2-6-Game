#pragma once
#include "ISystem.h"
class ComponentManager;
class InputManager;
class Mesh;
struct Texture;
struct MeshComponent;
struct MechanicComponent;
struct TransformComponent;

class MechanicSystem : public ISystem
{
public:
	MechanicSystem();
	void Init(GameManager* _gameManager) override;
	void Update(GameManager* _gameManager) override;

private:
	ComponentManager* m_compManager;
	InputManager* m_input;

	uint32 m_leftPhone;
	uint32 m_rightPhone;

	uint32 m_leftHand;
	uint32 m_rightHand;

	uint32 m_leftCam;
	uint32 m_rightCam;

	uint32 m_leftBattery;
	uint32 m_rightBattery;

	uint32 m_leftTalkie;
	uint32 m_rightTalkie;

	Vector<uint32> m_droppedPhones;

	void UpdateLeft(uint32 _id, MechanicComponent* _mech, TransformComponent* _playerTransform);
	void UpdateRight(uint32 _id, MechanicComponent* _mech, TransformComponent* _playerTransform);
	void LightOn(MechanicComponent* _mech, TransformComponent* _playerTransform);
};