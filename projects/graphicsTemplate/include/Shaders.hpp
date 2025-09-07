#include <glad/glad.h>
#include <string>
#include <print>
#include <fstream>
#include <sstream>

std::string FileToString(const std::string& path){
    // File => File Content As String
    std::ifstream file(path);
    if(!file.is_open()){
        std::println("[FAILED] to open shader {}", path);
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint CompileShader(GLenum type, const std::string& src){
    // Complies Shader
    GLuint shader = glCreateShader(type);
    const char* srcCstr = src.c_str();
    glShaderSource(shader, 1, &srcCstr, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success){
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::println("[FAILED] Shader compliation: {}", infoLog);
    }

    return shader;
}

GLuint CreateShaderProgram(const std::string& vertexPath, const std::string& fragmentPath){
    std::string vertSource = FileToString(vertexPath);
    std::string fragSource = FileToString(fragmentPath);

    GLuint vertexShader    = CompileShader(GL_VERTEX_SHADER, vertSource);
    GLuint fragmentShader  = CompileShader(GL_FRAGMENT_SHADER, fragSource);

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program); // must link

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if(!success){
        char infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::println("[FAILED] Shader Program linking: {}", infoLog);
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}