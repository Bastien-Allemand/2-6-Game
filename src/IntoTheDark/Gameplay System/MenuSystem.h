#pragma once
#include "ISystem.h"

class ComponentManager;
class InputManager;

struct UIImageComponent;
struct TextComponent;
struct EndComponent;
struct Sound;

class MenuSystem : public ISystem
{
public:
	MenuSystem();
	virtual void Init(GameManager* _gameManager) override;
	virtual void Update(GameManager* _gameManager) override;

private:
	void InPlay(GameManager* _gameManager);
	void End(GameManager* _gameManager);
	void StartGame(GameManager* _gameManager);
	void ResetTimer();
	void StartTimer();
	void TransitionToStart(GameManager* _gameManager);
	void TransitionToInPlay(GameManager* _gameManager);
	void ResetStartSpawns(GameManager* _gameManager);

	ComponentManager* m_comp;
	InputManager* m_input;

	bool m_paused = false;
	bool m_chosekeybind = false;

	int i = 0;

	UIImageComponent* m_pauseResume;
	UIImageComponent* m_pauseOption;
	UIImageComponent* m_pauseQuit;

	UIImageComponent* m_startPlay;
	UIImageComponent* m_startOption;
	UIImageComponent* m_startQuit;

	UIImageComponent* m_qwerty;
	UIImageComponent* m_azerty;

	UIImageComponent* m_win;
	UIImageComponent* m_gameOver;
	UIImageComponent* m_screamer;

	TextComponent* m_txt;
	EndComponent* m_end;

	Sound* m_intro;
	Sound* m_jump;

	bool m_enterPlay = false;

	bool m_timerRunning = false;
	float m_timer = 1020.0f;

	bool m_sanityScreamerPlaying = false;
	float m_sanityScreamerTimer = 0.0f;
	float m_sanityScreamerDuration = 1.0f;
};

