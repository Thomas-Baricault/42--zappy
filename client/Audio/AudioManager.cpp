#define MINIAUDIO_IMPLEMENTATION
#include "AudioManager.hpp"

#include <unordered_map>

AudioManager::AudioManager() noexcept
	: mEngine{}
	, mEngineReady(false)
{
	if (ma_engine_init(nullptr, &mEngine) == MA_SUCCESS)
		mEngineReady = true;
}

AudioManager::~AudioManager() noexcept
{
	if (mEngineReady)
		ma_engine_uninit(&mEngine);
}

void AudioManager::PlaySfx(const std::string &aName)
{
	if (!mEngineReady)
		return;
	static const std::unordered_map<std::string, const char *> vPaths = {
		{"broadcast", "./common/assets/broadcast.wav"},
		{"incantationStart", "./common/assets/incantation-start.wav"},
		{"incantationSuccess", "./common/assets/incantation-success.wav"},
		{"pickup", "./common/assets/pickup.wav"},
		{"death", "./common/assets/death.wav"},
	};
	const auto vIt = vPaths.find(aName);
	if (vIt == vPaths.end())
		return;
	ma_engine_play_sound(&mEngine, vIt->second, nullptr);
}
