#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <chrono>
#include <thread>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include "Camera.h"
#include "Shader.h"
#include "Mesh.h"
#include "PathUtils.h"
#include "StudentOverlay.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#define STB_IMAGE_IMPLEMENTATION
#include "../2Dgrafika/include/stb_image.h"

const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1080;

Camera camera(glm::vec3(0.0f, 1.5f, 5.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

const float TARGET_FPS = 75.0f;
const std::chrono::duration<double> FRAME_DURATION(1.0 / TARGET_FPS);
float deltaTime = 0.0f;

bool depthTestEnabled = true;
bool cullFaceEnabled = true;
bool zKeyPressed = false;
bool cKeyPressed = false;
bool lKeyPressed = false;
bool oKeyPressed = false;
bool pKeyPressed = false;
bool uKeyPressed = false;
bool iKeyPressed = false;
bool kKeyPressed = false;
bool mKeyPressed = false;
bool spaceKeyPressed = false;
bool f3KeyPressed = false;
bool showDebugInfo = false;
bool remoteActive = false;
bool isPouring = false;
int leftMouseButtonPrevState = GLFW_RELEASE;

Mesh* createDisk(float radius, int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    vertices.push_back({{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 0.5f}});
    
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float x = radius * std::cos(angle);
        float y = radius * std::sin(angle);
        float u = 0.5f + 0.5f * std::cos(angle);
        float v = 0.5f + 0.5f * std::sin(angle);
        vertices.push_back({{x, y, 0.0f}, {0.0f, 0.0f, 1.0f}, {u, v}});
    }
    
    for (int i = 1; i <= segments; ++i) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }
    
    return new Mesh(vertices, indices);
}

Mesh* createWaterCylinder(float radius, float waterHeight, int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);
        
        glm::vec3 bottom = glm::vec3(radius * cosA, 0.0f, radius * sinA);
        glm::vec3 top = glm::vec3(radius * cosA, waterHeight, radius * sinA);
        
        glm::vec3 sideNormal = glm::vec3(cosA, 0.0f, sinA);
        glm::vec3 topNormal = glm::vec3(0.0f, 1.0f, 0.0f);
        
        float u = static_cast<float>(i) / static_cast<float>(segments);
        
        vertices.push_back({bottom, sideNormal, {u, 0.0f}});
        vertices.push_back({top, sideNormal, {u, 1.0f}});
    }
    
    for (int i = 0; i < segments; ++i) {
        int next = (i + 1) % (segments + 1);
        unsigned int idx0 = static_cast<unsigned int>(i * 2);
        unsigned int idx1 = static_cast<unsigned int>(next * 2);
        
        indices.push_back(idx0);
        indices.push_back(idx0 + 1);
        indices.push_back(idx1);
        indices.push_back(idx0 + 1);
        indices.push_back(idx1 + 1);
        indices.push_back(idx1);
    }
    
    unsigned int sideVertexCount = static_cast<unsigned int>((segments + 1) * 2);
    
    vertices.push_back({{0.0f, waterHeight, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f}});
    
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float x = radius * std::cos(angle);
        float z = radius * std::sin(angle);
        float u = 0.5f + 0.5f * std::cos(angle);
        float v = 0.5f + 0.5f * std::sin(angle);
        
        vertices.push_back({{x, waterHeight, z}, {0.0f, 1.0f, 0.0f}, {u, v}});
    }
    
    unsigned int topCenter = sideVertexCount;
    
    for (int i = 0; i < segments; ++i) {
        int next = (i + 1) % (segments + 1);
        indices.push_back(topCenter);
        indices.push_back(topCenter + 1 + i);
        indices.push_back(topCenter + 1 + next);
    }
    
    return new Mesh(vertices, indices);
}

Mesh* createBowl(float outerRadius, float innerRadius, float height, int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    for (int i = 0; i < segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);
        
        glm::vec3 outerBottom = glm::vec3(outerRadius * cosA, 0.0f, outerRadius * sinA);
        glm::vec3 outerNormal = glm::vec3(cosA, 0.0f, sinA);
        float u = static_cast<float>(i) / static_cast<float>(segments);
        vertices.push_back({outerBottom, outerNormal, {u, 0.0f}});
    }
    
    for (int i = 0; i < segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);
        
        glm::vec3 outerTop = glm::vec3(outerRadius * cosA, height, outerRadius * sinA);
        glm::vec3 outerNormal = glm::vec3(cosA, 0.0f, sinA);
        float u = static_cast<float>(i) / static_cast<float>(segments);
        vertices.push_back({outerTop, outerNormal, {u, 1.0f}});
    }
    
    for (int i = 0; i < segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);
        
        glm::vec3 innerBottom = glm::vec3(innerRadius * cosA, 0.0f, innerRadius * sinA);
        glm::vec3 innerNormal = glm::vec3(-cosA, 0.0f, -sinA);
        float u = static_cast<float>(i) / static_cast<float>(segments);
        vertices.push_back({innerBottom, innerNormal, {u, 0.0f}});
    }
    
    for (int i = 0; i < segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);
        
        glm::vec3 innerTop = glm::vec3(innerRadius * cosA, height, innerRadius * sinA);
        glm::vec3 innerNormal = glm::vec3(-cosA, 0.0f, -sinA);
        float u = static_cast<float>(i) / static_cast<float>(segments);
        vertices.push_back({innerTop, innerNormal, {u, 1.0f}});
    }
    
    unsigned int outerBottomBase = 0;
    unsigned int outerTopBase = static_cast<unsigned int>(segments);
    unsigned int innerBottomBase = static_cast<unsigned int>(segments * 2);
    unsigned int innerTopBase = static_cast<unsigned int>(segments * 3);
    unsigned int outerBottomBottomBase = static_cast<unsigned int>(segments * 4);
    unsigned int innerBottomBottomBase = static_cast<unsigned int>(segments * 5);
    
    for (int i = 0; i < segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);
        
        glm::vec3 outerBottom = glm::vec3(outerRadius * cosA, 0.0f, outerRadius * sinA);
        glm::vec3 bottomNormal = glm::vec3(0.0f, -1.0f, 0.0f);
        float u = static_cast<float>(i) / static_cast<float>(segments);
        vertices.push_back({outerBottom, bottomNormal, {u, 0.0f}});
    }
    
    for (int i = 0; i < segments; ++i) {
        float angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);
        
        glm::vec3 innerBottom = glm::vec3(innerRadius * cosA, 0.0f, innerRadius * sinA);
        glm::vec3 bottomNormal = glm::vec3(0.0f, -1.0f, 0.0f);
        float u = static_cast<float>(i) / static_cast<float>(segments);
        vertices.push_back({innerBottom, bottomNormal, {u, 0.0f}});
    }
    
    glm::vec3 innerBottomCenter = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 innerBottomCenterNormal = glm::vec3(0.0f, 1.0f, 0.0f);
    unsigned int innerBottomCenterIndex = static_cast<unsigned int>(vertices.size());
    vertices.push_back({innerBottomCenter, innerBottomCenterNormal, {0.5f, 0.5f}});
    
    for (int i = 0; i < segments; ++i) {
        int next = (i + 1) % segments;
        
        unsigned int ob0 = outerBottomBase + static_cast<unsigned int>(i);
        unsigned int ob1 = outerBottomBase + static_cast<unsigned int>(next);
        unsigned int ot0 = outerTopBase + static_cast<unsigned int>(i);
        unsigned int ot1 = outerTopBase + static_cast<unsigned int>(next);
        
        indices.push_back(ob0);
        indices.push_back(ob1);
        indices.push_back(ot1);
        indices.push_back(ob0);
        indices.push_back(ot1);
        indices.push_back(ot0);
    }
    
    for (int i = 0; i < segments; ++i) {
        int next = (i + 1) % segments;
        
        unsigned int ib0 = innerBottomBase + static_cast<unsigned int>(i);
        unsigned int ib1 = innerBottomBase + static_cast<unsigned int>(next);
        unsigned int it0 = innerTopBase + static_cast<unsigned int>(i);
        unsigned int it1 = innerTopBase + static_cast<unsigned int>(next);
        
        indices.push_back(ib0);
        indices.push_back(it1);
        indices.push_back(ib1);
        indices.push_back(ib0);
        indices.push_back(it0);
        indices.push_back(it1);
    }
    
    for (int i = 0; i < segments; ++i) {
        int next = (i + 1) % segments;
        
        unsigned int ob0 = outerBottomBottomBase + static_cast<unsigned int>(i);
        unsigned int ob1 = outerBottomBottomBase + static_cast<unsigned int>(next);
        unsigned int ib0 = innerBottomBottomBase + static_cast<unsigned int>(i);
        unsigned int ib1 = innerBottomBottomBase + static_cast<unsigned int>(next);
        
        indices.push_back(ob0);
        indices.push_back(ib1);
        indices.push_back(ob1);
        indices.push_back(ob0);
        indices.push_back(ib0);
        indices.push_back(ib1);
    }
    
    for (int i = 0; i < segments; ++i) {
        int next = (i + 1) % segments;
        
        unsigned int ib0 = innerBottomBase + static_cast<unsigned int>(i);
        unsigned int ib1 = innerBottomBase + static_cast<unsigned int>(next);
        
        indices.push_back(innerBottomCenterIndex);
        indices.push_back(ib0);
        indices.push_back(ib1);
    }
    
    return new Mesh(vertices, indices);
}

struct Renderable {
    Mesh* mesh;
    glm::vec3 objectColor;
    glm::vec3 localPosition;
    glm::vec3 scale;
    
    glm::mat4 getModelMatrix(const glm::mat4& parentModel) const {
        glm::mat4 model = parentModel;
        model = glm::translate(model, localPosition);
        model = glm::scale(model, scale);
        return model;
    }
};

struct Ray {
    glm::vec3 origin;
    glm::vec3 dir;
};

struct Droplet {
    glm::vec3 position;
    glm::vec3 velocity;
    float radius;
    float age;
    bool alive;
    
    Droplet()
        : position(0.0f)
        , velocity(0.0f)
        , radius(0.01f)
        , age(0.0f)
        , alive(true)
    {}
};

struct ACState {
    bool isOn;
    bool sleepMode;
    float temperature;
    float targetTemperature;
    int desiredTemp;
    bool initialized;
    double lastTime;
    double sleepStartTime;
    float ventOpenProgress;
    double lastParticleSpawn;
    bool upKeyPressed;
    bool downKeyPressed;
    float basinFill;
    float basinMax;
    bool basinFull;
    bool isHoldingBowl;
    glm::vec3 basinHomePos;
    bool spaceDebounce;
    bool bowlEmptied;
    
    ACState()
        : isOn(false)
        , sleepMode(false)
        , temperature(30.0f)
        , targetTemperature(24.0f)
        , desiredTemp(24)
        , initialized(false)
        , lastTime(0.0)
        , sleepStartTime(0.0)
        , ventOpenProgress(0.0f)
        , lastParticleSpawn(0.0)
        , upKeyPressed(false)
        , downKeyPressed(false)
        , basinFill(0.0f)
        , basinMax(0.4f)
        , basinFull(false)
        , isHoldingBowl(false)
        , basinHomePos(0.0f)
        , spaceDebounce(false)
        , bowlEmptied(false)
    {}
};

class ACModel {
private:
    glm::vec3 position;
    glm::vec3 scale;
    
    Mesh* bodyMesh;
    Mesh* flapMesh;
    Mesh* ledMesh;
    Mesh* screenMesh;
    
    Renderable body;
    Renderable flap;
    Renderable led;
    Renderable screen1;
    Renderable screen2;
    Renderable screen3;
    
    float flapCenterY3D;
    float flapHeight3D;
    
public:
    glm::vec3 getOutletPosition() const {
        const float BodyWidth3D = 1.8f;
        const float BodyHeight3D = 0.35f;
        const float BodyDepth3D = 0.25f;
        float unitY = BodyHeight3D / 0.3f;
        float bodyDepthFront = (BodyDepth3D * 0.5f) + 0.01f;
        float outletY = flapCenterY3D - flapHeight3D * 0.5f - 0.01f;
        glm::vec3 localOutlet = glm::vec3(0.0f, outletY, bodyDepthFront);
        return position + localOutlet;
    }
    
    ACModel() 
        : position(glm::vec3(0.0f, 2.0f, -3.0f))
        , scale(glm::vec3(1.8f, 0.35f, 0.25f))
        , bodyMesh(Mesh::createCube(1.0f))
        , flapMesh(Mesh::createCube(1.0f))
        , ledMesh(createDisk(1.0f, 16))
        , screenMesh(Mesh::createCube(1.0f))
        , body{bodyMesh, glm::vec3(0.9f, 0.9f, 0.9f), glm::vec3(0.0f), glm::vec3(1.0f)}
    {
        float unitX = scale.x / 0.8f;
        float unitY = scale.y / 0.3f;
        
        float bodyDepthFront = (scale.z * 0.5f) + 0.01f;
        float smallDepth = 0.02f;
        
        float flapWidth3D = 0.7f * unitX;
        float initialFlapHeight3D = 0.03f * unitY;
        float flapTopY3D = -0.15f * unitY;
        float initialFlapCenterY3D = flapTopY3D - initialFlapHeight3D * 0.5f;
        
        flap = Renderable{flapMesh, glm::vec3(0.7f, 0.7f, 0.75f), glm::vec3(0.0f, initialFlapCenterY3D, bodyDepthFront), glm::vec3(flapWidth3D, initialFlapHeight3D, smallDepth)};
        
        float ledX3D = 0.35f * unitX;
        float ledY3D = 0.12f * unitY;
        float ledRadius3D = 0.02f * unitX;
        
        led = Renderable{ledMesh, glm::vec3(0.15f, 0.0f, 0.0f), glm::vec3(ledX3D, ledY3D, bodyDepthFront), glm::vec3(ledRadius3D, ledRadius3D, 1.0f)};
        
        float klimaRightEdge3D = (scale.x * 0.5f);
        float screenWidth1_3D = 0.10f * unitX;
        float screenWidth2_3D = 0.10f * unitX;
        float screenWidth3_3D = 0.06f * unitX;
        float screenHeight3D = 0.05f * unitY;
        float gap3D = 0.11f * unitX;
        float margin3D = 0.01f * unitX;
        
        float totalWidth3D = screenWidth1_3D + gap3D + screenWidth2_3D + gap3D + screenWidth3_3D;
        float screenStartX3D = klimaRightEdge3D - totalWidth3D - margin3D;
        
        float screen1CenterX3D = screenStartX3D + screenWidth1_3D * 0.5f;
        float screen2CenterX3D = screen1CenterX3D + screenWidth1_3D * 0.5f + gap3D + screenWidth2_3D * 0.5f;
        float screen3CenterX3D = screen2CenterX3D + screenWidth2_3D * 0.5f + gap3D + screenWidth3_3D * 0.5f;
        
        float screenCenterY3D = 0.05f * unitY;
        
        screen1 = Renderable{screenMesh, glm::vec3(0.05f, 0.05f, 0.05f), glm::vec3(screen1CenterX3D, screenCenterY3D, bodyDepthFront), glm::vec3(screenWidth1_3D, screenHeight3D, 0.02f)};
        screen2 = Renderable{screenMesh, glm::vec3(0.05f, 0.05f, 0.05f), glm::vec3(screen2CenterX3D, screenCenterY3D, bodyDepthFront), glm::vec3(screenWidth2_3D, screenHeight3D, 0.02f)};
        screen3 = Renderable{screenMesh, glm::vec3(0.05f, 0.05f, 0.05f), glm::vec3(screen3CenterX3D, screenCenterY3D, bodyDepthFront), glm::vec3(screenWidth3_3D, screenHeight3D, 0.02f)};
        
        flapCenterY3D = initialFlapCenterY3D;
        flapHeight3D = initialFlapHeight3D;
    }
    
    void ApplyState(const ACState& state) {
        const float BodyWidth3D = 1.8f;
        const float BodyHeight3D = 0.35f;
        
        float unitX = BodyWidth3D / 0.8f;
        float unitY = BodyHeight3D / 0.3f;
        
        if (state.isOn && !state.basinFull) {
            led.objectColor = glm::vec3(0.0f, 1.0f, 0.0f);
        }
        else {
            led.objectColor = glm::vec3(1.0f, 0.0f, 0.0f);
        }
        
        glm::vec3 screenColor = state.isOn ? glm::vec3(0.0f, 0.0f, 0.0f) : glm::vec3(0.2f, 0.2f, 0.2f);
        screen1.objectColor = screenColor;
        screen2.objectColor = screenColor;
        screen3.objectColor = screenColor;
        
        float closedHeight = 0.03f;
        float openHeight = 0.08f;
        float currentHeight = closedHeight + state.ventOpenProgress * (openHeight - closedHeight);
        float currentHeight3D = currentHeight * unitY;
        
        float flapTopY3D = -0.15f * unitY;
        flapCenterY3D = flapTopY3D - currentHeight3D * 0.5f;
        flapHeight3D = currentHeight3D;
        
        float bodyDepthFront = (scale.z * 0.5f) + 0.01f;
        flap.localPosition = glm::vec3(0.0f, flapCenterY3D, bodyDepthFront);
        float flapWidth = 0.7f * unitX;
        float partDepth = 0.02f;
        flap.scale = glm::vec3(flapWidth, flapHeight3D, partDepth);
    }
    
    void Draw(Shader& shader, const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, GLuint screen1Texture, GLuint screen2Texture, GLuint screen3Texture) {
        glm::mat4 root = glm::mat4(1.0f);
        root = glm::translate(root, position);
        
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("viewPos", viewPos);
        shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
        shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
        shader.setBool("ledEnabled", false);
        shader.setBool("useTexture", false);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("isEmissive", false);
        
        const float BodyWidth3D = 1.8f;
        const float BodyHeight3D = 0.35f;
        const float BodyDepth3D = 0.25f;
        
        glm::mat4 bodyModel = root;
        bodyModel = glm::scale(bodyModel, glm::vec3(BodyWidth3D, BodyHeight3D, BodyDepth3D));
        shader.setMat4("model", bodyModel);
        shader.setVec3("objectColor", body.objectColor);
        body.mesh->draw();
        
        float unitX = BodyWidth3D / 0.8f;
        float unitY = BodyHeight3D / 0.3f;
        
        float frontZ = (BodyDepth3D * 0.5f) + 0.005f;
        
        glm::mat4 flapModel = root;
        flapModel = glm::translate(flapModel, flap.localPosition);
        flapModel = glm::scale(flapModel, flap.scale);
        
        shader.setMat4("model", flapModel);
        shader.setVec3("objectColor", 0.1f, 0.1f, 0.1f);
        flap.mesh->draw();
        
        float ledX = 0.35f * unitX;
        float ledY = 0.12f * unitY;
        float ledRadius = 0.02f * unitX;
        
        float ledFrontZ = (BodyDepth3D * 0.5f) + 0.006f;
        
        glm::mat4 ledModel = root;
        ledModel = glm::translate(ledModel, glm::vec3(ledX, ledY, ledFrontZ));
        ledModel = glm::scale(ledModel, glm::vec3(ledRadius, ledRadius, 1.0f));
        shader.setMat4("model", ledModel);
        shader.setVec3("objectColor", led.objectColor);
        led.mesh->draw();
        
        float klimaRightEdge = BodyWidth3D * 0.5f;
        
        float w1 = 0.10f * unitX;
        float w2 = 0.10f * unitX;
        float w3 = 0.06f * unitX;
        float h = 0.05f * unitY;
        
        float gap = 0.11f * unitX;
        float margin = 0.01f * unitX;
        
        float totalW = w1 + gap + w2 + gap + w3;
        float startX = klimaRightEdge - totalW - margin;
        
        float c1 = startX + w1 * 0.5f;
        float c2 = c1 + w1 * 0.5f + gap + w2 * 0.5f;
        float c3 = c2 + w2 * 0.5f + gap + w3 * 0.5f;
        
        float centerY = 0.05f * unitY;
        float partDepth = 0.02f;
        
        glm::mat4 screen1Model = root;
        screen1Model = glm::translate(screen1Model, glm::vec3(c1, centerY, frontZ));
        screen1Model = glm::scale(screen1Model, glm::vec3(w1, h, partDepth));
        shader.setMat4("model", screen1Model);
        shader.setBool("useTexture", false);
        shader.setVec3("objectColor", screen1.objectColor);
        screen1.mesh->draw();
        GLboolean prevDepthTest;
        glGetBooleanv(GL_DEPTH_TEST, &prevDepthTest);
        GLboolean prevBlend;
        glGetBooleanv(GL_BLEND, &prevBlend);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        shader.setBool("useTexture", true);
        shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
        shader.setFloat("alpha", 1.0f);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, screen1Texture);
        shader.setInt("textureSampler", 0);
        screen1.mesh->draw();
        shader.setBool("useTexture", false);
        if (prevDepthTest) glEnable(GL_DEPTH_TEST);
        if (!prevBlend) glDisable(GL_BLEND);
        
        glm::mat4 screen2Model = root;
        screen2Model = glm::translate(screen2Model, glm::vec3(c2, centerY, frontZ));
        screen2Model = glm::scale(screen2Model, glm::vec3(w2, h, partDepth));
        shader.setMat4("model", screen2Model);
        shader.setBool("useTexture", false);
        shader.setVec3("objectColor", screen2.objectColor);
        screen2.mesh->draw();
        GLboolean prevDepthTest2;
        glGetBooleanv(GL_DEPTH_TEST, &prevDepthTest2);
        GLboolean prevBlend2;
        glGetBooleanv(GL_BLEND, &prevBlend2);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        shader.setBool("useTexture", true);
        shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
        shader.setFloat("alpha", 1.0f);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, screen2Texture);
        shader.setInt("textureSampler", 0);
        screen2.mesh->draw();
        shader.setBool("useTexture", false);
        if (prevDepthTest2) glEnable(GL_DEPTH_TEST);
        if (!prevBlend2) glDisable(GL_BLEND);
        
        glm::mat4 screen3Model = root;
        screen3Model = glm::translate(screen3Model, glm::vec3(c3, centerY, frontZ));
        screen3Model = glm::scale(screen3Model, glm::vec3(w3, h, partDepth));
        shader.setMat4("model", screen3Model);
        shader.setBool("useTexture", false);
        shader.setVec3("objectColor", screen3.objectColor);
        screen3.mesh->draw();
        GLboolean prevDepthTest3;
        glGetBooleanv(GL_DEPTH_TEST, &prevDepthTest3);
        GLboolean prevBlend3;
        glGetBooleanv(GL_BLEND, &prevBlend3);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        shader.setBool("useTexture", true);
        shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
        shader.setFloat("alpha", 1.0f);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, screen3Texture);
        shader.setInt("textureSampler", 0);
        screen3.mesh->draw();
        shader.setBool("useTexture", false);
        if (prevDepthTest3) glEnable(GL_DEPTH_TEST);
        if (!prevBlend3) glDisable(GL_BLEND);
    }
    
    ~ACModel() {
        delete bodyMesh;
        delete flapMesh;
        delete ledMesh;
        delete screenMesh;
    }
};

GLuint generateTemperatureTexture(int temp) {
    const int width = 128;
    const int height = 64;
    std::vector<unsigned char> pixels(width * height * 4);
    
    for (int i = 0; i < width * height * 4; i += 4) {
        pixels[i] = 0;
        pixels[i + 1] = 0;
        pixels[i + 2] = 0;
        pixels[i + 3] = 0;
    }
    
    std::string text = std::to_string(temp);
    int charSize = 12;
    int charWidth = charSize * 2 + 4;
    
    int textWidth = 0;
    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] == '-') {
            textWidth += charSize;
        } else {
            textWidth += charWidth;
        }
    }
    
    int textX = (width - textWidth) / 2;
    int textY = (height - charSize * 3) / 2;
    
    auto setPixel = [&](int x, int y, unsigned char r, unsigned char g, unsigned char b) {
        if (x < 0 || x >= width || y < 0 || y >= height) return;
        int py = height - 1 - y;
        int idx = ((py * width) + x) * 4;
        pixels[idx] = r;
        pixels[idx + 1] = g;
        pixels[idx + 2] = b;
        pixels[idx + 3] = 255;
    };
    
    auto drawDigit = [&](int d, int startX, int startY, int size) {
        int w = size * 2;
        int h = size * 3;
        int thick = (std::max)(2, size / 6);
        
        if (d == 0) {
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + t, startY + y, 255, 255, 255);
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 1) {
            for (int y = 0; y < h; y++) {
                for (int x = w/2 - thick/2; x < w/2 + thick/2; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 2) {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h/2; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + t, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 3) {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 4) {
            for (int y = 0; y < h/2; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 5) {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h/2; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 6) {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 7) {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 8) {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + t, startY + y, 255, 255, 255);
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        } else if (d == 9) {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + t, startY + y, 255, 255, 255);
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h/2; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        }
    };
    
    int currentX = textX;
    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] == '-') {
            for (int y = charSize * 3 / 2 - 1; y < charSize * 3 / 2 + 1; y++) {
                for (int x = 0; x < charSize; x++) {
                    setPixel(currentX + x, textY + y, 255, 255, 255);
                }
            }
            currentX += charSize;
        } else if (text[i] >= '0' && text[i] <= '9') {
            drawDigit(text[i] - '0', currentX, textY, charSize);
            currentX += charWidth;
        }
    }
    
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    
    return textureID;
}

GLuint generateIconTexture(int iconType) {
    const int width = 128;
    const int height = 64;
    std::vector<unsigned char> pixels(width * height * 4);
    
    for (int i = 0; i < width * height * 4; i += 4) {
        pixels[i] = 0;
        pixels[i + 1] = 0;
        pixels[i + 2] = 0;
        pixels[i + 3] = 0;
    }
    
    auto setPixel = [&](int x, int y, unsigned char r, unsigned char g, unsigned char b) {
        if (x < 0 || x >= width || y < 0 || y >= height) return;
        int py = height - 1 - y;
        int idx = ((py * width) + x) * 4;
        pixels[idx] = r;
        pixels[idx + 1] = g;
        pixels[idx + 2] = b;
        pixels[idx + 3] = 255;
    };
    
    int centerX = width / 2;
    int centerY = height / 2;
    int size = 20;
    
    if (iconType == 0) {
        for (int y = centerY - size; y <= centerY + size; y++) {
            for (int x = centerX - size; x <= centerX + size; x++) {
                int dx = x - centerX;
                int dy = y - centerY;
                float dist = std::sqrt(static_cast<float>(dx * dx + dy * dy));
                if (dist < size * 0.3f && dist > size * 0.1f) {
                    setPixel(x, y, 255, 255, 255);
                }
                if (std::abs(dx) < 3 && dy > size * 0.2f && dy < size * 0.6f) {
                    setPixel(x, y, 255, 255, 255);
                }
            }
        }
    } else if (iconType == 1) {
        for (int i = 0; i < 6; i++) {
            float angle = static_cast<float>(i) * static_cast<float>(M_PI) / 3.0f;
            int x1 = centerX + static_cast<int>(size * 0.3f * std::cos(angle));
            int y1 = centerY + static_cast<int>(size * 0.3f * std::sin(angle));
            int x2 = centerX + static_cast<int>(size * 0.7f * std::cos(angle));
            int y2 = centerY + static_cast<int>(size * 0.7f * std::sin(angle));
            for (int t = -2; t <= 2; t++) {
                setPixel(x1 + t, y1, 255, 255, 255);
                setPixel(x1, y1 + t, 255, 255, 255);
                setPixel(x2 + t, y2, 255, 255, 255);
                setPixel(x2, y2 + t, 255, 255, 255);
            }
        }
        for (int x = centerX - 3; x <= centerX + 3; x++) {
            for (int y = centerY - 3; y <= centerY + 3; y++) {
                setPixel(x, y, 255, 255, 255);
            }
        }
    } else {
        int checkSize = static_cast<int>(size * 0.6f);
        int x1 = centerX - checkSize / 3;
        int y1 = centerY;
        int x2 = centerX;
        int y2 = centerY + checkSize / 3;
        int x3 = centerX + checkSize / 2;
        int y3 = centerY - checkSize / 3;
        for (int t = -2; t <= 2; t++) {
            for (int i = x1; i <= x2; i++) {
                float ratio = static_cast<float>(i - x1) / (x2 - x1);
                int y = y1 + static_cast<int>((y2 - y1) * ratio);
                setPixel(i, y + t, 255, 255, 255);
            }
            for (int i = x2; i <= x3; i++) {
                float ratio = static_cast<float>(i - x2) / (x3 - x2);
                int y = y2 + static_cast<int>((y3 - y2) * ratio);
                setPixel(i, y + t, 255, 255, 255);
            }
        }
    }
    
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    
    return textureID;
}

void updateTemperature(ACState& state, double currentTime, float deltaTime) {
    if (!state.initialized) {
        state.temperature = 30.0f;
        state.initialized = true;
        return;
    }
    
    if (state.sleepMode && state.isOn) {
        double sleepElapsed = currentTime - state.sleepStartTime;
        if (sleepElapsed >= 10.0) {
            return;
        }
        else {
            state.targetTemperature = 25.0f;
            if (state.temperature < 25.0f) {
                state.temperature += 0.3f * deltaTime;
                if (state.temperature > 25.0f)
                    state.temperature = 25.0f;
            }
            if (state.temperature < -10.0f)
                state.temperature = -10.0f;
            if (state.temperature > 40.0f)
                state.temperature = 40.0f;
        }
    }
    else if (state.isOn) {
        float targetTemp = static_cast<float>(state.desiredTemp);
        if (state.temperature > targetTemp) {
            state.temperature -= 1.0f * deltaTime;
            if (state.temperature < targetTemp)
                state.temperature = targetTemp;
        }
        else if (state.temperature < targetTemp) {
            state.temperature += 1.0f * deltaTime;
            if (state.temperature > targetTemp)
                state.temperature = targetTemp;
        }
        
        if (state.temperature < -10.0f)
            state.temperature = -10.0f;
        if (state.temperature > 40.0f)
            state.temperature = 40.0f;
    }
}

void spawnDroplet(std::vector<Droplet>& droplets, const glm::vec3& emitterPos, float jitterAmount, float radius) {
    Droplet droplet;
    droplet.position = emitterPos;
    
    float jitterX = (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) - 0.5f) * 2.0f * jitterAmount;
    float jitterZ = (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) - 0.5f) * 2.0f * jitterAmount;
    
    droplet.velocity = glm::vec3(jitterX, -1.5f, jitterZ);
    droplet.radius = radius;
    droplet.age = 0.0f;
    droplet.alive = true;
    
    droplets.push_back(droplet);
}

void updateDroplets(std::vector<Droplet>& droplets, float deltaTime, float maxAge, float worldYThreshold,
                    const glm::vec2& bowlCenter, float bowlInnerRadius, float bowlTopY, float bowlBottomY,
                    ACState& acState, float groundY, const glm::vec3& gravity, float waterIncrementPerDrop) {
    
    for (auto& droplet : droplets) {
        if (!droplet.alive) continue;
        
        droplet.velocity += gravity * deltaTime;
        droplet.position += droplet.velocity * deltaTime;
        droplet.age += deltaTime;
        
        float dropletBottomY = droplet.position.y - droplet.radius;
        float dropletTopY = droplet.position.y + droplet.radius;
        
        if (droplet.position.y >= bowlBottomY && droplet.position.y <= bowlTopY) {
            glm::vec2 dropletPos2D(droplet.position.x, droplet.position.z);
            float distToCenter = glm::length(dropletPos2D - bowlCenter);
            
            if (distToCenter < bowlInnerRadius) {
                droplet.alive = false;
                acState.basinFill += waterIncrementPerDrop;
                if (acState.basinFill > acState.basinMax) {
                    acState.basinFill = acState.basinMax;
                }
                continue;
            }
        }
        
        if (droplet.position.y < worldYThreshold) {
            droplet.alive = false;
            continue;
        }
        
        if (droplet.age >= maxAge) {
            droplet.alive = false;
            continue;
        }
    }
    
    droplets.erase(
        std::remove_if(droplets.begin(), droplets.end(),
            [](const Droplet& d) { return !d.alive; }),
        droplets.end()
    );
}

void updateACState(ACState& state, double currentTime, float deltaTime) {
    if (!state.isOn) {
        remoteActive = false;
        isPouring = false;
    }
    
    state.basinFull = (state.basinFill >= state.basinMax);
    
    if (state.basinFull) {
        state.isOn = false;
    }
    
    if (state.sleepMode && state.isOn) {
        double sleepElapsed = currentTime - state.sleepStartTime;
        if (sleepElapsed >= 10.0) {
            state.sleepMode = false;
            state.isOn = false;
        }
    }
    
    if (state.desiredTemp < -10) state.desiredTemp = -10;
    if (state.desiredTemp > 40) state.desiredTemp = 40;
    
    updateTemperature(state, currentTime, deltaTime);
    
    if (state.isOn && !state.basinFull) {
        state.ventOpenProgress += deltaTime * 0.5f;
        if (state.ventOpenProgress > 1.0f)
            state.ventOpenProgress = 1.0f;
    }
    else {
        state.ventOpenProgress -= deltaTime * 0.5f;
        if (state.ventOpenProgress < 0.0f)
            state.ventOpenProgress = 0.0f;
    }
}

bool IntersectRaySphere(const Ray& r, const glm::vec3& center, float radius, float& tHit) {
    glm::vec3 oc = r.origin - center;
    float a = glm::dot(r.dir, r.dir);
    float b = 2.0f * glm::dot(r.dir, oc);
    float c = glm::dot(oc, oc) - radius * radius;
    
    float discriminant = b * b - 4.0f * a * c;
    
    if (discriminant < 0.0f) {
        return false;
    }
    
    float sqrtD = std::sqrt(discriminant);
    float t0 = (-b - sqrtD) / (2.0f * a);
    float t1 = (-b + sqrtD) / (2.0f * a);
    
    if (t0 > t1) {
        float temp = t0;
        t0 = t1;
        t1 = temp;
    }
    
    if (t1 < 0.0f) {
        return false;
    }
    
    tHit = (t0 < 0.0f) ? t1 : t0;
    return true;
}

bool IntersectRayAABB(const Ray& r, const glm::vec3& bmin, const glm::vec3& bmax, float& tHit) {
    float tNear = -1e30f;
    float tFar = 1e30f;
    
    for (int i = 0; i < 3; ++i) {
        if (std::abs(r.dir[i]) < 1e-6f) {
            if (r.origin[i] < bmin[i] || r.origin[i] > bmax[i]) {
                return false;
            }
        }
        else {
            float invDir = 1.0f / r.dir[i];
            float t1 = (bmin[i] - r.origin[i]) * invDir;
            float t2 = (bmax[i] - r.origin[i]) * invDir;
            
            if (t1 > t2) {
                float temp = t1;
                t1 = t2;
                t2 = temp;
            }
            
            if (t1 > tNear) tNear = t1;
            if (t2 < tFar) tFar = t2;
            
            if (tNear > tFar) {
                return false;
            }
        }
    }
    
    if (tFar < 0.0f) {
        return false;
    }
    
    tHit = (tNear >= 0.0f) ? tNear : tFar;
    return true;
}

Ray getScreenRay(GLFWwindow* window, const Camera& camera, float aspect) {
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    
    double xpos = static_cast<double>(width) * 0.5;
    double ypos = static_cast<double>(height) * 0.5;
    
    float x = (2.0f * static_cast<float>(xpos)) / static_cast<float>(width) - 1.0f;
    float y = 1.0f - (2.0f * static_cast<float>(ypos)) / static_cast<float>(height);
    
    glm::vec4 rayClipNear = glm::vec4(x, y, -1.0f, 1.0f);
    glm::vec4 rayClipFar = glm::vec4(x, y, 1.0f, 1.0f);
    
    glm::mat4 projection = camera.getProjectionMatrix(aspect);
    glm::mat4 view = camera.getViewMatrix();
    
    glm::mat4 invProjection = glm::inverse(projection);
    glm::mat4 invView = glm::inverse(view);
    
    glm::vec4 rayEyeNear = invProjection * rayClipNear;
    rayEyeNear /= rayEyeNear.w;
    
    glm::vec4 rayEyeFar = invProjection * rayClipFar;
    rayEyeFar /= rayEyeFar.w;
    
    glm::vec4 rayWorldNear4 = invView * glm::vec4(rayEyeNear.x, rayEyeNear.y, rayEyeNear.z, 1.0f);
    glm::vec4 rayWorldFar4 = invView * glm::vec4(rayEyeFar.x, rayEyeFar.y, rayEyeFar.z, 1.0f);
    
    glm::vec3 rayWorldNear = glm::vec3(rayWorldNear4) / rayWorldNear4.w;
    glm::vec3 rayWorldFar = glm::vec3(rayWorldFar4) / rayWorldFar4.w;
    
    glm::vec3 rayOrigin = camera.position;
    glm::vec3 rayDir = glm::normalize(rayWorldFar - rayWorldNear);
    
    return {rayOrigin, rayDir};
}

void drawToilet(Shader& shader, const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, Mesh* cubeMesh, Mesh* cylinderMesh) {
    glm::vec3 toiletPosition = glm::vec3(0.0f, 0.0f, -5.5f);
    glm::mat4 toiletBase = glm::mat4(1.0f);
    toiletBase = glm::translate(toiletBase, toiletPosition);
    
    shader.use();
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setVec3("viewPos", viewPos);
    shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
    shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
    shader.setBool("ledEnabled", false);
    shader.setBool("useTexture", false);
    shader.setFloat("alpha", 1.0f);
    shader.setBool("isEmissive", false);
    
    glm::mat4 baseModel = toiletBase;
    baseModel = glm::scale(baseModel, glm::vec3(0.4f, 0.15f, 0.5f));
    baseModel = glm::translate(baseModel, glm::vec3(0.0f, -0.5f, 0.0f));
    shader.setMat4("model", baseModel);
    shader.setVec3("objectColor", 0.95f, 0.95f, 0.95f);
    cubeMesh->draw();
    
    glm::mat4 bowlModel = toiletBase;
    bowlModel = glm::translate(bowlModel, glm::vec3(0.0f, 0.25f, 0.0f));
    bowlModel = glm::scale(bowlModel, glm::vec3(0.35f, 0.25f, 0.4f));
    shader.setMat4("model", bowlModel);
    shader.setVec3("objectColor", 0.98f, 0.98f, 0.98f);
    cubeMesh->draw();
    
    glm::mat4 tankModel = toiletBase;
    tankModel = glm::translate(tankModel, glm::vec3(0.0f, 0.7f, -0.15f));
    tankModel = glm::scale(tankModel, glm::vec3(0.3f, 0.4f, 0.25f));
    shader.setMat4("model", tankModel);
    shader.setVec3("objectColor", 0.95f, 0.95f, 0.95f);
    cubeMesh->draw();
}

glm::vec3 getToiletBoundingBoxMin() {
    return glm::vec3(-0.4f, -0.15f, -5.5f - 0.5f);
}

glm::vec3 getToiletBoundingBoxMax() {
    return glm::vec3(0.4f, 1.1f, -5.5f + 0.5f);
}

GLuint loadTexture(const std::string& path) {
    GLuint textureID;
    glGenTextures(1, &textureID);
    
    int width, height, nrChannels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 4);
    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 1) format = GL_RED;
        else if (nrChannels == 3) format = GL_RGB;
        else if (nrChannels == 4) format = GL_RGBA;
        
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        stbi_image_free(data);
    } else {
        glDeleteTextures(1, &textureID);
        textureID = 0;
    }
    
    return textureID;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "AC 3D Simulation", monitor, NULL);
    
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    
    std::string assetsDir = getAssetsDirectory();
    std::string vertexPath = assetsDir + "\\shader.vert";
    std::string fragmentPath = assetsDir + "\\shader.frag";
    
    Shader shader(vertexPath.c_str(), fragmentPath.c_str(), true);
    
    
    ACModel acModel;
    
    const float bowlOuterRadius = 0.25f;
    const float bowlInnerRadius = 0.20f;
    const float bowlHeight = 0.15f;
    const float bowlWallThickness = bowlOuterRadius - bowlInnerRadius;
    const float bowlY = 1.5f;
    const glm::vec3 bowlColor = glm::vec3(0.8f, 0.7f, 0.6f);
    
    const float waterRadius = bowlInnerRadius * 0.95f;
    const float waterZOffset = 0.001f;
    const float waterYOffset = 0.002f;
    const float waterMinHeight = 0.0f;
    const float waterMaxHeight = bowlHeight;
    const glm::vec3 waterColor = glm::vec3(0.2f, 0.4f, 0.8f);
    
    Mesh* bowlMesh = createBowl(bowlOuterRadius, bowlInnerRadius, bowlHeight, 32);
    Mesh* waterMesh = createWaterCylinder(waterRadius, waterMaxHeight, 32);
    Mesh* dropletMesh = Mesh::createSphere(1.0f, 16, 8);
    Mesh* debugMarkerMesh = Mesh::createCube(0.05f);
    
    std::string remoteTexturePath = assetsDir + "\\remote.png";
    GLuint remoteTexture = loadTexture(remoteTexturePath);
    std::string cursorTexturePath = "..\\2Dgrafika\\assets\\remote.png";
    GLuint cursorTexture = 0;
    int cursorWidth, cursorHeight, cursorChannels;
    unsigned char* cursorData = stbi_load(cursorTexturePath.c_str(), &cursorWidth, &cursorHeight, &cursorChannels, 4);
    if (cursorData) {
        for (int i = 0; i < cursorWidth * cursorHeight; i++) {
            int idx = i * 4;
            unsigned char r = cursorData[idx];
            unsigned char g = cursorData[idx + 1];
            unsigned char b = cursorData[idx + 2];
            unsigned char a = cursorData[idx + 3];
            
            if (a == 255 && r > 240 && g > 240 && b > 240) {
                cursorData[idx + 3] = 0;
            }
        }
        
        glGenTextures(1, &cursorTexture);
        glBindTexture(GL_TEXTURE_2D, cursorTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, cursorWidth, cursorHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, cursorData);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(cursorData);
    }
    
    Mesh* cursorQuad = Mesh::createQuad();
    Mesh* remoteMesh = Mesh::createCube(1.0f);
    glm::vec3 remotePosition = glm::vec3(2.0f, 0.1f, -2.0f);
    glm::vec3 remoteScale = glm::vec3(0.15f, 0.05f, 0.25f);
    
    Mesh* toiletCubeMesh = Mesh::createCube(1.0f);
    Mesh* toiletCylinderMesh = Mesh::createCylinder(1.0f, 1.0f, 32);
    
    Mesh* screenTextQuad = Mesh::createQuad();
    GLuint screen1Texture = generateTemperatureTexture(24);
    int lastDesiredTemp = 24;
    GLuint screen2Texture = generateTemperatureTexture(30);
    int lastTemperature = 30;
    GLuint screen3Texture = generateIconTexture(2);
    int lastIconType = 2;
    
    ACState acState;
    acState.basinFill = 0.0f;
    acState.lastTime = glfwGetTime();
    
    StudentOverlay studentOverlay("Andrej", "Popadic", "RA/145/2021");
    
    glm::vec3 acOutletWorldInit = acModel.getOutletPosition();
    acState.basinHomePos = glm::vec3(acOutletWorldInit.x, bowlY, acOutletWorldInit.z);
    
    glm::vec3 cameraInitialForward = camera.front;
    
    struct Phase6Params {
        float spawnInterval = 0.05f;
        glm::vec3 gravity = glm::vec3(0.0f, -9.81f, 0.0f);
        int maxDroplets = 200;
        float dropletRadius = 0.01f;
        float waterIncrementPerDrop = 0.004f;
    };
    Phase6Params phase6Params;
    
    struct Phase7Params {
        float holdForwardOffset = 0.6f;
        float holdRightOffset = 0.2f;
        float holdUpOffset = -0.25f;
        float remoteForwardOffset = 0.6f;
        float remoteRightOffset = 0.25f;
        float remoteUpOffset = -0.2f;
    };
    Phase7Params phase7Params;
    
    std::vector<Droplet> droplets;
    const float dropletMaxAge = 10.0f;
    const float dropletWorldYThreshold = -5.0f;
    const float groundY = 0.0f;
    bool dropletsEnabled = true;
    
    const float dropletJitterAmount = bowlInnerRadius * 0.25f;
    const float ventOpenThreshold = 0.2f;
    float dropletSpawnAccumulator = 0.0f;
    bool showDebugMarkers = false;
    
    auto frameStart = std::chrono::steady_clock::now();
    
    while (!glfwWindowShouldClose(window))
    {
        auto frameEnd = std::chrono::steady_clock::now();
        std::chrono::duration<double> frameElapsed = frameEnd - frameStart;
        deltaTime = static_cast<float>(frameElapsed.count());
        
        frameStart = std::chrono::steady_clock::now();
        
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        
        double currentTime = glfwGetTime();
        float stateDeltaTime = static_cast<float>(currentTime - acState.lastTime);
        acState.lastTime = currentTime;
        
        updateACState(acState, currentTime, stateDeltaTime);
        acModel.ApplyState(acState);
        
        if (acState.desiredTemp != lastDesiredTemp) {
            glDeleteTextures(1, &screen1Texture);
            screen1Texture = generateTemperatureTexture(acState.desiredTemp);
            lastDesiredTemp = acState.desiredTemp;
        }
        
        int currentTemp = static_cast<int>(acState.temperature);
        if (currentTemp != lastTemperature) {
            glDeleteTextures(1, &screen2Texture);
            screen2Texture = generateTemperatureTexture(currentTemp);
            lastTemperature = currentTemp;
        }
        
        int iconType = 2;
        if (acState.desiredTemp > currentTemp) {
            iconType = 0;
        } else if (acState.desiredTemp < currentTemp) {
            iconType = 1;
        }
        
        if (iconType != lastIconType) {
            glDeleteTextures(1, &screen3Texture);
            screen3Texture = generateIconTexture(iconType);
            lastIconType = iconType;
        }
        
        glm::vec3 acOutletWorld = acModel.getOutletPosition();
        const float emitterYOffset = 0.05f;
        const float emitterForwardOffset = 0.05f;
        glm::vec3 dropletEmitterPos = acOutletWorld + glm::vec3(0.0f, -emitterYOffset, emitterForwardOffset);
        
        glm::vec3 bowlPosition;
        if (acState.isHoldingBowl) {
            bowlPosition = camera.position + camera.front * phase7Params.holdForwardOffset + 
                          camera.right * phase7Params.holdRightOffset + 
                          camera.up * phase7Params.holdUpOffset;
        } else {
            bowlPosition = acState.basinHomePos;
        }
        glm::vec2 bowlCenter = glm::vec2(bowlPosition.x, bowlPosition.z);
        float bowlTopY = bowlPosition.y + bowlHeight;
        float bowlBottomY = bowlPosition.y;
        glm::vec3 bowlCenterWorld = glm::vec3(bowlCenter.x, bowlPosition.y + bowlHeight * 0.5f, bowlCenter.y);
        
        if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS && !kKeyPressed) {
            dropletsEnabled = !dropletsEnabled;
            kKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_K) == GLFW_RELEASE) {
            kKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS && !mKeyPressed) {
            showDebugMarkers = !showDebugMarkers;
            mKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_M) == GLFW_RELEASE) {
            mKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS && !f3KeyPressed) {
            showDebugInfo = !showDebugInfo;
            f3KeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_F3) == GLFW_RELEASE) {
            f3KeyPressed = false;
        }
        
        if (acState.isHoldingBowl) {
            bool isCameraFlipped = glm::dot(camera.front, cameraInitialForward) <= -0.8f;
            bool isCameraFacingAC = glm::dot(camera.front, cameraInitialForward) >= 0.8f;
            
            if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !acState.spaceDebounce && !spaceKeyPressed) {
                if (isCameraFlipped && acState.basinFill > 0.0f) {
                    acState.basinFill = 0.0f;
                    acState.basinFull = false;
                    acState.bowlEmptied = true;
                    acState.spaceDebounce = true;
                    spaceKeyPressed = true;
                } else if (acState.bowlEmptied && isCameraFacingAC) {
                    acState.isHoldingBowl = false;
                    acState.basinFill = 0.0f;
                    acState.basinFull = false;
                    acState.bowlEmptied = false;
                    acState.spaceDebounce = true;
                    spaceKeyPressed = true;
                }
            }
            if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE) {
                acState.spaceDebounce = false;
                spaceKeyPressed = false;
            }
        }
        
        if (acState.isOn && !acState.basinFull) {
            dropletSpawnAccumulator += stateDeltaTime;
            while (dropletSpawnAccumulator >= phase6Params.spawnInterval) {
                int aliveCount = 0;
                for (const auto& d : droplets) {
                    if (d.alive) aliveCount++;
                }
                if (aliveCount < phase6Params.maxDroplets) {
                    spawnDroplet(droplets, dropletEmitterPos, dropletJitterAmount, phase6Params.dropletRadius);
                }
                dropletSpawnAccumulator -= phase6Params.spawnInterval;
            }
        } else {
            dropletSpawnAccumulator = 0.0f;
        }
        
        updateDroplets(droplets, stateDeltaTime, dropletMaxAge, dropletWorldYThreshold,
                       bowlCenter, bowlInnerRadius, bowlTopY, bowlBottomY, acState, groundY,
                       phase6Params.gravity, phase6Params.waterIncrementPerDrop);
        
        acState.basinFull = (acState.basinFill >= acState.basinMax);
        if (acState.basinFull) {
            acState.isOn = false;
        }
        
        float cameraSpeed = camera.movementSpeed * stateDeltaTime;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            camera.position += camera.front * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            camera.position -= camera.front * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            camera.position -= camera.right * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            camera.position += camera.right * cameraSpeed;
        
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS && !zKeyPressed) {
            depthTestEnabled = !depthTestEnabled;
            zKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_RELEASE) {
            zKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS && !cKeyPressed) {
            cullFaceEnabled = !cullFaceEnabled;
            cKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_RELEASE) {
            cKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS && !lKeyPressed) {
            acState.isOn = !acState.isOn;
            lKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_RELEASE) {
            lKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS && !oKeyPressed) {
            acState.ventOpenProgress += 0.1f;
            if (acState.ventOpenProgress > 1.0f)
                acState.ventOpenProgress = 1.0f;
            oKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_O) == GLFW_RELEASE) {
            oKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS && !pKeyPressed) {
            acState.ventOpenProgress -= 0.1f;
            if (acState.ventOpenProgress < 0.0f)
                acState.ventOpenProgress = 0.0f;
            pKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_RELEASE) {
            pKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && !acState.upKeyPressed) {
            acState.desiredTemp += 1;
            if (acState.desiredTemp > 40)
                acState.desiredTemp = 40;
            acState.upKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_RELEASE) {
            acState.upKeyPressed = false;
        }
        
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS && !acState.downKeyPressed) {
            acState.desiredTemp -= 1;
            if (acState.desiredTemp < -10)
                acState.desiredTemp = -10;
            acState.downKeyPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_RELEASE) {
            acState.downKeyPressed = false;
        }
        
        
        int leftMouseButtonCurrState = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);
        bool lmbPressedThisFrame = (leftMouseButtonCurrState == GLFW_PRESS && leftMouseButtonPrevState == GLFW_RELEASE);
        
        if (lmbPressedThisFrame) {
            float aspect = (float)mode->width / (float)mode->height;
            Ray ray = getScreenRay(window, camera, aspect);
            
            const float BodyWidth3D = 1.8f;
            const float BodyHeight3D = 0.35f;
            const float BodyDepth3D = 0.25f;
            
            float unitX = BodyWidth3D / 0.8f;
            float unitY = BodyHeight3D / 0.3f;
            
            bool bowlHit = false;
            if (acState.basinFill >= acState.basinMax) {
                glm::vec3 currentBowlPos = acState.basinHomePos;
                glm::vec3 bowlCenter = currentBowlPos + glm::vec3(0.0f, bowlHeight * 0.5f, 0.0f);
                glm::vec3 bowlSize = glm::vec3(bowlOuterRadius * 2.0f, bowlHeight, bowlOuterRadius * 2.0f);
                glm::vec3 bowlBmin = bowlCenter - bowlSize * 0.5f;
                glm::vec3 bowlBmax = bowlCenter + bowlSize * 0.5f;
                
                float bowlTHit;
                if (IntersectRayAABB(ray, bowlBmin, bowlBmax, bowlTHit)) {
                    acState.isHoldingBowl = true;
                    bowlHit = true;
                }
            }
            
            bool remoteHit = false;
            if (!acState.isHoldingBowl) {
                glm::vec3 remotePos = camera.position + camera.front * phase7Params.remoteForwardOffset + 
                                     camera.right * phase7Params.remoteRightOffset + 
                                     camera.up * phase7Params.remoteUpOffset;
                glm::vec3 remoteBmin = remotePos - remoteScale * 0.5f;
                glm::vec3 remoteBmax = remotePos + remoteScale * 0.5f;
                float remoteTHit;
                if (IntersectRayAABB(ray, remoteBmin, remoteBmax, remoteTHit)) {
                    remoteHit = true;
                }
            }
            
            if (!bowlHit && !remoteHit) {
                float ledX = 0.35f * unitX;
                float ledY = 0.12f * unitY;
                float ledRadius = 0.02f * unitX;
                float ledFrontZ = (BodyDepth3D * 0.5f) + 0.006f;
                
                glm::vec3 acPosition = glm::vec3(0.0f, 2.0f, -3.0f);
                glm::vec3 ledWorldCenter = acPosition + glm::vec3(ledX, ledY, ledFrontZ);
                
                float tHit;
                if (IntersectRaySphere(ray, ledWorldCenter, ledRadius, tHit)) {
                    acState.isOn = !acState.isOn;
                }
            }
            
            if (remoteActive) {
                glm::vec3 toiletBmin = getToiletBoundingBoxMin();
                glm::vec3 toiletBmax = getToiletBoundingBoxMax();
                float toiletTHit;
                if (IntersectRayAABB(ray, toiletBmin, toiletBmax, toiletTHit)) {
                    isPouring = !isPouring;
                }
            }
            
            if (remoteHit) {
                remoteActive = !remoteActive;
            }
        }
        
        leftMouseButtonPrevState = leftMouseButtonCurrState;
        
        if (depthTestEnabled) glEnable(GL_DEPTH_TEST);
        else glDisable(GL_DEPTH_TEST);
        
        if (cullFaceEnabled) {
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
        }
        else glDisable(GL_CULL_FACE);
        
        glClearColor(0.65f, 0.80f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        glm::mat4 view = camera.getViewMatrix();
        glm::mat4 projection = camera.getProjectionMatrix((float)mode->width / (float)mode->height);
        
        acModel.Draw(shader, view, projection, camera.position, screen1Texture, screen2Texture, screen3Texture);
        
        GLint prevPolygonMode[2];
        glGetIntegerv(GL_POLYGON_MODE, prevPolygonMode);
        GLboolean cullFaceWasEnabled = glIsEnabled(GL_CULL_FACE);
        
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDisable(GL_CULL_FACE);
        
        glm::mat4 bowlModel = glm::mat4(1.0f);
        bowlModel = glm::translate(bowlModel, bowlPosition);
        shader.use();
        shader.setMat4("model", bowlModel);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("viewPos", camera.position);
        shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
        shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
        shader.setBool("ledEnabled", false);
        shader.setBool("useTexture", false);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("isEmissive", false);
        shader.setVec3("objectColor", bowlColor);
        bowlMesh->draw();
        
        glPolygonMode(GL_FRONT_AND_BACK, prevPolygonMode[0]);
        if (cullFaceWasEnabled) {
            glEnable(GL_CULL_FACE);
        }
        
        float fillRatio = 0.0f;
        if (acState.basinMax > 0.0f && acState.basinFill > 0.0f) {
            fillRatio = acState.basinFill / acState.basinMax;
            if (fillRatio < 0.0f) fillRatio = 0.0f;
            if (fillRatio > 1.0f) fillRatio = 1.0f;
        }
        
        if (fillRatio > 0.0f && acState.basinFill > 0.0f) {
            float waterFillHeight = waterMinHeight + fillRatio * (waterMaxHeight - waterMinHeight);
            
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            
            glm::mat4 waterModel = glm::mat4(1.0f);
            waterModel = glm::translate(waterModel, bowlPosition + glm::vec3(0.0f, waterYOffset, waterZOffset));
            waterModel = glm::scale(waterModel, glm::vec3(1.0f, waterFillHeight / waterMaxHeight, 1.0f));
            shader.use();
            shader.setMat4("model", waterModel);
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);
            shader.setVec3("viewPos", camera.position);
            shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
            shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
            shader.setBool("ledEnabled", false);
            shader.setBool("useTexture", false);
            shader.setFloat("alpha", 0.5f);
            shader.setBool("isEmissive", false);
            shader.setVec3("objectColor", waterColor);
            waterMesh->draw();
            
            glDisable(GL_BLEND);
        }
        
        if (!droplets.empty()) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            GLboolean prevDepthMask;
            glGetBooleanv(GL_DEPTH_WRITEMASK, &prevDepthMask);
            glDepthMask(GL_FALSE);
            
            shader.use();
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);
            shader.setVec3("viewPos", camera.position);
            shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
            shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
            shader.setBool("ledEnabled", false);
            shader.setBool("useTexture", false);
            shader.setFloat("alpha", 0.6f);
            shader.setBool("isEmissive", false);
            shader.setVec3("objectColor", glm::vec3(0.2f, 0.5f, 0.9f));
            
            for (const auto& droplet : droplets) {
                if (!droplet.alive) continue;
                glm::mat4 dropletModel = glm::mat4(1.0f);
                dropletModel = glm::translate(dropletModel, droplet.position);
                dropletModel = glm::scale(dropletModel, glm::vec3(droplet.radius));
                shader.setMat4("model", dropletModel);
                dropletMesh->draw();
            }
            
            glDepthMask(prevDepthMask);
            glDisable(GL_BLEND);
        }
        
        if (showDebugMarkers) {
            glDisable(GL_CULL_FACE);
            shader.use();
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);
            shader.setVec3("viewPos", camera.position);
            shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
            shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
            shader.setBool("ledEnabled", false);
            shader.setBool("useTexture", false);
            shader.setFloat("alpha", 1.0f);
            shader.setBool("isEmissive", true);
            
            glm::mat4 markerModel = glm::mat4(1.0f);
            markerModel = glm::translate(markerModel, bowlCenterWorld);
            shader.setMat4("model", markerModel);
            shader.setVec3("objectColor", 1.0f, 0.0f, 0.0f);
            debugMarkerMesh->draw();
            
            if (cullFaceEnabled) {
                glEnable(GL_CULL_FACE);
            }
        }
        
        drawToilet(shader, view, projection, camera.position, toiletCubeMesh, toiletCylinderMesh);
        
        glDisable(GL_DEPTH_TEST);
        
        if (showDebugInfo) {
            bool isCameraFlipped = glm::dot(camera.front, cameraInitialForward) <= -0.8f;
            std::cout << "basinFill: " << acState.basinFill << " | basinFull: " << (acState.basinFull ? "true" : "false") 
                      << " | basinHeld: " << (acState.isHoldingBowl ? "true" : "false") 
                      << " | isCameraFlipped: " << (isCameraFlipped ? "true" : "false") << std::endl;
        }
        
        if (remoteTexture != 0 && !acState.isHoldingBowl) {
            GLboolean prevDepthTest;
            glGetBooleanv(GL_DEPTH_TEST, &prevDepthTest);
            glDisable(GL_DEPTH_TEST);
            
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            
            shader.use();
            glm::vec3 remotePos = camera.position + camera.front * phase7Params.remoteForwardOffset + 
                                 camera.right * phase7Params.remoteRightOffset + 
                                 camera.up * phase7Params.remoteUpOffset;
            glm::mat4 remoteModel = glm::mat4(1.0f);
            remoteModel = glm::translate(remoteModel, remotePos);
            remoteModel = glm::scale(remoteModel, remoteScale);
            shader.setMat4("model", remoteModel);
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);
            shader.setVec3("viewPos", camera.position);
            shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
            shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
            shader.setBool("ledEnabled", false);
            shader.setBool("useTexture", true);
            shader.setFloat("alpha", 1.0f);
            shader.setBool("isEmissive", false);
            shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, remoteTexture);
            shader.setInt("textureSampler", 0);
            remoteMesh->draw();
            shader.setBool("useTexture", false);
            
            glDisable(GL_BLEND);
            
            if (prevDepthTest) glEnable(GL_DEPTH_TEST);
        }
        
        GLboolean prevDepthTestCursor;
        glGetBooleanv(GL_DEPTH_TEST, &prevDepthTestCursor);
        glDisable(GL_DEPTH_TEST);
        
        GLboolean prevBlendEnabled;
        glGetBooleanv(GL_BLEND, &prevBlendEnabled);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        shader.use();
        glm::mat4 cursorProjection = glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT, -1.0f, 1.0f);
        glm::mat4 cursorView = glm::mat4(1.0f);
        glm::mat4 cursorModel = glm::mat4(1.0f);
        float cursorSize = 24.0f;
        cursorModel = glm::translate(cursorModel, glm::vec3(SCR_WIDTH / 2.0f - cursorSize / 2.0f, SCR_HEIGHT / 2.0f - cursorSize / 2.0f, 0.0f));
        cursorModel = glm::scale(cursorModel, glm::vec3(cursorSize / 2.0f, cursorSize / 2.0f, 1.0f));
        
        shader.setMat4("model", cursorModel);
        shader.setMat4("view", cursorView);
        shader.setMat4("projection", cursorProjection);
        shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("useTexture", true);
        shader.setBool("isEmissive", true);
        shader.setVec3("viewPos", camera.position);
        shader.setVec3("lightPos", 2.0f, 3.0f, 3.0f);
        shader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
        shader.setBool("ledEnabled", false);
        
        glActiveTexture(GL_TEXTURE0);
        if (cursorTexture != 0) {
            glBindTexture(GL_TEXTURE_2D, cursorTexture);
        } else {
            glBindTexture(GL_TEXTURE_2D, 0);
        }
        shader.setInt("textureSampler", 0);
        cursorQuad->draw();
        shader.setBool("useTexture", false);
        shader.setBool("isEmissive", false);
        
        if (!prevBlendEnabled) glDisable(GL_BLEND);
        
        if (prevDepthTestCursor) glEnable(GL_DEPTH_TEST);
        
        GLboolean prevDepthTestOverlay;
        glGetBooleanv(GL_DEPTH_TEST, &prevDepthTestOverlay);
        glDisable(GL_DEPTH_TEST);
        
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        studentOverlay.render(shader, SCR_WIDTH, SCR_HEIGHT);
        
        glDisable(GL_BLEND);
        
        if (prevDepthTestOverlay) glEnable(GL_DEPTH_TEST);
        
        if (depthTestEnabled) glEnable(GL_DEPTH_TEST);
        
        glfwSwapBuffers(window);
        glfwPollEvents();
        
        auto frameProcessEnd = std::chrono::steady_clock::now();
        std::chrono::duration<double> frameProcessTime = frameProcessEnd - frameStart;
        std::chrono::duration<double> sleepTime = FRAME_DURATION - frameProcessTime;
        if (sleepTime.count() > 0.0) {
            std::this_thread::sleep_for(sleepTime);
        }
    }
    
    delete bowlMesh;
    delete waterMesh;
    delete dropletMesh;
    delete debugMarkerMesh;
    delete remoteMesh;
    delete toiletCubeMesh;
    delete toiletCylinderMesh;
    if (remoteTexture != 0) {
        glDeleteTextures(1, &remoteTexture);
    }
    if (screen1Texture != 0) {
        glDeleteTextures(1, &screen1Texture);
    }
    if (screen2Texture != 0) {
        glDeleteTextures(1, &screen2Texture);
    }
    if (screen3Texture != 0) {
        glDeleteTextures(1, &screen3Texture);
    }
    delete cursorQuad;
    if (cursorTexture != 0) {
        glDeleteTextures(1, &cursorTexture);
    }
    
    glfwTerminate();
    return 0;
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);
    
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    
    lastX = xpos;
    lastY = ypos;
    
    camera.processMouseMovement(xoffset, yoffset);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
