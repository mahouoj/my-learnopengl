#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>

class Texture
{
public:
    unsigned int id;
    std::string type;
    std::string path;
    static unsigned int loadTexture(char const *path);
    static unsigned int initTexture(unsigned int width, unsigned int height);
};

#endif