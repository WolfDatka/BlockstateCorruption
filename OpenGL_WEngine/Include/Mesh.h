#ifndef MESH_H
#define MESH_H

#include <vector>
#include <string>
#include <format>

#include "Vertex.h"
#include "Texture.h"
#include "Shader.h"

class Mesh {
public:
    std::vector<Vertex>   vertices;
    std::vector<uint32_t> indices;
    std::vector<Texture2D>  textures;

    Mesh(std::vector<Vertex> vertices, std::vector<uint32_t> indices, std::vector<Texture2D> textures);
    void Draw(Shader& shader) const;

private:
    uint32_t VAO, VBO, EBO;

    void SetupMesh();
};

#endif
