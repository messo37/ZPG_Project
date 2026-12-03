#include <glad/gl.h>
#include <rendering/Model.h>

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>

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

void Model::create(const float* vertices, int size, int floatsPerVertex, int normalOffset, int colorOffset, int uvOffset)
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

    if (uvOffset >= 0)
    {
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(uvOffset * sizeof(float)));
    }

    glBindVertexArray(0);
}

void Model::loadObj(const char* fileName)
{
    std::ifstream file(fileName);
    if (!file.is_open())
    {
        std::cerr << "Unable to open model " << fileName << std::endl;
        exit(EXIT_FAILURE);
    }

    std::vector<float> positions;
    std::vector<float> normals;
    std::vector<float> uvs;
    std::vector<float> vertices;

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream stream(line);
        std::string type;
        stream >> type;

        if (type == "v")
        {
            float x, y, z;
            stream >> x >> y >> z;
            positions.push_back(x);
            positions.push_back(y);
            positions.push_back(z);
        }
        else if (type == "vn")
        {
            float x, y, z;
            stream >> x >> y >> z;
            normals.push_back(x);
            normals.push_back(y);
            normals.push_back(z);
        }
        else if (type == "vt")
        {
            float u, v;
            stream >> u >> v;
            uvs.push_back(u);
            uvs.push_back(v);
        }
        else if (type == "f")
        {
            for (int i = 0; i < 3; i++)
            {
                std::string corner;
                stream >> corner;
                std::replace(corner.begin(), corner.end(), '/', ' ');

                int p, t, n;
                std::istringstream indices(corner);
                indices >> p >> t >> n;

                vertices.push_back(positions[(p - 1) * 3]);
                vertices.push_back(positions[(p - 1) * 3 + 1]);
                vertices.push_back(positions[(p - 1) * 3 + 2]);
                vertices.push_back(normals[(n - 1) * 3]);
                vertices.push_back(normals[(n - 1) * 3 + 1]);
                vertices.push_back(normals[(n - 1) * 3 + 2]);
                vertices.push_back(uvs[(t - 1) * 2]);
                vertices.push_back(uvs[(t - 1) * 2 + 1]);
            }
        }
    }

    create(vertices.data(), (int)(vertices.size() * sizeof(float)), 8, 3, -1, 6);
}

void Model::draw()
{
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount); // mode, first, count
    glBindVertexArray(0);
}

void Model::setInstanceBuffer(unsigned int VBO2)
{
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);

    // Model matrix of the instance: mat4 = 4 x vec4, locations 4, 5, 6, 7
    for (int i = 0; i < 4; i++)
    {
        glEnableVertexAttribArray(4 + i);
        glVertexAttribPointer(4 + i, 4, GL_FLOAT, GL_FALSE, 16 * sizeof(float), (void*)(i * 4 * sizeof(float)));
        // divisor 1 = the value changes for every instance, not for every vertex
        glVertexAttribDivisor(4 + i, 1);
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Model::drawInstanced(int instanceCount)
{
    glBindVertexArray(VAO);
    glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount); // mode, first, count, instances
}
