#version 330 core
out vec4 FragColor;

// Tangkap data koordinat dan normal dari shader.vs
in vec3 FragPos;    
in vec3 Normal;     

// Variabel uniform wajib ditaruh di LUAR void main()
uniform vec3 lightPos;   
uniform vec3 viewPos;    
uniform vec3 lightColor; 
uniform vec3 objectColor; // SEKARANG SUDAH AMAN DI SINI, BES!

void main() {
    // 1. AMBIENT (Cahaya Lingkungan)
    float ambientStrength = 0.3; 
    vec3 ambient = ambientStrength * lightColor;
  	
    // 2. DIFFUSE (Gradasi Gelap Terang di Lengkungan Cangkir)
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos); 
    float diff = max(dot(norm, lightDir), 0.0);    
    vec3 diffuse = diff * lightColor;
    
    // 3. SPECULAR (Glossy Keramik Cangkir)
    float specularStrength = 0.7; 
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);  
    
    // Pangkat 32.0 bikin kilatan lampu di bodi cangkir kelihatan smooth dan glossy
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0); 
    vec3 specular = specularStrength * spec * lightColor;  
        
    // TOTAL AKHIR: Menggunakan objectColor yang dikirim dari main.cpp
    vec3 hasilAkhirWarna = (ambient + diffuse + specular) * objectColor;
    FragColor = vec4(hasilAkhirWarna, 1.0); 
}