#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

int main() {
    // 1. Inisialisasi GLFW
    if (!glfwInit()) return -1;

    // 2. Buat Window
    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Proyek Orang 3", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // 3. Inisialisasi GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Gagal menginisialisasi GLAD!" << std::endl;
        return -1;
    }

    // 4. Main Loop
    while (!glfwWindowShouldClose(window)) {
        // Warna background (R, G, B, Alpha)
        glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}