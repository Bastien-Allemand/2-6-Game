#pragma once
class Mesh;
class GameManager;
struct Texture;

class CameraGenerator
{
public:
	~CameraGenerator();

	void InitResource(GameManager* _gameManager);

	uint32 BuildCamera();
	void DeployCamera(Vector3f _pos, Quaternion _orientation,uint32 _id);
private:

	GameManager* m_gameManager;

	Vector<uint32> m_camsId;
	Mesh* m_meshCam;
	Texture* m_texCam;
};

