#pragma once

#include "raylib.h"
#include <cmath>
#include <vector>

class Feedback {
public:
	void Initialize() {
		// Checks if the audio is already running.
		if (!IsAudioDeviceReady()) {
			// Starts the audio if it is not running.
			InitAudioDevice();
		}
		// If the audio device still isn't ready, stop initialization.
		if (!IsAudioDeviceReady()) {
			return;
		}
		// Creates a positive sound with a frequency of x Hz.
		positive = CreateTone(660.0f, 0.10f);
		negative = CreateTone(130.0f, 0.16f);
		success = CreateTone(880.0f, 0.24f);
		failure = CreateTone(90.0f, 0.28f);
		//This is saying the feedback system as ready to use.
		ready = true;
	}
	// Releases the sounds from memory when not in use.
	void Shutdown() {
		// If the feedback system is not initialized, do nothing.
		if (!ready) {
			return;
		}
		// Unloads each sound to free up memory
		UnloadSound(positive);
		UnloadSound(negative);
		UnloadSound(success);
		UnloadSound(failure);
		ready = false;
	}
	// Plays the positive sound effect at 18% volume.
	void Positive() const { Play(positive, 1.0f); }
	void Negative() const { Play(negative, 0.22f); }
	void Success() const { Play(success, 0.22f); }
	void Failure() const { Play(failure, 0.25f); }

private:
	// Stores the four sound effects created during initialization.
	Sound positive{};
	Sound negative{};
	Sound success{};
	Sound failure{};
	// Keeps track of whether the feedback system has been initialized
	bool ready = false;

	static Sound CreateTone(float frequency, float duration) {
		// Sets the audio sample rate to 22,050 samples per second.
		constexpr unsigned int sampleRate = 22050;
		// Calculates how many audio samples are needed for the sound.
		const unsigned int sampleCount = static_cast<unsigned int>(sampleRate * duration);
		// Creates a vector to store all the audio samples.
		std::vector<short> samples(sampleCount);

		// Loops through every audio sample to generate the sound.
		for (unsigned int i = 0; i < sampleCount; ++i) {
			// Calculates how far along the sound currently is.
			const float progress = static_cast<float>(i) / sampleCount;
			// Controls the volume of the sound so it fades in and out.
			const float envelope = (progress < 0.08f) ? progress / 0.08f : 1.0f - progress;
			// Generates a sine wave using the frequency and stores it as an audio sample.
			samples[i] = static_cast<short>(std::sin(2.0f * PI * frequency * i / sampleRate) * envelope * 2800.0f);
		}

		
		Wave wave{};
		// Sets the total number of audio samples in the wave.
		wave.frameCount = sampleCount;
		// Sets how many audio samples play every second.
		wave.sampleRate = sampleRate;
		// Sets the audio quality to 16 bits per sample.
		wave.sampleSize = 16;
		// Sets the sound to use one audio channel (mono).
		wave.channels = 1;
		// Connects the generated audio samples to the wave.
		wave.data = samples.data();
		// Loads the generated wave into Raylib as a playable sound.
		return LoadSoundFromWave(wave);
	}

	static void Play(Sound sound, float volume) {
		// Checks that the sound contains valid audio data.
		if (sound.frameCount > 0) {
			SetSoundVolume(sound, volume);
			PlaySound(sound);
		}
	}
};

inline Feedback& GetFeedback() {
	static Feedback feedback;
	return feedback;
}
