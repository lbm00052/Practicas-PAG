#version 410

layout (location = 0) in vec3 posicion;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 position; // Posición del vértice en espacio de visión
out vec3 vNormal;  // Normal del vértice en espacio de visión
out vec2 vTexCoords;  // Coordenadas de textura

void main(){
    mat4 modelView = view * model;

    // Transformamos posición y normal al espacio de visión
    position = vec3(modelView * vec4(posicion, 1.0));
    // Usamos la matriz normal (traspuesta de la inversa) para evitar deformaciones al escalar
    vNormal = normalize(mat3(transpose(inverse(modelView))) * normal);
    vTexCoords = texCoord;

    gl_Position = projection * vec4(position, 1.0);
}