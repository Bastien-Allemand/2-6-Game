#pragma once

class Audio
{
public:
	Audio();
	~Audio();
	ma_engine* GEngine();
	ma_device* GDevices();
	ma_result ActivateDevice();

private:
	static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);

	bool m_deviceStatus = false;

	static ma_engine m_engine;
	ma_device m_device;
	ma_device_config m_config;
	ma_engine_config m_engineConfig;
};

