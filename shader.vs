#version 330 core
layout (location = 0) in vec3 aPos;       // Ambil posisi titik objek dari file .obj
layout (location = 1) in vec3 aNormal;    // Ambil arah permukaan objek untuk lampu
layout (location = 2) in vec2 aTexCoords; // BARU: Ambil koordinat UV peta gambar dari .obj

// Data yang dioper/dikirim ke Fragment Shader (.fs)
out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;                      

// Matriks (Kamera & Dunia 3D)
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    // Hitung posisi pasti objek di dunia 3D
    FragPos = vec3(model * vec4(aPos, 1.0));
    
    // Ambil data normal dan pastiin tetep akurat walau objeknya diputer
    Normal = mat3(transpose(inverse(model))) * aNormal;  
    
    // Salurkan koordinat gambar agar bisa dibaca .fs
    TexCoords = aTexCoords; 
    
    // Kirim posisi akhir ke layar komputer
    gl_Position = projection * view * vec4(FragPos, 1.0);
}