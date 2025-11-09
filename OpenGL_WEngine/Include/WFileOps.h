#ifndef W_FILE_OPS_H
#define W_FILE_OPS_H

#include <glad.h>

#include <fstream>
#include <sstream>
#include <string>
#include <format>
#include <stdexcept>

#include <WLogger.h>
#include <stb_image.h>

namespace WFileOps {
    std::string ReadFile(const std::string& path);
    uint32_t LoadTexFromFs(const std::string& directory, const std::string& filename);
}

#endif
