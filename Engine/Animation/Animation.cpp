#include "Animation.h"
#include <algorithm>

namespace Engine {
    Animation::Animation()
        : m_duration(0.0f)
    {
    }

    Animation::~Animation() {
    }

    void Animation::AddChannel(const AnimationChannel& channel) {
        m_channels.push_back(channel);
    }

    AnimationChannel* Animation::GetChannel(const std::string& nodeName) {
        for (auto& channel : m_channels) {
            if (channel.nodeName == nodeName) {
                return &channel;
            }
        }
        return nullptr;
    }

    void Animation::Evaluate(float time, const std::string& nodeName, XMFLOAT3& outPosition, XMFLOAT3& outRotation, XMFLOAT3& outScale) {
        AnimationChannel* channel = GetChannel(nodeName);
        if (!channel || channel->keyframes.empty()) {
            outPosition = XMFLOAT3(0.0f, 0.0f, 0.0f);
            outRotation = XMFLOAT3(0.0f, 0.0f, 0.0f);
            outScale = XMFLOAT3(1.0f, 1.0f, 1.0f);
            return;
        }

        // Clamp time to animation duration
        time = fmodf(time, m_duration);
        if (time < 0.0f) {
            time += m_duration;
        }

        // Find keyframes to interpolate between
        if (channel->keyframes.size() == 1) {
            outPosition = channel->keyframes[0].position;
            outRotation = channel->keyframes[0].rotation;
            outScale = channel->keyframes[0].scale;
            return;
        }

        // Find the two keyframes to interpolate between
        size_t keyframeIndex = 0;
        for (size_t i = 0; i < channel->keyframes.size() - 1; ++i) {
            if (time >= channel->keyframes[i].time && time <= channel->keyframes[i + 1].time) {
                keyframeIndex = i;
                break;
            }
        }

        if (keyframeIndex >= channel->keyframes.size() - 1) {
            // Use last keyframe
            const auto& kf = channel->keyframes.back();
            outPosition = kf.position;
            outRotation = kf.rotation;
            outScale = kf.scale;
            return;
        }

        const Keyframe& kf1 = channel->keyframes[keyframeIndex];
        const Keyframe& kf2 = channel->keyframes[keyframeIndex + 1];

        float t = (time - kf1.time) / (kf2.time - kf1.time);
        t = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);

        Keyframe interpolated = InterpolateKeyframes(kf1, kf2, t);
        outPosition = interpolated.position;
        outRotation = interpolated.rotation;
        outScale = interpolated.scale;
    }

    Keyframe Animation::InterpolateKeyframes(const Keyframe& a, const Keyframe& b, float t) {
        Keyframe result;
        result.time = a.time + (b.time - a.time) * t;
        
        // Linear interpolation
        result.position.x = a.position.x + (b.position.x - a.position.x) * t;
        result.position.y = a.position.y + (b.position.y - a.position.y) * t;
        result.position.z = a.position.z + (b.position.z - a.position.z) * t;
        
        result.rotation.x = a.rotation.x + (b.rotation.x - a.rotation.x) * t;
        result.rotation.y = a.rotation.y + (b.rotation.y - a.rotation.y) * t;
        result.rotation.z = a.rotation.z + (b.rotation.z - a.rotation.z) * t;
        
        result.scale.x = a.scale.x + (b.scale.x - a.scale.x) * t;
        result.scale.y = a.scale.y + (b.scale.y - a.scale.y) * t;
        result.scale.z = a.scale.z + (b.scale.z - a.scale.z) * t;
        
        return result;
    }

    Animator::Animator()
        : m_currentTime(0.0f)
        , m_speed(1.0f)
        , m_isPlaying(false)
    {
    }

    Animator::~Animator() {
    }

    void Animator::SetAnimation(std::shared_ptr<Animation> animation) {
        m_currentAnimation = animation;
        m_currentTime = 0.0f;
    }

    void Animator::Update(float deltaTime) {
        if (!m_isPlaying || !m_currentAnimation) {
            return;
        }

        m_currentTime += deltaTime * m_speed;
        if (m_currentTime >= m_currentAnimation->GetDuration()) {
            m_currentTime = std::fmod(m_currentTime, m_currentAnimation->GetDuration());
        }
    }

    void Animator::Play() {
        m_isPlaying = true;
    }

    void Animator::Stop() {
        m_isPlaying = false;
        m_currentTime = 0.0f;
    }

    void Animator::GetTransform(const std::string& nodeName, XMFLOAT3& position, XMFLOAT3& rotation, XMFLOAT3& scale) {
        if (!m_currentAnimation) {
            position = XMFLOAT3(0.0f, 0.0f, 0.0f);
            rotation = XMFLOAT3(0.0f, 0.0f, 0.0f);
            scale = XMFLOAT3(1.0f, 1.0f, 1.0f);
            return;
        }

        m_currentAnimation->Evaluate(m_currentTime, nodeName, position, rotation, scale);
    }
}

