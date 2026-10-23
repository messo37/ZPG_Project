#include <glad/gl.h>
#include "Model.h"

Model::Model()
{
    VAO = 0;
    VBO = 0;
    vertexCount = 0;
}

Model::~Model()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Model::create(const float* vertices, int size, int floatsPerVertex, int normalOffset, int colorOffset)
{
    vertexCount = size / (floatsPerVertex * sizeof(float));
    int stride = floatsPerVertex * sizeof(float);

    // Vertex Buffer Object (VBO)
    glGenBuffers(1, &VBO); // generate the VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    // Vertex Array Object (VAO)
    glGenVertexArrays(1, &VAO); // generate the VAO
    glBindVertexArray(VAO); // bind the VAO

    // index, number of components, data type, normalized, vertex stride, offset
    glEnableVertexAttribArray(0); // enable vertex attributes
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);

    if (normalOffset >= 0)
    {
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(normalOffset * sizeof(float)));
    }

    if (colorOffset >= 0)
    {
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(colorOffset * sizeof(float)));
    }

    glBindVertexArray(0);
}

void Model::draw()
{
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount); // mode, first, count
    glBindVertexArray(0);
}