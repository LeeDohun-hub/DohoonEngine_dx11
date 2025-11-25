#include "PhysicsWorld.h"
#include "../Core/GameObject.h"
#include <algorithm>
#ifndef NOMINMAX
#define NOMINMAX
#endif

namespace Engine {
    PhysicsWorld::PhysicsWorld()
        : m_gravity(0.0f, -9.8f, 0.0f)
        , m_initialized(false)
    {
    }

    PhysicsWorld::~PhysicsWorld() {
        Shutdown();
    }

    void PhysicsWorld::Initialize() {
        m_initialized = true;
    }

    void PhysicsWorld::Update(float deltaTime) {
        if (!m_initialized) {
            return;
        }

        Integrate(deltaTime);
        DetectCollisions();
        ResolveCollisions();
    }

    void PhysicsWorld::Integrate(float deltaTime) {
        for (auto& bodyData : m_bodies) {
            auto& body = bodyData.body;
            if (body.isStatic) {
                continue;
            }

            // Apply gravity
            body.velocity.x += m_gravity.x * deltaTime;
            body.velocity.y += m_gravity.y * deltaTime;
            body.velocity.z += m_gravity.z * deltaTime;

            // Update position
            body.position.x += body.velocity.x * deltaTime;
            body.position.y += body.velocity.y * deltaTime;
            body.position.z += body.velocity.z * deltaTime;

            // Update rotation
            body.rotation.x += body.angularVelocity.x * deltaTime;
            body.rotation.y += body.angularVelocity.y * deltaTime;
            body.rotation.z += body.angularVelocity.z * deltaTime;

            // Apply damping
            body.velocity.x *= 0.99f;
            body.velocity.y *= 0.99f;
            body.velocity.z *= 0.99f;

            // Update GameObject
            if (bodyData.object) {
                bodyData.object->SetPosition(body.position.x, body.position.y, body.position.z);
                bodyData.object->SetRotation(body.rotation.x, body.rotation.y, body.rotation.z);
            }
        }
    }

    void PhysicsWorld::DetectCollisions() {
        m_collisions.clear();

        for (size_t i = 0; i < m_bodies.size(); ++i) {
            for (size_t j = i + 1; j < m_bodies.size(); ++j) {
                CollisionInfo info;
                if (CheckCollision(m_bodies[i].object, m_bodies[j].object, info)) {
                    info.objectA = m_bodies[i].object;
                    info.objectB = m_bodies[j].object;
                    m_collisions.push_back(info);
                }
            }
        }
    }

    bool PhysicsWorld::CheckCollision(std::shared_ptr<GameObject> a, std::shared_ptr<GameObject> b, CollisionInfo& info) {
        if (!a || !b) {
            return false;
        }

        // Simple AABB collision detection
        XMFLOAT3 posA = a->GetPosition();
        XMFLOAT3 posB = b->GetPosition();
        XMFLOAT3 scaleA = a->GetScale();
        XMFLOAT3 scaleB = b->GetScale();

        // Assume objects are centered at their position
        float minA[3] = { posA.x - scaleA.x * 0.5f, posA.y - scaleA.y * 0.5f, posA.z - scaleA.z * 0.5f };
        float maxA[3] = { posA.x + scaleA.x * 0.5f, posA.y + scaleA.y * 0.5f, posA.z + scaleA.z * 0.5f };
        float minB[3] = { posB.x - scaleB.x * 0.5f, posB.y - scaleB.y * 0.5f, posB.z - scaleB.z * 0.5f };
        float maxB[3] = { posB.x + scaleB.x * 0.5f, posB.y + scaleB.y * 0.5f, posB.z + scaleB.z * 0.5f };

        bool collision = (minA[0] <= maxB[0] && maxA[0] >= minB[0]) &&
                         (minA[1] <= maxB[1] && maxA[1] >= minB[1]) &&
                         (minA[2] <= maxB[2] && maxA[2] >= minB[2]);

        if (collision) {
            // Calculate collision normal and penetration
            float overlapX = (maxA[0] - minB[0] < maxB[0] - minA[0]) ? (maxA[0] - minB[0]) : (maxB[0] - minA[0]);
            float overlapY = (maxA[1] - minB[1] < maxB[1] - minA[1]) ? (maxA[1] - minB[1]) : (maxB[1] - minA[1]);
            float overlapZ = (maxA[2] - minB[2] < maxB[2] - minA[2]) ? (maxA[2] - minB[2]) : (maxB[2] - minA[2]);

            if (overlapX < overlapY && overlapX < overlapZ) {
                info.normal = XMFLOAT3((posA.x < posB.x) ? -1.0f : 1.0f, 0.0f, 0.0f);
                info.penetration = overlapX;
            } else if (overlapY < overlapZ) {
                info.normal = XMFLOAT3(0.0f, (posA.y < posB.y) ? -1.0f : 1.0f, 0.0f);
                info.penetration = overlapY;
            } else {
                info.normal = XMFLOAT3(0.0f, 0.0f, (posA.z < posB.z) ? -1.0f : 1.0f);
                info.penetration = overlapZ;
            }

            info.contactPoint = XMFLOAT3(
                (posA.x + posB.x) * 0.5f,
                (posA.y + posB.y) * 0.5f,
                (posA.z + posB.z) * 0.5f
            );
        }

        return collision;
    }

    void PhysicsWorld::ResolveCollisions() {
        for (auto& collision : m_collisions) {
            auto bodyA = GetBody(collision.objectA);
            auto bodyB = GetBody(collision.objectB);

            if (!bodyA || !bodyB) {
                continue;
            }

            if (bodyA->isTrigger || bodyB->isTrigger) {
                // Trigger collision - don't resolve physics
                continue;
            }

            // Simple collision response
            if (!bodyA->isStatic && !bodyB->isStatic) {
                // Both moving - separate them
                float totalMass = bodyA->mass + bodyB->mass;
                float ratioA = bodyB->mass / totalMass;
                float ratioB = bodyA->mass / totalMass;

                XMFLOAT3 separation;
                separation.x = collision.normal.x * collision.penetration * 0.5f;
                separation.y = collision.normal.y * collision.penetration * 0.5f;
                separation.z = collision.normal.z * collision.penetration * 0.5f;

                bodyA->position.x -= separation.x * ratioA;
                bodyA->position.y -= separation.y * ratioA;
                bodyA->position.z -= separation.z * ratioA;

                bodyB->position.x += separation.x * ratioB;
                bodyB->position.y += separation.y * ratioB;
                bodyB->position.z += separation.z * ratioB;

                // Bounce
                float restitution = 0.5f;
                XMFLOAT3 relativeVel;
                relativeVel.x = bodyB->velocity.x - bodyA->velocity.x;
                relativeVel.y = bodyB->velocity.y - bodyA->velocity.y;
                relativeVel.z = bodyB->velocity.z - bodyA->velocity.z;

                float velAlongNormal = relativeVel.x * collision.normal.x +
                                      relativeVel.y * collision.normal.y +
                                      relativeVel.z * collision.normal.z;

                if (velAlongNormal > 0) {
                    return; // Already separating
                }

                float impulse = -(1.0f + restitution) * velAlongNormal / totalMass;
                XMFLOAT3 impulseVec;
                impulseVec.x = impulse * collision.normal.x;
                impulseVec.y = impulse * collision.normal.y;
                impulseVec.z = impulse * collision.normal.z;

                bodyA->velocity.x -= impulseVec.x * ratioA;
                bodyA->velocity.y -= impulseVec.y * ratioA;
                bodyA->velocity.z -= impulseVec.z * ratioA;

                bodyB->velocity.x += impulseVec.x * ratioB;
                bodyB->velocity.y += impulseVec.y * ratioB;
                bodyB->velocity.z += impulseVec.z * ratioB;
            } else if (!bodyA->isStatic) {
                // Only A is moving
                bodyA->position.x += collision.normal.x * collision.penetration;
                bodyA->position.y += collision.normal.y * collision.penetration;
                bodyA->position.z += collision.normal.z * collision.penetration;

                // Reflect velocity
                float dot = bodyA->velocity.x * collision.normal.x +
                           bodyA->velocity.y * collision.normal.y +
                           bodyA->velocity.z * collision.normal.z;
                bodyA->velocity.x -= 2.0f * dot * collision.normal.x;
                bodyA->velocity.y -= 2.0f * dot * collision.normal.y;
                bodyA->velocity.z -= 2.0f * dot * collision.normal.z;
            } else if (!bodyB->isStatic) {
                // Only B is moving
                bodyB->position.x -= collision.normal.x * collision.penetration;
                bodyB->position.y -= collision.normal.y * collision.penetration;
                bodyB->position.z -= collision.normal.z * collision.penetration;

                // Reflect velocity
                float dot = bodyB->velocity.x * collision.normal.x +
                           bodyB->velocity.y * collision.normal.y +
                           bodyB->velocity.z * collision.normal.z;
                bodyB->velocity.x -= 2.0f * dot * collision.normal.x;
                bodyB->velocity.y -= 2.0f * dot * collision.normal.y;
                bodyB->velocity.z -= 2.0f * dot * collision.normal.z;
            }
        }
    }

    void PhysicsWorld::Shutdown() {
        m_bodies.clear();
        m_collisions.clear();
        m_initialized = false;
    }

    void PhysicsWorld::AddBody(std::shared_ptr<GameObject> object, const PhysicsBody& body) {
        BodyData bodyData;
        bodyData.object = object;
        bodyData.body = body;
        bodyData.body.position = object->GetPosition();
        m_bodies.push_back(bodyData);
    }

    void PhysicsWorld::RemoveBody(std::shared_ptr<GameObject> object) {
        m_bodies.erase(
            std::remove_if(m_bodies.begin(), m_bodies.end(),
                [object](const BodyData& data) { return data.object == object; }),
            m_bodies.end()
        );
    }

    PhysicsBody* PhysicsWorld::GetBody(std::shared_ptr<GameObject> object) {
        for (auto& bodyData : m_bodies) {
            if (bodyData.object == object) {
                return &bodyData.body;
            }
        }
        return nullptr;
    }
}

