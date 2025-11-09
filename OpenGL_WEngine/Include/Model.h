#ifndef MODEL_H
#define MODEL_H

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>
#include <stb_image.h>

#include <string>
#include <vector>
#include <format>

#include <WLogger.h>
#include <WFileOps.h>

#include "Mesh.h"
#include "Texture.h"

class Model {
public:
    Model(const std::string& path);

    void Draw(Shader& shader) const;

private:
    std::vector<Mesh>    meshes;
    std::string          directory;
    std::vector<Texture2D> loadedTextures;

    void LoadModel(const std::string& path);
    void ProcessNode(const aiNode* node, const aiScene* scene);
    Mesh ProcessMesh(const aiMesh* mesh, const aiScene* scene);
    std::vector<Texture2D> LoadMaterialTextures(const aiMaterial* mat, const aiTextureType type, const std::string& typeName);
};

#endif
