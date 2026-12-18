#pragma once

#include <string>

#include "miniaudio.h"

class AudioManager
{
	private:
		ma_engine mEngine;
		ma_sound mBgm;
		bool mEngineReady;
		bool mBgmLoaded;
		bool mMuted;

	public:
		AudioManager() noexcept;
		~AudioManager() noexcept;

		AudioManager(const AudioManager &) = delete;
		AudioManager &operator=(const AudioManager &) = delete;

		void StartBgm();
		void SetMuted(bool aMuted);
		void PlaySfx(const std::string &aName);
};
