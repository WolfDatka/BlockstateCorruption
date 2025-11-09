#include "Model.h"

Model::Model(const std::string& path) {
    this->LoadModel(path);
}

void Model::Draw(Shader& shader) const {
    for (uint32_t i = 0; i < meshes.size(); i++) {
        this->meshes[i].Draw(shader);
    }
}


void Model::LoadModel(const std::string& path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

    /* Err check */ {
        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
            WLogger::Err(std::format("Assimpe failed to load model assimp err:\n{}", importer.GetErrorString()));
            return;
        }
    }

    this->directory = path.substr(0, path.find_last_of('/'));
    this->ProcessNode(scene->mRootNode, scene);
}

void Model::ProcessNode(const aiNode* node, const aiScene* scene) {
    for (uint32_t i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        this->meshes.push_back(this->ProcessMesh(mesh, scene));
    }

    for (uint32_t i = 0; i < node->mNumChildren; i++) {
        this->ProcessNode(node->mChildren[i], scene);
    }
}

Mesh Model::ProcessMesh(const aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex>   vertices;
    std::vector<uint32_t> indices;
    std::vector<Texture2D>  textures;

    /* GetVertices */ {
        for (uint32_t i = 0; i < mesh->mNumVertices; i++) {
            Vertex vert;

            glm::vec3 transferVec;
            /* TransferPos */ {
                transferVec.x = mesh->mVertices[i].x;
                transferVec.y = mesh->mVertices[i].y;
                transferVec.z = mesh->mVertices[i].z;
                vert.pos = transferVec;
            }

            /* TransferNormal */ {
                transferVec.x = mesh->mNormals[i].x;
                transferVec.y = mesh->mNormals[i].y;
                transferVec.z = mesh->mNormals[i].z;
                vert.normal = transferVec;
            }

            /* TransferTexCoords */ {
                if (mesh->mTextureCoords[0]) {
                    glm::vec2 transferVec;
                    transferVec.x = mesh->mTextureCoords[0][i].x;
                    transferVec.y = mesh->mTextureCoords[0][i].y;
                    vert.texCoords = transferVec;
                }
                else { vert.texCoords = glm::vec2(0.0f, 0.0f); }
            }

            vertices.push_back(vert);
        }
    }

    /* GetIndices */ {
        for (uint32_t i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];
            for (uint32_t j = 0; j < face.mNumIndices; j++) {
                indices.push_back(face.mIndices[j]);
            }
        }
    }

    /* GetMaterials */ {
        if (mesh->mMaterialIndex >= 0) {
            aiMaterial* mat = scene->mMaterials[mesh->mMaterialIndex];

            std::vector<Texture2D> diffMaps = LoadMaterialTextures(mat, aiTextureType_DIFFUSE, "diffTex");
            textures.insert(textures.end(), diffMaps.begin(), diffMaps.end());

            std::vector<Texture2D> specMaps = LoadMaterialTextures(mat, aiTextureType_SPECULAR, "specTex");
            textures.insert(textures.end(), specMaps.begin(), specMaps.end());
        }
    }


    return Mesh(vertices, indices, textures);
}

std::vector<Texture2D> Model::LoadMaterialTextures(const aiMaterial* mat, const aiTextureType type, const std::string& typeName) {
    std::vector<Texture2D> textures;
    for (uint32_t i = 0; i < mat->GetTextureCount(type); i++) {
        aiString str;
        mat->GetTexture(type, i, &str);


        bool skip = false;
        for (uint32_t j = 0; j < this->loadedTextures.size(); j++) {
            if (std::strcmp(loadedTextures[j].filename.data(), str.C_Str()) == 0) {
                textures.push_back(loadedTextures[j]);
                skip = true;
                break;
            }
        }

        if (!skip) {
            Texture2D tex;
            tex.type     = typeName;
            tex.filename = std::string(str.C_Str());
            tex.id       = WFileOps::LoadTexFromFs(this->directory, tex.filename);
            textures.push_back(tex);
            this->loadedTextures.push_back(tex);
        }
    }

    return textures;
}
