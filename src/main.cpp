#include <cstring>
#include <fstream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <sstream>

void processInput(GLFWwindow *window);

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

namespace util {

    std::string ReadFile(const std::string& path) {

        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Failed to open shader: " << path << std::endl;
            return "error";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
}

int main() {
    // without this initialization program doesn't work
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Fedora", nullptr, nullptr);
    if (window == NULL) {
        std::cout << "Failed to create window";
        glfwTerminate();
        return -1;
    }

    // tells opengl that we work specifically with this window
    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    // we want to initialize GLAD before we call any OpenGL function
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }


    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    unsigned int VBO;
    // generating a vertex buffer and binding it to the VBO id
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // keep in mind that the executable is located in build folder (relative path ../src/shaders/vertex_shader.vert)
    const std::string vertexShaderSourceString = util::ReadFile("/home/max/CLionProjects/opengl/src/shaders/vertex_shader.vert");
    // std::cout << vertexShaderSourceString;
    const char *vertexShaderSource = vertexShaderSourceString.c_str();

    // using glsl configuration we compile the shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    // attach the shader source code to the shader object and compile the shader
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // it's a good practice to add error catching
    int compilationSuccess;
    char log[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &compilationSuccess);
    if (!compilationSuccess) {
        glGetShaderInfoLog(vertexShader, 512, NULL, log);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << log << std::endl;
    }
    // clear for future logging usage
    std::memset(log, 0, sizeof(log));


    while (!glfwWindowShouldClose(window)) {

        processInput(window);

        glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

