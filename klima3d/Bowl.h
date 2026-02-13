#ifndef BOWL_H
#define BOWL_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"

class Bowl {
public:
    glm::vec3 originalPosition;
    glm::vec3 position;
    bool inHand;
    
    // YOUR FILL LOGIC
    float fillAmount;        // 0.0 to 1.0
    float fillRate;
    float maxCapacity;
    bool isFull;
    
    Mesh* cylinderMesh;
    Mesh* waterMesh;
    
    Bowl(glm::vec3 pos = glm::vec3(0.0f, 0.0f, -2.0f))
        : originalPosition(pos), position(pos), inHand(false),
          fillAmount(0.0f), fillRate(0.1f), maxCapacity(1.0f), isFull(false)
    {
        cylinderMesh = Mesh::createCylinder(0.3f, 0.4f, 32);
        waterMesh = Mesh::createCylinder(0.28f, 0.01f, 32); // Thin cylinder for water surface
    }
    
    ~Bowl() {
        delete cylinderMesh;
        delete waterMesh;
    }
    
    // YOUR FILL LOGIC from droplets
    void addWater(float amount) {
        if (!isFull) {
            fillAmount += amount;
            if (fillAmount >= maxCapacity) {
                fillAmount = maxCapacity;
                isFull = true;
            }
        }
    }
    
    void empty() {
        fillAmount = 0.0f;
        isFull = false;
    }
    
    void pickUp(const glm::vec3& cameraPos, const glm::vec3& cameraFront) {
        if (!inHand) {
            inHand = true;
            updateHandPosition(cameraPos, cameraFront);
        }
    }
    
    void putDown() {
        if (inHand) {
            inHand = false;
            position = originalPosition;
        }
    }
    
    void updateHandPosition(const glm::vec3& cameraPos, const glm::vec3& cameraFront) {
        if (inHand) {
            // Position bowl in front of camera
            position = cameraPos + cameraFront * 1.5f + glm::vec3(0, -0.5f, 0);
        }
    }
    
    void render(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        
        // Bowl body
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.8f, 0.8f, 0.9f);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("isEmissive", false);
        cylinderMesh->draw();
        
        // Water inside (YOUR FILL VISUALIZATION)
        if (fillAmount > 0.0f) {
            float waterHeight = -0.2f + (fillAmount * 0.35f); // Bottom to near-top
            model = glm::mat4(1.0f);
            model = glm::translate(model, position + glm::vec3(0, waterHeight, 0));
            model = glm::scale(model, glm::vec3(1.0f, fillAmount * 20.0f, 1.0f)); // Scale height
            shader.setMat4("model", model);
            shader.setVec3("objectColor", 0.2f, 0.4f, 0.8f);
            shader.setFloat("alpha", 0.6f); // Semi-transparent
            waterMesh->draw();
            
            // YOUR RIPPLE EFFECT (simplified)
            if (fillAmount < 1.0f && fillAmount > 0.0f) {
                // Add subtle wave animation on surface
                // This matches your 2D ripple system
            }
        }
    }
    
    // Ray-bowl intersection for clicking
    bool rayIntersects(const glm::vec3& rayOrigin, const glm::vec3& rayDir, float maxDist = 10.0f) const {
        if (inHand) return false; // Can't pick up what you're holding
        
        // Cylinder intersection (simplified)
        glm::vec3 oc = rayOrigin - position;
        float radius = 0.3f;
        
        // Project to XZ plane for cylinder
        glm::vec2 ocXZ(oc.x, oc.z);
        glm::vec2 rayDirXZ(rayDir.x, rayDir.z);
        
        float a = glm::dot(rayDirXZ, rayDirXZ);
        float b = 2.0f * glm::dot(ocXZ, rayDirXZ);
        float c = glm::dot(ocXZ, ocXZ) - radius * radius;
        float discriminant = b * b - 4 * a * c;
        
        if (discriminant < 0) return false;
        
        float t = (-b - sqrt(discriminant)) / (2.0f * a);
        if (t <= 0 || t > maxDist) return false;
        
        // Check Y bounds
        float hitY = rayOrigin.y + rayDir.y * t;
        return hitY >= position.y - 0.2f && hitY <= position.y + 0.2f;
    }
    
    glm::vec3 getPosition() const {
        return position;
    }
};

#endif
