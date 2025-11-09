#ifndef TEXTURE_H
#define TEXTURE_H

#include <glm/glm.hpp>

#include <string>

struct Texture2D {
    uint32_t id;
    std::string type;
    std::string filename;
};

#endif
