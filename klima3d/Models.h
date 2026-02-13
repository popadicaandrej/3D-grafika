#ifndef MODELS_H
#define MODELS_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"

// Remote control model (visible when bowl not in hand)
class Remote {
public:
    Mesh* bodyMesh;
    Mesh* buttonMesh;
    
    Remote() {
        bodyMesh = Mesh::createCube(0.15f);
        buttonMesh = Mesh::createCube(0.03f);
    }
    
    ~Remote() {
        delete bodyMesh;
        delete buttonMesh;
    }
    
    void render(const Shader& shader, const glm::vec3& cameraPos, const glm::vec3& cameraFront,
                const glm::vec3& cameraRight, const glm::mat4& view, const glm::mat4& projection) {
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        
        // Position remote in lower right of view
        glm::vec3 remotePos = cameraPos + cameraFront * 0.8f - cameraRight * 0.3f + glm::vec3(0, -0.4f, 0);
        
        // Remote body
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, remotePos);
        model = glm::scale(model, glm::vec3(0.5f, 1.2f, 0.2f));
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.2f, 0.2f, 0.2f);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("isEmissive", false);
        bodyMesh->draw();
        
        // Buttons
        for (int i = 0; i < 6; i++) {
            model = glm::mat4(1.0f);
            glm::vec3 buttonOffset = glm::vec3(0, 0.25f - i * 0.08f, 0.12f);
            model = glm::translate(model, remotePos + buttonOffset);
            model = glm::scale(model, glm::vec3(0.3f, 0.5f, 0.5f));
            shader.setMat4("model", model);
            shader.setVec3("objectColor", 0.5f, 0.5f, 0.5f);
            buttonMesh->draw();
        }
    }
};

// Toilet model (behind camera)
class Toilet {
public:
    Mesh* bowlMesh;
    Mesh* tankMesh;
    Mesh* seatMesh;
    
    glm::vec3 position;
    
    Toilet(glm::vec3 pos = glm::vec3(0.0f, 0.0f, 5.0f))
        : position(pos)
    {
        bowlMesh = Mesh::createCylinder(0.4f, 0.5f, 32);
        tankMesh = Mesh::createCube(0.3f);
        seatMesh = Mesh::createCylinder(0.42f, 0.05f, 32);
    }
    
    ~Toilet() {
        delete bowlMesh;
        delete tankMesh;
        delete seatMesh;
    }
    
    void render(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        
        // Bowl
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("isEmissive", false);
        bowlMesh->draw();
        
        // Tank
        model = glm::mat4(1.0f);
        model = glm::translate(model, position + glm::vec3(0, 0.5f, -0.3f));
        model = glm::scale(model, glm::vec3(1.2f, 1.5f, 0.8f));
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
        tankMesh->draw();
        
        // Seat
        model = glm::mat4(1.0f);
        model = glm::translate(model, position + glm::vec3(0, 0.3f, 0));
        shader.setMat4("model", model);
        shader.setVec3("objectColor", 0.9f, 0.9f, 0.85f);
        seatMesh->draw();
    }
    
    glm::vec3 getPosition() const {
        return position;
    }
};

#endif
