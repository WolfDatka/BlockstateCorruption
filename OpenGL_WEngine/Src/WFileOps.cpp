#include "WFileOps.h"

std::string WFileOps::ReadFile(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("[ERR] Failed to open file: " + path);
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

uint32_t WFileOps::LoadTexFromFs(const std::string& directory, const std::string& filename) {
    const std::string path = std::format("{}/{}", directory, filename);
    WLogger::Log(std::format("Loading texture from fs, path: {}", path));

    uint32_t textureID;
    int32_t  width, height, nrComponents;
    uint8_t* data = stbi_load(path.c_str(), &width, &height, &nrComponents, 0);

    if (data) {
        GLenum format;

        if      (nrComponents == 1) { format = GL_RED;  }
        else if (nrComponents == 3) { format = GL_RGB;  }
        else if (nrComponents == 4) { format = GL_RGBA; }

        glGenTextures(1, &textureID);

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        /* Texture wrapping + filtering options */ {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        }

        glBindTexture(GL_TEXTURE_2D, 0);
    }
    else {
        WLogger::Err(std::format("Failed to load texture from fs at path: {}", path));
    }
    stbi_image_free(data);

    return textureID;
}
