#include <glad/glad.h>
#include <vector>
#include <string>
#include <unordered_map>

class MeshShaderInputs {
public:
    GLuint VAO, VBO, EBO;

    MeshShaderInputs(){
        glGenVertexArrays(1, &this->VAO);
        glGenBuffers(1, &this->VBO);
        glGenBuffers(1, &this->EBO);
    }
};

void makeMeshShaderInputs(std::unordered_map<std::string, MeshShaderInputs>& shared, std::vector<std::string> names){
    // list of meshes that will share a vao vbo ebos => hash map to access and store them better
    for(const std::string name : names){
        shared[name] = MeshShaderInputs();
    }
}