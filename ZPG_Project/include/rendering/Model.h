#pragma once

class Model
{
private:
    unsigned int VAO;
    unsigned int VBO;
    int vertexCount;

public:
    Model();
    ~Model();

    void create(const float* vertices, int size, int floatsPerVertex, int normalOffset, int colorOffset, int uvOffset = -1);
    void loadObj(const char* fileName);
    void draw();

    // Instancing: per-instance model matrices in attributes 4-7
    void setInstanceBuffer(unsigned int VBO2);
    void drawInstanced(int instanceCount);
};
