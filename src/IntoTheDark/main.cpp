#include "pch.h"
#include "main.h"

#include "App.h"
#include "Manager/GameManager.h"
#include "AudioManager.h"

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR cmdLine, int cmdShow)
{
	//ma_result result;
	//ma_engine engine;

	//result = ma_engine_init(NULL, &engine);
	//if (result != MA_SUCCESS) {
	//	return result;  // Failed to initialize the engine.
	//}

	//ma_sound sound;
	//std::string p = "../../res/Sound/Walk1.wav";
	//result = ma_sound_init_from_file(&engine, p.c_str(), 0, NULL, NULL, &sound);
	//if (result != MA_SUCCESS) {
	//	return result;
	//}

	//ma_sound_start(&sound);

	GameManager* gameManager = GameManager::GInstance();
	App* app = new App;
	app->Initialize(gameManager);
	gameManager->Run();

}