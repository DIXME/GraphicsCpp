#include <print>
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <string>
#include <unordered_map>
#include <VaoVboEbo.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

int  width   = 800;
int  height  = 600;
const char title[] = "OpenGL";

GLFWwindow* window;
GLuint shaderProgram;

std::unordered_map<std::string, MeshShaderInputs> sharedMSI;

bool init() {
    std::println("[STARTING] glfw & glad initalization");

    if(!glfwInit()){
        std::println("[FAILED] glfw initlization");
        return false;
    }

    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if(!window){
        std::println("[FAILED] glfw window creation");
        return false;
    }

    glfwMakeContextCurrent(window);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::println("[FAILED] glad initalization");
        return false;
    }

    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 460");

    glEnable(GL_DEPTH_TEST);

    std::println("[SUCSESS] glfw & glad initalization");
    return true;
}