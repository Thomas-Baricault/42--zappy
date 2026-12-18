#pragma once

#include <string>

#include "miniaudio.h"

class AudioManager
{
	private:
		ma_engine mEngine;
		bool mEngineReady;

	public:
		AudioManager() noexcept;
		~AudioManager() noexcept;

		AudioManager(const AudioManager &) = delete;
		AudioManager &operator=(const AudioManager &) = delete;

		void PlaySfx(const std::string &aName);
};
