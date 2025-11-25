#pragma once

#include <DirectXMath.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <cmath>

using namespace DirectX;

namespace Engine {
    struct Keyframe {
        float time;
        XMFLOAT3 position;
        XMFLOAT3 rotation;
        XMFLOAT3 scale;
    };

    struct AnimationChannel {
        std::string nodeName;
        std::vector<Keyframe> keyframes;
    };

    class Animation {
    public:
        Animation();
        ~Animation();

        void SetDuration(float duration) { m_duration = duration; }
        float GetDuration() const { return m_duration; }

        void AddChannel(const AnimationChannel& channel);
        AnimationChannel* GetChannel(const std::string& nodeName);
        const std::vector<AnimationChannel>& GetChannels() const { return m_channels; }

        void Evaluate(float time, const std::string& nodeName, XMFLOAT3& outPosition, XMFLOAT3& outRotation, XMFLOAT3& outScale);

    private:
        Keyframe InterpolateKeyframes(const Keyframe& a, const Keyframe& b, float t);

        std::vector<AnimationChannel> m_channels;
        float m_duration;
    };

    class Animator {
    public:
        Animator();
        ~Animator();

        void SetAnimation(std::shared_ptr<Animation> animation);
        void Update(float deltaTime);
        void Play();
        void Stop();
        void SetSpeed(float speed) { m_speed = speed; }
        bool IsPlaying() const { return m_isPlaying; }

        void GetTransform(const std::string& nodeName, XMFLOAT3& position, XMFLOAT3& rotation, XMFLOAT3& scale);

    private:
        std::shared_ptr<Animation> m_currentAnimation;
        float m_currentTime;
        float m_speed;
        bool m_isPlaying;
    };
}

