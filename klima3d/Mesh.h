#ifndef MESH_H
#define MESH_H

#define _USE_MATH_DEFINES
#include <cmath>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    GLuint VAO = 0, VBO = 0, EBO = 0;

    Mesh(const std::vector<Vertex>& verts, const std::vector<unsigned int>& inds)
        : vertices(verts), indices(inds) {
        setupMesh();
    }

    ~Mesh() {
        if (VAO) glDeleteVertexArrays(1, &VAO);
        if (VBO) glDeleteBuffers(1, &VBO);
        if (EBO) glDeleteBuffers(1, &EBO);
    }

    void draw() const {
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    static Mesh* createCube(float size = 1.0f) {
        float s = size / 2.0f;
        std::vector<Vertex> vertices = {
            {{-s, -s,  s}, {0, 0, 1}, {0, 0}},
            {{ s, -s,  s}, {0, 0, 1}, {1, 0}},
            {{ s,  s,  s}, {0, 0, 1}, {1, 1}},
            {{-s,  s,  s}, {0, 0, 1}, {0, 1}},
            {{ s, -s, -s}, {0, 0, -1}, {0, 0}},
            {{-s, -s, -s}, {0, 0, -1}, {1, 0}},
            {{-s,  s, -s}, {0, 0, -1}, {1, 1}},
            {{ s,  s, -s}, {0, 0, -1}, {0, 1}},
            {{-s, -s, -s}, {-1, 0, 0}, {0, 0}},
            {{-s, -s,  s}, {-1, 0, 0}, {1, 0}},
            {{-s,  s,  s}, {-1, 0, 0}, {1, 1}},
            {{-s,  s, -s}, {-1, 0, 0}, {0, 1}},
            {{ s, -s,  s}, {1, 0, 0}, {0, 0}},
            {{ s, -s, -s}, {1, 0, 0}, {1, 0}},
            {{ s,  s, -s}, {1, 0, 0}, {1, 1}},
            {{ s,  s,  s}, {1, 0, 0}, {0, 1}},
            {{-s,  s,  s}, {0, 1, 0}, {0, 0}},
            {{ s,  s,  s}, {0, 1, 0}, {1, 0}},
            {{ s,  s, -s}, {0, 1, 0}, {1, 1}},
            {{-s,  s, -s}, {0, 1, 0}, {0, 1}},
            {{-s, -s, -s}, {0, -1, 0}, {0, 0}},
            {{ s, -s, -s}, {0, -1, 0}, {1, 0}},
            {{ s, -s,  s}, {0, -1, 0}, {1, 1}},
            {{-s, -s,  s}, {0, -1, 0}, {0, 1}}
        };

        std::vector<unsigned int> indices = {
            0, 1, 2, 2, 3, 0,
            4, 5, 6, 6, 7, 4,
            8, 9, 10, 10, 11, 8,
            12, 13, 14, 14, 15, 12,
            16, 17, 18, 18, 19, 16,
            20, 21, 22, 22, 23, 20
        };

        return new Mesh(vertices, indices);
    }

    static Mesh* createSphere(float radius = 1.0f, int segments = 32, int rings = 16) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        for (int ring = 0; ring <= rings; ++ring) {
            float phi = static_cast<float>(M_PI) * static_cast<float>(ring) / static_cast<float>(rings);
            for (int seg = 0; seg <= segments; ++seg) {
                float theta = 2.0f * static_cast<float>(M_PI) * static_cast<float>(seg) / static_cast<float>(segments);

                float x = radius * std::sin(phi) * std::cos(theta);
                float y = radius * std::cos(phi);
                float z = radius * std::sin(phi) * std::sin(theta);

                glm::vec3 pos(x, y, z);
                glm::vec3 normal = glm::normalize(pos);
                glm::vec2 uv(static_cast<float>(seg) / static_cast<float>(segments),
                            static_cast<float>(ring) / static_cast<float>(rings));

                vertices.push_back({pos, normal, uv});
            }
        }

        for (int ring = 0; ring < rings; ++ring) {
            for (int seg = 0; seg < segments; ++seg) {
                unsigned int current = static_cast<unsigned int>(ring * (segments + 1) + seg);
                unsigned int next = current + static_cast<unsigned int>(segments + 1);

                indices.push_back(current);
                indices.push_back(next);
                indices.push_back(current + 1);

                indices.push_back(current + 1);
                indices.push_back(next);
                indices.push_back(next + 1);
            }
        }

        return new Mesh(vertices, indices);
    }

    static Mesh* createCylinder(float radius = 1.0f, float height = 2.0f, int segments = 32) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        float halfHeight = height / 2.0f;

        for (int i = 0; i <= segments; ++i) {
            float theta = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
            float x = radius * std::cos(theta);
            float z = radius * std::sin(theta);

            glm::vec3 normal(x / radius, 0.0f, z / radius);

            vertices.push_back({{x, halfHeight, z}, normal, {static_cast<float>(i) / static_cast<float>(segments), 1.0f}});
            vertices.push_back({{x, -halfHeight, z}, normal, {static_cast<float>(i) / static_cast<float>(segments), 0.0f}});
        }

        for (int i = 0; i < segments; ++i) {
            unsigned int base = static_cast<unsigned int>(i * 2);
            indices.push_back(base);
            indices.push_back(base + 1);
            indices.push_back(base + 2);

            indices.push_back(base + 2);
            indices.push_back(base + 1);
            indices.push_back(base + 3);
        }

        unsigned int centerTop = static_cast<unsigned int>(vertices.size());
        vertices.push_back({{0.0f, halfHeight, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f}});
        unsigned int centerBottom = static_cast<unsigned int>(vertices.size());
        vertices.push_back({{0.0f, -halfHeight, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.5f, 0.5f}});

        for (int i = 0; i <= segments; ++i) {
            float theta = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
            float x = radius * std::cos(theta);
            float z = radius * std::sin(theta);

            vertices.push_back({{x, halfHeight, z}, {0.0f, 1.0f, 0.0f}, {0.5f + 0.5f * std::cos(theta), 0.5f + 0.5f * std::sin(theta)}});
            vertices.push_back({{x, -halfHeight, z}, {0.0f, -1.0f, 0.0f}, {0.5f + 0.5f * std::cos(theta), 0.5f + 0.5f * std::sin(theta)}});
        }

        for (int i = 0; i < segments; ++i) {
            unsigned int base = centerBottom + 1 + static_cast<unsigned int>(i * 2);

            indices.push_back(centerTop);
            indices.push_back(base);
            indices.push_back(base + 2);

            indices.push_back(centerBottom);
            indices.push_back(base + 3);
            indices.push_back(base + 1);
        }

        return new Mesh(vertices, indices);
    }

    static Mesh* createQuad() {
        std::vector<Vertex> vertices = {
            {{-1.0f, -1.0f, 0.0f}, {0, 0, 1}, {0, 0}},
            {{ 1.0f, -1.0f, 0.0f}, {0, 0, 1}, {1, 0}},
            {{ 1.0f,  1.0f, 0.0f}, {0, 0, 1}, {1, 1}},
            {{-1.0f,  1.0f, 0.0f}, {0, 0, 1}, {0, 1}}
        };

        std::vector<unsigned int> indices = {0, 1, 2, 2, 3, 0};

        return new Mesh(vertices, indices);
    }

private:
    void setupMesh() {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));

        glBindVertexArray(0);
    }
};

#endif
