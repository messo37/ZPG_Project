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
};
