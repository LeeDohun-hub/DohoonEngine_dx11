#pragma once

#include <string>
#include <memory>
#include <unordered_map>
#include <vector>

namespace Engine {
    class AudioSource {
    public:
        AudioSource();
        ~AudioSource();

        bool LoadFromFile(const std::string& filepath);
        void Play(bool loop = false);
        void Stop();
        void Pause();
        void SetVolume(float volume);  // 0.0 to 1.0
        void SetPitch(float pitch);    // 1.0 = normal
        bool IsPlaying() const { return m_isPlaying; }

    private:
        // For now, placeholder - would use FMOD, OpenAL, or XAudio2
        std::string m_filepath;
        bool m_isPlaying;
        bool m_isLooping;
        float m_volume;
        float m_pitch;
    };

    class AudioSystem {
    public:
        static AudioSystem& GetInstance();
        
        bool Initialize();
        void Update();
        void Shutdown();

        std::shared_ptr<AudioSource> LoadSound(const std::string& filepath);
        void PlaySound(const std::string& filepath, float volume = 1.0f);
        void SetMasterVolume(float volume);  // 0.0 to 1.0

    private:
        AudioSystem() = default;
        ~AudioSystem() = default;
        AudioSystem(const AudioSystem&) = delete;
        AudioSystem& operator=(const AudioSystem&) = delete;

        std::unordered_map<std::string, std::shared_ptr<AudioSource>> m_sounds;
        std::vector<std::shared_ptr<AudioSource>> m_activeSources;
        float m_masterVolume;
        bool m_initialized;
    };
}

