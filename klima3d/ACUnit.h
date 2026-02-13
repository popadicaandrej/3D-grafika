#ifndef ACUNIT_H
#define ACUNIT_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include <vector>

enum ACMode {
    MODE_COOL,
    MODE_HEAT,
    MODE_FAN
};

// Particle system (YOUR LOGIC from 2D)
struct AirParticle {
    glm::vec3 position;
    glm::vec3 velocity;
    float life;
    float maxLife;
    
    AirParticle(glm::vec3 pos, glm::vec3 vel) 
        : position(pos), velocity(vel), life(1.0f), maxLife(1.0f) {}
    
    void update(float deltaTime) {
        position += velocity * deltaTime;
        life -= deltaTime * 0.5f; // YOUR decay rate
    }
    
    bool isDead() const { return life <= 0.0f; }
};

class ACUnit {
public:
    glm::vec3 position;
    bool isOn;
    ACMode mode;
    
    // YOUR TEMPERATURE LOGIC
    float targetTemp;
    float measuredTemp;
    float convergenceRate;
    
    // YOUR ANIMATION LOGIC
    float flapProgress;        // 0.0 = closed, 1.0 = open
    float flapAnimSpeed;
    float fanRotation;
    float fanSpeed;
    
    // LED
    glm::vec3 ledPosition;
    bool ledLit;
    
    // Particles (YOUR SYSTEM)
    std::vector<AirParticle> particles;
    float particleSpawnTimer;
    float particleSpawnRate;
    
    Mesh* bodyMesh;
    Mesh* flapMesh;
    Mesh* fanMesh;
    Mesh* ledMesh;
    Mesh* screenMesh;
    
    ACUnit(glm::vec3 pos = glm::vec3(0.0f, 2.0f, -3.0f))
        : position(pos), isOn(false), mode(MODE_COOL),
          targetTemp(22.0f), measuredTemp(28.0f), convergenceRate(0.5f),
          flapProgress(0.0f), flapAnimSpeed(1.0f), fanRotation(0.0f), fanSpeed(0.0f),
          ledLit(false), particleSpawnTimer(0.0f), particleSpawnRate(0.1f)
    {
        // Create meshes
        bodyMesh = Mesh::createCube(1.0f);
        flapMesh = Mesh::createCube(0.1f);
        fanMesh = Mesh::createCube(0.5f); // Replace with actual fan blade mesh
        ledMesh = Mesh::createSphere(0.05f, 16, 8);
        screenMesh = Mesh::createQuad();
        
        ledPosition = position + glm::vec3(0.3f, 0.0f, 0.51f);
    }
    
    ~ACUnit() {
        delete bodyMesh;
        delete flapMesh;
        delete fanMesh;
        delete ledMesh;
        delete screenMesh;
    }
    
    void toggle() {
        isOn = !isOn;
        ledLit = isOn;
    }
    
    void increaseTemp() {
        if (targetTemp < 30.0f) targetTemp += 1.0f;
    }
    
    void decreaseTemp() {
        if (targetTemp > 16.0f) targetTemp -= 1.0f;
    }
    
    void update(float deltaTime) {
        // YOUR TEMPERATURE CONVERGENCE LOGIC
        if (isOn) {
            if (mode == MODE_COOL && measuredTemp > targetTemp) {
                measuredTemp -= convergenceRate * deltaTime;
                if (measuredTemp < targetTemp) measuredTemp = targetTemp;
            } else if (mode == MODE_HEAT && measuredTemp < targetTemp) {
                measuredTemp += convergenceRate * deltaTime;
                if (measuredTemp > targetTemp) measuredTemp = targetTemp;
            }
            
            // YOUR FLAP ANIMATION LOGIC
            if (flapProgress < 1.0f) {
                flapProgress += flapAnimSpeed * deltaTime;
                if (flapProgress > 1.0f) flapProgress = 1.0f;
            }
            
            // YOUR FAN SPEED FORMULA (based on temperature difference)
            float tempDiff = std::abs(measuredTemp - targetTemp);
            fanSpeed = 100.0f + tempDiff * 50.0f; // YOUR formula
            fanRotation += fanSpeed * deltaTime;
            if (fanRotation > 360.0f) fanRotation -= 360.0f;
            
            // YOUR PARTICLE SPAWN LOGIC
            particleSpawnTimer += deltaTime;
            if (particleSpawnTimer >= particleSpawnRate) {
                particleSpawnTimer = 0.0f;
                spawnParticle();
            }
            
        } else {
            // AC off - close flap
            if (flapProgress > 0.0f) {
                flapProgress -= flapAnimSpeed * deltaTime;
                if (flapProgress < 0.0f) flapProgress = 0.0f;
            }
            fanSpeed = 0.0f;
        }
        
        // YOUR PARTICLE UPDATE LOGIC
        for (auto& particle : particles) {
            particle.update(deltaTime);
        }
        
        // Remove dead particles (YOUR CLEANUP)
        particles.erase(
            std::remove_if(particles.begin(), particles.end(),
                [](const AirParticle& p) { return p.isDead(); }),
            particles.end()
        );
    }
    
    void render(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        
        // Main body
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        model = glm::scale(model, glm::vec3(1.2f, 0.8f, 0.6f));
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.9f, 0.9f, 0.9f);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("isEmissive", false);
        bodyMesh->draw();
        
        // Vent flap (YOUR ANIMATION)
        float flapAngle = flapProgress * 45.0f; // 0-45 degrees
        model = glm::mat4(1.0f);
        model = glm::translate(model, position + glm::vec3(0.0f, -0.35f, 0.4f));
        model = glm::rotate(model, glm::radians(flapAngle), glm::vec3(1, 0, 0));
        model = glm::scale(model, glm::vec3(1.0f, 0.1f, 0.2f));
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.7f, 0.7f, 0.7f);
        flapMesh->draw();
        
        // Fan (YOUR ROTATION)
        model = glm::mat4(1.0f);
        model = glm::translate(model, position + glm::vec3(0.0f, -0.2f, 0.0f));
        model = glm::rotate(model, glm::radians(fanRotation), glm::vec3(0, 0, 1));
        model = glm::scale(model, glm::vec3(0.5f, 0.5f, 0.1f));
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.3f, 0.3f, 0.3f);
        fanMesh->draw();
        
        // LED
        model = glm::mat4(1.0f);
        model = glm::translate(model, ledPosition);
        shader.setMat4("model", model);
        if (ledLit) {
            shader.setVec3("objectColor", 1.0f, 0.0f, 0.0f);
            shader.setBool("isEmissive", true);
        } else {
            shader.setVec3("objectColor", 0.3f, 0.0f, 0.0f);
            shader.setBool("isEmissive", false);
        }
        ledMesh->draw();
        
        // Screens (slightly emissive)
        renderScreen(shader, position + glm::vec3(-0.3f, 0.2f, 0.51f), targetTemp, view, projection);
        renderScreen(shader, position + glm::vec3(0.0f, 0.2f, 0.51f), measuredTemp, view, projection);
        renderModeIcon(shader, position + glm::vec3(0.3f, 0.3f, 0.51f), view, projection);
    }
    
    void renderParticles(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        
        Mesh* particleMesh = Mesh::createSphere(0.02f, 8, 4);
        
        for (const auto& particle : particles) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, particle.position);
            shader.setMat4("model", model);
            shader.setVec3("objectColor", 0.8f, 0.9f, 1.0f);
            shader.setFloat("alpha", particle.life * 0.3f);
            particleMesh->draw();
        }
        
        delete particleMesh;
    }
    
    // Ray-LED intersection (for clicking)
    bool rayIntersectsLED(const glm::vec3& rayOrigin, const glm::vec3& rayDir, float maxDist = 10.0f) const {
        glm::vec3 oc = rayOrigin - ledPosition;
        float radius = 0.05f;
        
        float a = glm::dot(rayDir, rayDir);
        float b = 2.0f * glm::dot(oc, rayDir);
        float c = glm::dot(oc, oc) - radius * radius;
        float discriminant = b * b - 4 * a * c;
        
        if (discriminant < 0) return false;
        
        float t = (-b - sqrt(discriminant)) / (2.0f * a);
        return t > 0 && t < maxDist;
    }
    
private:
    void spawnParticle() {
        // YOUR PARTICLE SPAWN LOGIC
        glm::vec3 spawnPos = position + glm::vec3(
            (rand() % 100 - 50) / 100.0f * 0.5f,
            -0.4f,
            0.3f
        );
        
        glm::vec3 velocity;
        if (mode == MODE_COOL) {
            velocity = glm::vec3(0.0f, -0.5f, 0.2f); // Cool air falls
        } else if (mode == MODE_HEAT) {
            velocity = glm::vec3(0.0f, 0.5f, 0.2f); // Hot air rises
        } else {
            velocity = glm::vec3(0.0f, 0.0f, 0.5f); // Fan mode
        }
        
        particles.emplace_back(spawnPos, velocity);
    }
    
    void renderScreen(const Shader& shader, glm::vec3 pos, float temp, const glm::mat4& view, const glm::mat4& projection) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, pos);
        model = glm::scale(model, glm::vec3(0.1f, 0.1f, 0.01f));
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.1f, 0.1f, 0.1f);
        shader.setBool("isEmissive", true);
        screenMesh->draw();
        // TODO: Render actual temperature text using texture
    }
    
    void renderModeIcon(const Shader& shader, glm::vec3 pos, const glm::mat4& view, const glm::mat4& projection) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, pos);
        model = glm::scale(model, glm::vec3(0.08f, 0.08f, 0.01f));
        shader.setMat4("model", model);
        
        if (mode == MODE_COOL) {
            shader.setVec3("objectColor", 0.3f, 0.5f, 1.0f); // Blue snowflake
        } else if (mode == MODE_HEAT) {
            shader.setVec3("objectColor", 1.0f, 0.3f, 0.0f); // Orange fire
        } else {
            shader.setVec3("objectColor", 0.3f, 1.0f, 0.3f); // Green check
        }
        shader.setBool("isEmissive", true);
        screenMesh->draw();
    }
};

#endif
