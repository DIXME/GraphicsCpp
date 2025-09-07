#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <iostream>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include <Shaders.hpp>
#include <WorldSpace.hpp>

void setupCube() {
    // Cube vertices with positions (x,y,z) and colors (r,g,b)
    float vertices[] = {
        // positions         // colors
        -0.5f, -0.5f, -0.5f, 1, 0, 0,
         0.5f, -0.5f, -0.5f, 0, 1, 0,
         0.5f,  0.5f, -0.5f, 0, 0, 1,
        -0.5f,  0.5f, -0.5f, 1, 1, 0,
        -0.5f, -0.5f,  0.5f, 1, 0, 1,
         0.5f, -0.5f,  0.5f, 0, 1, 1,
         0.5f,  0.5f,  0.5f, 1, 1, 1,
        -0.5f,  0.5f,  0.5f, 0, 0, 0
    };

    unsigned int indices[] = {
        // back face
        0, 1, 2, 2, 3, 0,
        // front face
        4, 5, 6, 6, 7, 4,
        // left face
        0, 4, 7, 7, 3, 0,
        // right face
        1, 5, 6, 6, 2, 1,
        // top face
        3, 2, 6, 6, 7, 3,
        // bottom face
        0, 1, 5, 5, 4, 0
    };

    MeshShaderInputs cube;
    glGenVertexArrays(1, &cube.VAO);
    glGenBuffers(1, &cube.VBO);
    glGenBuffers(1, &cube.EBO);

    glBindVertexArray(cube.VAO);

    // VBO
    glBindBuffer(GL_ARRAY_BUFFER, cube.VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cube.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute (location = 0 in vertex shader)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // color attribute (location = 1 in vertex shader)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // unbind VAO (safe)
    glBindVertexArray(0);
    // do NOT unbind EBO while VAO is bound, VAO keeps that state

    sharedMSI.emplace("cube", cube);
}

void DrawCube(glm::vec3 pos, glm::vec3 size, glm::mat4 view, glm::mat4 projection) {
    glUseProgram(shaderProgram);

    glm::mat4 model = glm::translate(glm::mat4(1.0f), pos);
    model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(0.5f,1.0f,0.0f));
    model = glm::scale(model, size);

    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"model"),1,GL_FALSE,glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"view"),1,GL_FALSE,glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"projection"),1,GL_FALSE,glm::value_ptr(projection));

    glBindVertexArray(sharedMSI["cube"].VAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void drawGUI(){
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Control Projection!");
    ImGui::Text("- Control The Projection Shader");
    if(ImGui::SliderFloat("<-FOV",&fov,10,120)){
        updateProjectionMatrix();
    };
    ImGui::SetNextItemWidth(80.0f);
    if(ImGui::SliderInt("/##aspectA",&aspectA,1,26)){
        aspect  = aspectA / aspectB;
        updateProjectionMatrix();
    }; ImGui::SameLine();
    ImGui::SetNextItemWidth(80.0f);
    if(ImGui::SliderInt("<-aspect##aspectB",&aspectB,1,26)){
        aspect  = aspectA / aspectB;
        updateProjectionMatrix();
    };
    if(ImGui::SliderFloat("<-near",&near,0.1,100)){
        updateProjectionMatrix();
    };
    if(ImGui::SliderFloat("<-far",&far,1,1000)){
        updateProjectionMatrix();
    };
    ImGui::Text("- Control the Fragment Shader");
    if(ImGui::SliderFloat("<-numba",&numba,0,1)){
        updateFragmentShaderColor();
    };
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}



int main() {
    if(!init()){ return -1; }

    shaderProgram = CreateShaderProgram("shaders/vertex.glsl","shaders/fragment.glsl");

    setupCube();

    glm::mat4 view = glm::lookAt(glm::vec3(0,0,3), glm::vec3(0,0,0), glm::vec3(0,1,0));

    while(!glfwWindowShouldClose(window)) {
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        DrawCube(glm::vec3(0,0,0), glm::vec3(1,1,1), view, projection);
        drawGUI();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
