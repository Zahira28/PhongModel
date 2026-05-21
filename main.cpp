#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Model.h"
#include <iostream>

// Variabel Global untuk Kamera dan Kontrol Mouse
float jarakKamera = 7.0f;
float sudutX = 0.0f;
float sudutY = 0.0f;
bool klikKiri = false;
double posisiXTerakhir = 0.0;
double posisiYTerakhir = 0.0;

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    jarakKamera -= (float)yoffset * 0.5f; // Sensitivitas zoom
    if (jarakKamera < 2.0f) jarakKamera = 2.0f;   // Batas paling dekat
    if (jarakKamera > 20.0f) jarakKamera = 20.0f; // Batas paling jauh
}

int main() {
    // 1. INISIALISASI GLFW & CONFIG WINDOW
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL 3D - Phong Shading", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Daftarkan fungsi scroll ke GLFW
    glfwSetScrollCallback(window, scroll_callback);

    // 2. INISIALISASI GLAD & GRAPHICS SETTING
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Gagal inisialisasi GLAD!" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    // 3. LOAD SHADER & MODEL 3D
    Shader programShader("shader.vs", "shader.fs");

    Model gambar;
    gambar.loadModel("assets/Realistic Tea Cup Saucer.obj");

    // 4. SETTING PARAMETER LAMPU & WARNA OBJEK
    glm::vec3 posisiLampu(1.2f, 2.0f, 2.0f);

    // Warna
    glm::vec3 warnaGambar(0.8f, 1.0f, 0.8f);

    // 5. MAIN GAME LOOP (PROSES RENDER)
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Kontrol Mouse Klik-Drag
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
            if (!klikKiri) {
                posisiXTerakhir = xpos;
                posisiYTerakhir = ypos;
                klikKiri = true;
            }

            double deltaX = xpos - posisiXTerakhir;
            double deltaY = ypos - posisiYTerakhir;

            sudutX += (float)deltaX * 0.3f;
            sudutY += (float)deltaY * 0.3f;

            posisiXTerakhir = xpos;
            posisiYTerakhir = ypos;
        }
        else {
            klikKiri = false;
        }

        programShader.use();

        // Kirim data ke fragment shader
        programShader.setVec3("lightPos", posisiLampu.x, posisiLampu.y, posisiLampu.z);
        programShader.setVec3("viewPos", 0.0f, 0.0f, jarakKamera); // Dinamis mengikuti scroll zoom
        programShader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
        programShader.setVec3("objectColor", warnaGambar.x, warnaGambar.y, warnaGambar.z);

        // Matriks Kamera & Proyeksi
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)800 / (float)600, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, jarakKamera), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        // MATRIKS MODEL (TRANSLATE -> ROTATE -> SCALE)
        glm::mat4 model = glm::mat4(1.0f);

        // 1. Geser ke bawah sedikit biar pas di tengah layar
        model = glm::translate(model, glm::vec3(0.0f, -0.5f, 0.0f));

        // 2. Putar berdasarkan pergerakan kursor mouse
        model = glm::rotate(model, glm::radians(sudutX), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(sudutY), glm::vec3(1.0f, 0.0f, 0.0f));

        // 3. Kecilkan ukuran bawaan cangkir giga biar pas di layar
        model = glm::scale(model, glm::vec3(0.8f, 0.8f, 0.8f));

        programShader.setMat4("projection", projection);
        programShader.setMat4("view", view);
        programShader.setMat4("model", model);

        gambar.Draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}