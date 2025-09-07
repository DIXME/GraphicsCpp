#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <Init.hpp>

float fov = 45;
int aspectA = 4;
int aspectB = 3;
float aspect  = aspectA / aspectB;
float near = 0.1f;
float far  = 1000.0f;
float numba = 0.1;

glm::mat4 projection = glm::perspective(glm::radians(fov), aspect, near, far);

void updateProjectionMatrix(){
    GLint shadrLoc = glGetUniformLocation(shaderProgram,"projection");
    projection = glm::perspective(glm::radians(fov), aspect, near, far);
    glUseProgram(shaderProgram);
    glUniformMatrix4fv(shadrLoc,1,GL_FALSE,glm::value_ptr(projection));
}

void updateFragmentShaderColor(){
    GLint shadrLoc = glGetUniformLocation(shaderProgram,"numba");
    glUseProgram(shaderProgram);
    glUniform1f(shadrLoc,numba);
}