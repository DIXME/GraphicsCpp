#include <Shaders.hpp>
#include <stb/stb_image.h>
#include <expected>
#include <format>

struct Image {
    int width, height, channels;
    unsigned char* data;
};

std::expected<Image, std::string> openImage(std::string imagePath){
    int width, height, nr;
    unsigned char *data = stbi_load("path/to/your/image.jpg", &width, &height, &nr, 0);
    if(!data){
        std::println("[FAILED] failed opening image @{}",imagePath);
        return std::unexpected(std::format("[FAILED] failed opening image @{}",imagePath));
    }
    return Image{width:width,height:height,channels:nr,data:data};
}

std::expected<GLuint, std::string> CreateTexture(std::string imagePath){
    GLuint texture;
    Image image;
    auto imageR = openImage(imagePath);

    if(!imageR){
        image = imageR.value();
    } else {
        return std::unexpected(imageR.error());
    }

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glGenerateMipmap(GL_TEXTURE_2D);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,image.width,image.height,0,GL_RGB,GL_FLOAT,image.data);
    stbi_image_free()
    return texture;
}