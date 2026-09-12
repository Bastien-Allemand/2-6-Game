#pragma once

class Mesh;
class GameManager;
class ComponentManager;

class PhoneGenerator
{
public:
	void InitResource();

	uint32 BuildPhone();

	void DeployPhone(uint32 _id, Vector3f _pos, Quaternion _quat);

private:
	GameManager* m_gameManager;
	ComponentManager* m_comp;
	Mesh* m_phoneMesh;
};

