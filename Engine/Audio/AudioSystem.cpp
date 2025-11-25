#include "AudioSystem.h"
#include <iostream>
#include <algorithm>

namespace Engine {
    AudioSource::AudioSource()
        : m_isPlaying(false)
        , m_isLooping(false)
        , m_volume(1.0f)
        , m_pitch(1.0f)
    {
    }

    AudioSource::~AudioSource() {
        Stop();
    }

    bool AudioSource::LoadFromFile(const std::string& filepath) {
        m_filepath = filepath;
        // Placeholder - would load audio file using FMOD, OpenAL, or XAudio2
        std::cout << "Audio loaded: " << filepath << " (placeholder)" << std::endl;
        return true;
    }

    void AudioSource::Play(bool loop) {
        m_isLooping = loop;
        m_isPlaying = true;
        // Placeholder - would start playback
    }

    void AudioSource::Stop() {
        m_isPlaying = false;
        // Placeholder - would stop playback
    }

    void AudioSource::Pause() {
        // Placeholder - would pause playback
    }

    void AudioSource::SetVolume(float volume) {
        m_volume = (volume < 0.0f) ? 0.0f : ((volume > 1.0f) ? 1.0f : volume);
    }

    void AudioSource::SetPitch(float pitch) {
        m_pitch = pitch;
    }

    AudioSystem& AudioSystem::GetInstance() {
        static AudioSystem instance;
        return instance;
    }

    bool AudioSystem::Initialize() {
        if (m_initialized) {
            return true;
        }

        m_masterVolume = 1.0f;
        m_initialized = true;
        std::cout << "Audio system initialized (placeholder)" << std::endl;
        return true;
    }

    void AudioSystem::Update() {
        // Update active audio sources
        // Remove finished sources
        m_activeSources.erase(
            std::remove_if(m_activeSources.begin(), m_activeSources.end(),
                [](const std::shared_ptr<AudioSource>& source) {
                    return !source->IsPlaying();
                }),
            m_activeSources.end()
        );
    }

    void AudioSystem::Shutdown() {
        m_sounds.clear();
        m_activeSources.clear();
        m_initialized = false;
    }

    std::shared_ptr<AudioSource> AudioSystem::LoadSound(const std::string& filepath) {
        auto it = m_sounds.find(filepath);
        if (it != m_sounds.end()) {
            return it->second;
        }

        auto source = std::make_shared<AudioSource>();
        if (source->LoadFromFile(filepath)) {
            m_sounds[filepath] = source;
            return source;
        }

        return nullptr;
    }

    void AudioSystem::PlaySound(const std::string& filepath, float volume) {
        auto source = LoadSound(filepath);
        if (source) {
            source->SetVolume(volume * m_masterVolume);
            source->Play(false);
            m_activeSources.push_back(source);
        }
    }

    void AudioSystem::SetMasterVolume(float volume) {
        m_masterVolume = (volume < 0.0f) ? 0.0f : ((volume > 1.0f) ? 1.0f : volume);
    }
}

