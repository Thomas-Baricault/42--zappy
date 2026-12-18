#define MINIAUDIO_IMPLEMENTATION
#include "AudioManager.hpp"

#include <iostream>
#include <unordered_map>

AudioManager::AudioManager() noexcept
	: mEngine{}
	, mBgm{}
	, mEngineReady(false)
	, mBgmLoaded(false)
	, mMuted(false)
{
	const ma_result vResult = ma_engine_init(nullptr, &mEngine);
	if (vResult == MA_SUCCESS)
	{
		mEngineReady = true;
		ma_device *vDevice = ma_engine_get_device(&mEngine);
		const char *vBackend = (vDevice && vDevice->pContext) ? ma_get_backend_name(vDevice->pContext->backend) : "unknown";
	}
	else
		std::cerr << "[Audio] ma_engine_init failed: " << ma_result_description(vResult) << std::endl;
}

AudioManager::~AudioManager() noexcept
{
	if (mBgmLoaded)
	{
		ma_sound_stop(&mBgm);
		ma_sound_uninit(&mBgm);
	}
	if (mEngineReady)
		ma_engine_uninit(&mEngine);
}

void AudioManager::StartBgm()
{
	if (!mEngineReady)
		return;
	if (!mBgmLoaded)
	{
		static constexpr char vBgmPath[] = "./common/assets/Ghost n\xE2\x80\x99 Goblins - amstrad cpc 6128.mp3";
		const ma_result vResult = ma_sound_init_from_file(&mEngine, vBgmPath, MA_SOUND_FLAG_STREAM, nullptr, nullptr, &mBgm);
		if (vResult != MA_SUCCESS)
		{
			std::cerr << "[Audio] Failed to load BGM (" << vBgmPath << "): " << ma_result_description(vResult) << '\n';
			return;
		}
		ma_sound_set_looping(&mBgm, MA_TRUE);
		ma_sound_set_volume(&mBgm, 0.28f);
		mBgmLoaded = true;
	}
	if (!mMuted && !ma_sound_is_playing(&mBgm))
		ma_sound_start(&mBgm);
}

void AudioManager::SetMuted(bool aMuted)
{
	mMuted = aMuted;
	if (!mEngineReady)
		return;
	ma_engine_set_volume(&mEngine, mMuted ? 0.0f : 1.0f);
	if (mBgmLoaded)
	{
		if (mMuted)
			ma_sound_stop(&mBgm);
		else if (!ma_sound_is_playing(&mBgm))
			ma_sound_start(&mBgm);
	}
}

void AudioManager::PlaySfx(const std::string &aName)
{
	if (!mEngineReady || mMuted)
		return;
	static const std::unordered_map<std::string, const char *> vPaths = {
		{"broadcast", "./common/assets/broadcast.wav"},
		{"incantationStart", "./common/assets/incantation-start.wav"},
		{"incantationSuccess", "./common/assets/incantation-success.wav"},
		{"pickup", "./common/assets/pickup.wav"},
		{"death", "./common/assets/death.wav"},
		{"victory", "./common/assets/victory.wav"},
	};
	const auto vIt = vPaths.find(aName);
	if (vIt == vPaths.end())
		return;
	ma_engine_play_sound(&mEngine, vIt->second, nullptr);
}
