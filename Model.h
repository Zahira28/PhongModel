#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

class Model {
public:
    std::vector<Mesh> meshes;
    std::string directory;

    // Fungsi utama yang akan dipanggil di main.cpp untuk meload model Audi R8
    void loadModel(std::string const& path) {
        Assimp::Importer importer;
        // aiProcess_Triangulate: Memastikan semua poligon dibentuk jadi segitiga
        // aiProcess_FlipUVs: Membalik koordinat tekstur agar tidak terbalik di OpenGL
        const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
            std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
            return;
        }
        directory = path.substr(0, path.find_last_of('/'));

        // Mulai memproses node utama dari struktur data objek 3D
        processNode(scene->mRootNode, scene);
    }

    // Fungsi untuk merender semua sub-mesh yang ada di dalam model mobil
    void Draw() {
        for (unsigned int i = 0; i < meshes.size(); i++) {
            glBindVertexArray(meshes[i].VAO);
            glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(meshes[i].indices.size()), GL_UNSIGNED_INT, 0);
            glBindVertexArray(0);
        }
    }

private:
    // Menelusuri semua komponen object (misal bodi, ban, dll secara hierarki)
    void processNode(aiNode* node, const aiScene* scene) {
        for (unsigned int i = 0; i < node->mNumMeshes; i++) {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }
        for (unsigned int i = 0; i < node->mNumChildren; i++) {
            processNode(node->mChildren[i], scene);
        }
    }

    // Mengonversi data mentah Assimp menjadi struct Vertex OpenGL milik kita
    Mesh processMesh(aiMesh* mesh, const aiScene* scene) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Vertex vertex;
            glm::vec3 vector;

            // 1. Posisi Vertex
            vector.x = mesh->mVertices[i].x;
            vector.y = mesh->mVertices[i].y;
            vector.z = mesh->mVertices[i].z;
            vertex.Position = vector;

            // 2. Vektor Normal (Penting untuk Phong Lighting milik Orang 1!)
            if (mesh->HasNormals()) {
                vector.x = mesh->mNormals[i].x;
                vector.y = mesh->mNormals[i].y;
                vector.z = mesh->mNormals[i].z;
                vertex.Normal = vector;
            }

            // 3. Koordinat Tekstur / UV
            if (mesh->mTextureCoords[0]) {
                glm::vec2 vec;
                vec.x = mesh->mTextureCoords[0][i].x;
                vec.y = mesh->mTextureCoords[0][i].y;
                vertex.TexCoords = vec;
            }
            else {
                vertex.TexCoords = glm::vec2(0.0f, 0.0f);
            }
            vertices.push_back(vertex);
        }

        // Ambil data indices untuk dioper ke EBO (Element Buffer)
        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                indices.push_back(face.mIndices[j]);
        }

        return Mesh(vertices, indices);
    }
};