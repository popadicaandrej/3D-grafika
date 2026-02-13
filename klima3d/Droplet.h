#ifndef DROPLET_H
#define DROPLET_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Bowl.h"

class Droplet {
public:
    glm::vec3 position;
    glm::vec3 velocity;
    bool active;
    
    // YOUR PHYSICS CONSTANTS
    static constexpr float GRAVITY = -9.8f;
    static constexpr float INITIAL_VELOCITY_Y = 0.0f;
    static constexpr float DROPLET_RADIUS = 0.04f;
    
    Mesh* sphereMesh;
    
    Droplet(glm::vec3 startPos)
        : position(startPos), velocity(0.0f, INITIAL_VELOCITY_Y, 0.0f), active(true)
    {
        sphereMesh = Mesh::createSphere(DROPLET_RADIUS, 12, 8);
    }
    
    ~Droplet() {
        delete sphereMesh;
    }
    
    // YOUR GRAVITY LOGIC from 2D
    void update(float deltaTime, Bowl& bowl) {
        if (!active) return;
        
        // YOUR GRAVITY PHYSICS
        velocity.y += GRAVITY * deltaTime;
        position += velocity * deltaTime;
        
        // YOUR BASIN COLLISION LOGIC
        if (checkBowlCollision(bowl)) {
            active = false;
            bowl.addWater(0.02f); // YOUR fill increment
        }
        
        // Deactivate if fallen too far
        if (position.y < -5.0f) {
            active = false;
        }
    }
    
    void render(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
        if (!active) return;
        
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.3f, 0.5f, 0.9f); // Water blue
        shader.setFloat("alpha", 0.7f); // Semi-transparent
        shader.setBool("isEmissive", false);
        sphereMesh->draw();
    }
    
    bool isActive() const { return active; }
    
private:
    bool checkBowlCollision(const Bowl& bowl) {
        if (bowl.inHand) return false; // Can't fill bowl in hand (logic choice)
        
        glm::vec3 bowlPos = bowl.getPosition();
        float bowlRadius = 0.3f;
        float bowlTop = bowlPos.y + 0.2f;
        float bowlBottom = bowlPos.y - 0.2f;
        
        // Check if droplet is within bowl cylinder
        float distXZ = sqrt(pow(position.x - bowlPos.x, 2) + pow(position.z - bowlPos.z, 2));
        
        if (distXZ < bowlRadius && position.y <= bowlTop && position.y >= bowlBottom) {
            return true;
        }
        
        return false;
    }
};

// Droplet manager (YOUR SPAWNING SYSTEM)
class DropletSystem {
public:
    std::vector<Droplet*> droplets;
    float spawnTimer;
    float spawnRate;
    glm::vec3 spawnPosition;
    bool enabled;
    
    DropletSystem(glm::vec3 spawnPos)
        : spawnTimer(0.0f), spawnRate(0.3f), spawnPosition(spawnPos), enabled(false)
    {}
    
    ~DropletSystem() {
        for (auto* droplet : droplets) {
            delete droplet;
        }
        droplets.clear();
    }
    
    void setEnabled(bool enable) {
        enabled = enable;
    }
    
    void update(float deltaTime, Bowl& bowl) {
        // YOUR SPAWN LOGIC
        if (enabled && !bowl.isFull) {
            spawnTimer += deltaTime;
            if (spawnTimer >= spawnRate) {
                spawnTimer = 0.0f;
                spawnDroplet();
            }
        }
        
        // YOUR UPDATE LOGIC for each droplet
        for (auto* droplet : droplets) {
            droplet->update(deltaTime, bowl);
        }
        
        // YOUR CLEANUP (remove inactive)
        droplets.erase(
            std::remove_if(droplets.begin(), droplets.end(),
                [](Droplet* d) {
                    if (!d->isActive()) {
                        delete d;
                        return true;
                    }
                    return false;
                }),
            droplets.end()
        );
    }
    
    void render(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
        for (auto* droplet : droplets) {
            droplet->render(shader, view, projection);
        }
    }
    
    void setSpawnPosition(const glm::vec3& pos) {
        spawnPosition = pos;
    }
    
private:
    void spawnDroplet() {
        // YOUR RANDOM SPREAD LOGIC
        glm::vec3 offset(
            (rand() % 100 - 50) / 500.0f,  // Small X variance
            0.0f,
            (rand() % 100 - 50) / 500.0f   // Small Z variance
        );
        droplets.push_back(new Droplet(spawnPosition + offset));
    }
};

#endif
