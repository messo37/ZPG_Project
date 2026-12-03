#include <rendering/Material.h>

Material::Material()
{
    ra = glm::vec3(1.0f);
    rd = glm::vec3(1.0f);
    rs = glm::vec3(1.0f);
    h = 32.0f;
}

Material::Material(glm::vec3 ra, glm::vec3 rd, glm::vec3 rs, float h)
{
    this->ra = ra;
    this->rd = rd;
    this->rs = rs;
    this->h = h;
}

void Material::send(ShaderProgram* shader)
{
    shader->send("material.ra", ra);
    shader->send("material.rd", rd);
    shader->send("material.rs", rs);
    shader->send("material.h", h);
}
