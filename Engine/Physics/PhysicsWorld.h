#pragma once

#include <DirectXMath.h>
#include <vector>
#include <memory>

using namespace DirectX;

namespace Engine {
    class GameObject;

    struct PhysicsBody {
        XMFLOAT3 position;
        XMFLOAT3 rotation;
        XMFLOAT3 velocity;
        XMFLOAT3 angularVelocity;
        float mass;
        bool isStatic;
        bool isTrigger;
        
        PhysicsBody()
            : position(0.0f, 0.0f, 0.0f)
            , rotation(0.0f, 0.0f, 0.0f)
            , velocity(0.0f, 0.0f, 0.0f)
            , angularVelocity(0.0f, 0.0f, 0.0f)
            , mass(1.0f)
            , isStatic(false)
            , isTrigger(false)
        {}
    };

    struct CollisionInfo {
        std::shared_ptr<GameObject> objectA;
        std::shared_ptr<GameObject> objectB;
        XMFLOAT3 contactPoint;
        XMFLOAT3 normal;
        float penetration;
    };

    class PhysicsWorld {
    public:
        PhysicsWorld();
        ~PhysicsWorld();

        void Initialize();
        void Update(float deltaTime);
        void Shutdown();

        void SetGravity(const XMFLOAT3& gravity) { m_gravity = gravity; }
        XMFLOAT3 GetGravity() const { return m_gravity; }

        void AddBody(std::shared_ptr<GameObject> object, const PhysicsBody& body);
        void RemoveBody(std::shared_ptr<GameObject> object);
        PhysicsBody* GetBody(std::shared_ptr<GameObject> object);

        std::vector<CollisionInfo> GetCollisions() const { return m_collisions; }

    private:
        void Integrate(float deltaTime);
        void DetectCollisions();
        void ResolveCollisions();
        bool CheckCollision(std::shared_ptr<GameObject> a, std::shared_ptr<GameObject> b, CollisionInfo& info);

        struct BodyData {
            std::shared_ptr<GameObject> object;
            PhysicsBody body;
        };

        std::vector<BodyData> m_bodies;
        std::vector<CollisionInfo> m_collisions;
        XMFLOAT3 m_gravity;
        bool m_initialized;
    };
}

