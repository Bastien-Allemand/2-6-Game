#include "pch.h"
#define MINIAUDIO_IMPLEMENTATION
#include "Audio.h"

ma_engine Audio::m_engine;

void Audio::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    ma_engine_read_pcm_frames(&m_engine, pOutput, frameCount, NULL);
}

Audio::Audio()
{
    m_config = ma_device_config_init(ma_device_type_playback);
    m_config.playback.format = ma_format_unknown;   // Set to ma_format_unknown to use the device's native format.
    m_config.playback.channels = 2;               // Set to 0 to use the device's native channel count.
    m_config.sampleRate = 48000;           // Set to 0 to use the device's native sample rate.
    m_config.dataCallback = data_callback;   // This function will be called when miniaudio needs more data.

    ma_result result = ma_device_init(NULL, &m_config, &m_device);
    Log(result, "Initializing AudioDevice");

    m_config.pUserData = m_device.pUserData;   // Can be accessed from the device object (device.pUserData).

    m_engineConfig = ma_engine_config_init();
    m_engineConfig.pDevice = &m_device;

    result = ma_engine_init(&m_engineConfig, &m_engine);
    Log(result, "Initializing audio engine");
    result = ActivateDevice();
    Log(result, "Activating audio Device");
}

Audio::~Audio()
{
    ma_device_uninit(&m_device);
}

ma_engine* Audio::GEngine()
{
    return &m_engine;
}

ma_device* Audio::GDevices()
{
    return &m_device;
}
/// <summary>
/// PLS Have Engine First
/// </summary>
/// <returns></returns>
ma_result Audio::ActivateDevice()
{
    ma_result result;
    if (m_deviceStatus)
    {
        result = ma_device_stop(&m_device);
        Log(result, "Stopping AudioDevice");
        m_deviceStatus = 0;
    }
    else
    {
        result = ma_device_start(&m_device);
        Log(result, "Starting AudioDevice");
        m_deviceStatus = 1;
    }
    return result;
}
