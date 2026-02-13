#ifndef STUDENT_OVERLAY_H
#define STUDENT_OVERLAY_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Shader.h"
#include <string>
#include <vector>

class StudentOverlay {
public:
    std::string name;
    std::string surname;
    std::string indexNumber;
    
    Mesh* quadMesh;
    GLuint textureID;
    
    StudentOverlay(const std::string& n, const std::string& s, const std::string& idx)
        : name(n), surname(s), indexNumber(idx)
    {
        quadMesh = Mesh::createQuad();
        generateTexture();
    }
    
    ~StudentOverlay() {
        delete quadMesh;
        glDeleteTextures(1, &textureID);
    }
    
    void render(const Shader& shader, int screenWidth, int screenHeight) {
        glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, 0.0f, (float)screenHeight, -1.0f, 1.0f);
        glm::mat4 view = glm::mat4(1.0f);
        
        glm::mat4 model = glm::mat4(1.0f);
        float overlayWidth = 400.0f;
        float overlayHeight = 120.0f;
        model = glm::translate(model, glm::vec3(screenWidth - overlayWidth - 30.0f, screenHeight - overlayHeight - 30.0f, 0.0f));
        model = glm::scale(model, glm::vec3(overlayWidth / 2.0f, overlayHeight / 2.0f, 1.0f));
        
        shader.use();
        shader.setMat4("model", model);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
        shader.setFloat("alpha", 1.0f);
        shader.setBool("useTexture", true);
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);
        shader.setInt("textureSampler", 0);
        
        quadMesh->draw();
        
        shader.setBool("useTexture", false);
    }
    
private:
    void drawChar(std::vector<unsigned char>& pixels, int width, int height, char c, int startX, int startY, int size) {
        if (startX < 0 || startX + size * 2 >= width || startY < 0 || startY + size * 3 >= height) return;
        
        int thick = size / 4;
        if (thick < 2) thick = 2;
        
        if (c == 'A' || c == 'a') {
            for (int y = 0; y < thick; y++) {
                for (int x = size/2; x < size*3/2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                    setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                }
            }
            for (int y = size; y < size*2; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'N' || c == 'n') {
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                    setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < size*3; y++) {
                int x = (y * size*2) / (size*3);
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + x + t, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'D' || c == 'd') {
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size*3 - thick; y < size*3; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'R' || c == 'r') {
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size; y < size*2; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size*2; y < size*3; y++) {
                int x = ((y - size*2) * size*2) / size;
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + x + t, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'E' || c == 'e') {
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size; y < size*2; y++) {
                for (int x = 0; x < size*3/2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size*3 - thick; y < size*3; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'J' || c == 'j') {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                }
            }
            for (int y = size*3 - thick; y < size*3; y++) {
                for (int x = 0; x < size*3/2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'P' || c == 'p') {
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size; y < size*2; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < size*2; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'O' || c == 'o') {
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                    setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size*3 - thick; y < size*3; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'I' || c == 'i') {
            for (int y = 0; y < size*3; y++) {
                for (int x = size/2; x < size*3/2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
        } else if (c == 'C' || c == 'c') {
            for (int y = 0; y < size*3; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
            for (int y = size*3 - thick; y < size*3; y++) {
                for (int x = 0; x < size*2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                }
            }
        } else if (c == '/') {
            for (int y = 0; y < size*3; y++) {
                int x = (y * size*2) / (size*3);
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + x + t, startY + y, 0, 0, 0);
                }
            }
        } else if (c >= '0' && c <= '9') {
            int d = c - '0';
            if (d == 0) {
                for (int y = 0; y < size*3; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                        setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                    }
                }
                for (int y = 0; y < thick; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size*3 - thick; y < size*3; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
            } else if (d == 1) {
                for (int y = 0; y < size*3; y++) {
                    for (int x = size/2; x < size*3/2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
            } else if (d == 2) {
                for (int y = 0; y < thick; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size; y < size*2; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size*3 - thick; y < size*3; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
                for (int y = 0; y < size; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size*2; y < size*3; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                    }
                }
            } else if (d == 4) {
                for (int y = 0; y < size*2; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                    }
                }
                for (int y = 0; y < size*3; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size; y < size*2; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
            } else if (d == 5) {
                for (int y = 0; y < thick; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size; y < size*2; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size*3 - thick; y < size*3; y++) {
                    for (int x = 0; x < size*2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 0, 0, 0);
                    }
                }
                for (int y = 0; y < size; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 0, 0, 0);
                    }
                }
                for (int y = size*2; y < size*3; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + size*2 - 1 - t, startY + y, 0, 0, 0);
                    }
                }
            }
        }
    }
    
    void setPixel(std::vector<unsigned char>& pixels, int width, int height, int x, int y, unsigned char r, unsigned char g, unsigned char b) {
        if (x < 0 || x >= width || y < 0 || y >= height) return;
        int py = height - 1 - y;
        int idx = ((py * width) + x) * 4;
        pixels[idx] = r;
        pixels[idx + 1] = g;
        pixels[idx + 2] = b;
        pixels[idx + 3] = 255;
    }
    
    void drawCharSimple(std::vector<unsigned char>& pixels, int width, int height, char c, int startX, int startY, int size) {
        if (startX < 0 || startX + size * 2 >= width || startY < 0 || startY + size * 3 >= height) return;
        
        int w = size * 2;
        int h = size * 3;
        int thick = size / 6;
        if (thick < 2) thick = 2;
        
        if (c == 'A' || c == 'a') {
            for (int y = 0; y < thick; y++) {
                for (int x = w/4; x < w*3/4; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                    setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'N' || c == 'n') {
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                    setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                int x = (y * w) / h;
                for (int t = 0; t < thick; t++) {
                    if (x + t < w) setPixel(pixels, width, height, startX + x + t, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'D' || c == 'd') {
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = thick; y < h - thick; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'R' || c == 'r') {
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w*3/4; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2; y < h; y++) {
                int x = ((y - h/2) * w) / (h/2);
                for (int t = 0; t < thick; t++) {
                    if (x + t < w) setPixel(pixels, width, height, startX + x + t, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'E' || c == 'e') {
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w*3/4; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'J' || c == 'j') {
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w*3/4; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'P' || c == 'p') {
            for (int y = 0; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < h/2; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'O' || c == 'o') {
            for (int y = thick; y < h - thick; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                    setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'I' || c == 'i') {
            for (int y = 0; y < h; y++) {
                for (int x = w/2 - thick/2; x < w/2 + thick/2; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'C' || c == 'c') {
            for (int y = thick; y < h - thick; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                }
            }
            for (int y = 0; y < thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = h - thick; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (c == '/' || c == '\\') {
            for (int y = 0; y < h; y++) {
                int x = (y * w) / h;
                for (int t = 0; t < thick; t++) {
                    if (x + t < w) setPixel(pixels, width, height, startX + x + t, startY + y, 255, 255, 255);
                }
            }
        } else if (c == 'ć' || c == (char)0xC4 || c == (char)0x87) {
            for (int y = 0; y < thick*2; y++) {
                for (int x = w/4; x < w*3/4; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
            for (int y = thick*2; y < h; y++) {
                for (int t = 0; t < thick; t++) {
                    setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                    setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                }
            }
            for (int y = thick*2; y < h - thick; y++) {
                for (int x = 0; x < w; x++) {
                    setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                }
            }
        } else if (c >= '0' && c <= '9') {
            int d = c - '0';
            if (d == 0) {
                for (int y = thick; y < h - thick; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                        setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                    }
                }
                for (int y = 0; y < thick; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h - thick; y < h; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
            } else if (d == 1) {
                for (int y = 0; y < h; y++) {
                    for (int x = w/2 - thick/2; x < w/2 + thick/2; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
            } else if (d == 2) {
                for (int y = 0; y < thick; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h - thick; y < h; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
                for (int y = 0; y < h/2; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h/2; y < h; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                    }
                }
            } else if (d == 4) {
                for (int y = 0; y < h/2; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                    }
                }
                for (int y = 0; y < h; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
            } else if (d == 5) {
                for (int y = 0; y < thick; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h/2 - thick/2; y < h/2 + thick/2; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h - thick; y < h; y++) {
                    for (int x = 0; x < w; x++) {
                        setPixel(pixels, width, height, startX + x, startY + y, 255, 255, 255);
                    }
                }
                for (int y = 0; y < h/2; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + t, startY + y, 255, 255, 255);
                    }
                }
                for (int y = h/2; y < h; y++) {
                    for (int t = 0; t < thick; t++) {
                        setPixel(pixels, width, height, startX + w - 1 - t, startY + y, 255, 255, 255);
                    }
                }
            }
        }
    }
    
    void generateTexture() {
        const int width = 1024;
        const int height = 512;
        std::vector<unsigned char> pixels(width * height * 4);
        
        for (int i = 0; i < width * height * 4; i += 4) {
            pixels[i] = 0;
            pixels[i + 1] = 0;
            pixels[i + 2] = 0;
            pixels[i + 3] = 0;
        }
        
        std::string line1 = name + " " + surname;
        std::string line2 = indexNumber;
        
        int charSize = 18;
        int charWidth = charSize * 2 + 6;
        
        int line1Width = 0;
        for (int i = 0; i < static_cast<int>(line1.length()); i++) {
            if (line1[i] != ' ') line1Width += charWidth;
            else line1Width += charSize / 2;
        }
        
        int line2Width = 0;
        for (int i = 0; i < static_cast<int>(line2.length()); i++) {
            if (line2[i] != ' ') line2Width += charWidth;
            else line2Width += charSize / 2;
        }
        
        int textX1 = (width - line1Width) / 2;
        int textX2 = (width - line2Width) / 2;
        int textY1 = height - 180;
        int textY2 = height - 280;
        
        int currentX = textX1;
        for (int charIdx = 0; charIdx < static_cast<int>(line1.length()) && charIdx < 50; charIdx++) {
            char c = line1[charIdx];
            if (c == ' ') {
                currentX += charSize;
                continue;
            }
            drawCharSimple(pixels, width, height, c, currentX, textY1, charSize);
            currentX += charWidth;
        }
        
        currentX = textX2;
        for (int charIdx = 0; charIdx < static_cast<int>(line2.length()) && charIdx < 50; charIdx++) {
            char c = line2[charIdx];
            if (c == ' ') {
                currentX += charSize;
                continue;
            }
            drawCharSimple(pixels, width, height, c, currentX, textY2, charSize);
            currentX += charWidth;
        }
        
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        glBindTexture(GL_TEXTURE_2D, 0);
    }
};

#endif
