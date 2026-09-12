#pragma once
class GameManager;	

void MoveLeft(uint32 entity, GameManager* _gameManager);
void MoveRight(uint32 entity, GameManager* _gameManager);
void MoveFoward(uint32 entity, GameManager* _gameManager);
void MoveBackward(uint32 entity, GameManager* _gameManager);
void MoveUp(uint32 entity, GameManager* _gameManager);
void MoveDown(uint32 entity, GameManager* _gameManager);
void TurnLeft(uint32 entity, GameManager* _gameManager);
void TurnRight(uint32 entity, GameManager* _gameManager);
void TurnUp(uint32 entity, GameManager* _gameManager);
void TurnDown(uint32 entity, GameManager* _gameManager);
void SlowDown(uint32 entity, GameManager* _gameManager);
void Mouselock(uint32 entity, GameManager* _gameManager);
void SpeedUp(uint32 entity, GameManager* _gameManager);
void SpawnProjectil(uint32 entity, GameManager* _gameManager);
void PickupTorch(uint32 entity, GameManager* _gameManager);
void ToggleTorchLight(uint32 entity, GameManager* _gameManager);
void PlaceTorch(uint32 entity, GameManager* _gameManager);
void NextShader(uint32 entity, GameManager* _gameManager);
void PreviousShader(uint32 entity, GameManager* _gameManager);
void NextParam(uint32 entity, GameManager* _gameManager);
void PreviousParam(uint32 entity, GameManager* _gameManager);
void AddZOrder(uint32 entity, GameManager* _gameManager);
void RemoveZOrder(uint32 entity, GameManager* _gameManager);
void AddMoreShader(uint32 entity, GameManager* _gameManager);
void AddLessShader(uint32 entity, GameManager* _gameManager);
void MultiplierShader(uint32 entity, GameManager* _gameManager);