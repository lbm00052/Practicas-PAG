#include "Modelo.h"
#include <glad/glad.h>
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

namespace PAG{

    // Constructor
    Modelo::Modelo() {}

    // Destructor
    Modelo::~Modelo() {
        if ( idVBO != 0 ){
            glDeleteBuffers ( 1, &idVBO );
        }
        if ( idIBO != 0 ){
            glDeleteBuffers ( 1, &idIBO );
        }
        if ( idVAO != 0 ){
            glDeleteVertexArrays ( 1, &idVAO );
        }
        if (idVBOColor != 0){
            glDeleteBuffers(1, &idVBOColor);
        }
        if (idVBONormales != 0){
            glDeleteBuffers(1, &idVBONormales);
        }
        if (idVBOTexturas != 0) {
            glDeleteBuffers(1, &idVBOTexturas);
        }
    }

    // Dibuja la geometría del modelo en pantalla
    void Modelo::dibujar() {
        glBindVertexArray(idVAO); // Activa el VAO
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, idIBO); // Activa el IBO
        glDrawElements(GL_TRIANGLES, numIndices, GL_UNSIGNED_INT, nullptr); // Pinta la geometría
    }

    // Crea un triángulo
    void Modelo::crearTriangulo() {
        vertices.clear();
        normales.clear();
        texCoords.clear();
        indices.clear();

        vertices = {-0.5f, -0.5f, 0.0f,
                     0.5f, -0.5f, 0.0f,
                     0.0f,  0.5f, 0.0f};
        normales = {0.0f, 0.0f, 1.0f,
                    0.0f, 0.0f, 1.0f,
                    0.0f, 0.0f, 1.0f};
        texCoords = {0.0f, 0.0f,
                     1.0f, 0.0f,
                     0.5f, 1.0f};
        indices = {0, 1, 2};

        numIndices = indices.size();
        crearModelo();
    }

    /**
     * Método para crear el VAO para el modelo a renderizar
     */
    void Modelo::crearModelo() {

        // Crea el VAO
        glGenVertexArrays(1, &idVAO);
        if (idVAO == 0) {
            throw std::runtime_error("[ERROR] No se pudo generar el VAO.");
        }
        glBindVertexArray(idVAO); // Activa el VAO
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al hacer glBindVertexArray.");
        }

        // Crea el VBO (location = 0)
        glGenBuffers(1, &idVBO);
        if (idVBO == 0) {
            throw std::runtime_error("[ERROR] No se pudo generar el VBO.");
        }
        glBindBuffer(GL_ARRAY_BUFFER, idVBO); // Activa el VBO
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al hacer glBindBuffer(GL_ARRAY_BUFFER).");
        }
        // Transfiere la información para rellenar el VBO
            // A que VBO se transfiere, tamaño de los datos, los datos, uso de los datos
        glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al cargar datos en el VBO (glBufferData).");
        }

        // Cómo están organizados los datos de un atributo de vértice en el VBO activo
            // parametros: id del atributo, "cuantos hay", tipo del atributo, ¿se normaliza?, separación entre el primer
            // atributo de este tipo y el siguiente, punto donde se encuentre al primer atributo
            // posición → location = 0
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo en glVertexAttribPointer.");
        }
        glEnableVertexAttribArray(0); // Activa un atributo (en este caso posiciones) de vértice almacenado en el VAO activo
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo en glEnableVertexAttribArray(0).");
        }

        // Crear el VBO de normales (location = 1)
        glGenBuffers(1, &idVBONormales);
        if (idVBONormales == 0) {
            throw std::runtime_error("[ERROR] No se pudo generar el VBO de normales.");
        }
        glBindBuffer(GL_ARRAY_BUFFER, idVBONormales); // Activa el VBO
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al hacer glBindBuffer(GL_ARRAY_BUFFER).");
        }
        // Transfiere la info para rellenar el VBO de normales
        glBufferData(GL_ARRAY_BUFFER, normales.size() * sizeof(float), normales.data(), GL_STATIC_DRAW);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al cargar datos en el VBO (glBufferData).");
        }
        // Cómo están organizados los datos de un atributo de normal en el VBO activo
            // normal → location = 1
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo en glVertexAttribPointer.");
        }
        glEnableVertexAttribArray(1); // Activa un atributo (en este caso normales) de vértice almacenado en el VAO activo
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo en glEnableVertexAttribArray(1).");
        }

        // Crear el VBO para las coordenadas de la textura (location = 2)
        glGenBuffers(1, &idVBOTexturas);
        if (idVBOTexturas == 0) {
            throw std::runtime_error("[ERROR] No se pudo generar el VBO de coordenadas de textura.");
        }
        glBindBuffer(GL_ARRAY_BUFFER, idVBOTexturas);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al hacer glBindBuffer(GL_ARRAY_BUFFER) para UVs.");
        }
        // Transfiere la info para rellenar el VBO de las coordenadas de textura
        glBufferData(GL_ARRAY_BUFFER, texCoords.size() * sizeof(float), texCoords.data(), GL_STATIC_DRAW);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al cargar datos en el VBO de UVs.");
        }
        // Cómo están organizados los datos de un atributo de coordenadas de textura en el VBO activo
            // cordenadas de textura → location = 2
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo en glVertexAttribPointer(2).");
        }
        glEnableVertexAttribArray(2); // Activa un atributo (en este caso las coordenadas de textura) de vértice almacenado en el VAO activo
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo en glEnableVertexAttribArray(2).");
        }

        // Crea el IBO
        glGenBuffers(1, &idIBO);
        if (idIBO == 0) {
            throw std::runtime_error("[ERROR] No se pudo generar el IBO.");
        }
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, idIBO); // Activa el IBO
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al hacer glBindBuffer(GL_ELEMENT_ARRAY_BUFFER).");
        }
        // Transfiere la infomación (los índices) para rellenar el IBO
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
        if (glGetError() != GL_NO_ERROR) {
            throw std::runtime_error("[ERROR] Fallo al cargar datos en el IBO (glBufferData).");
        }
    }

    // Getter para la matriz de modelado
    glm::mat4 &Modelo::getModelMatrix() {
        return model;
    }

    // Getters de las matrices para las transformaciones
    glm::vec3& Modelo::getTraslacion() {
        return traslacion;
    }
    glm::vec3& Modelo::getRotacion() {
        return rotacion;
    }
    glm::vec3& Modelo::getEscala() {
        return escala;
    }

    // Getter y setter para el material del modelo
    Material& Modelo::getMaterial() {
        return material;
    }
    void Modelo::setMaterial(const Material& mat) {
        material = mat;
    }

    // Getter y Setter para el modo de visualización ---
    ModoVisualizacion Modelo::getModoVisualizacion() const {
        return modoVis;
    }
    void Modelo::setModoVisualizacion(ModoVisualizacion modo) {
        modoVis = modo;
    }

    // Actualiza la matriz de modelado
    void Modelo::actualizarMatrizModelo() {

        model = glm::mat4(1.0f);

        model = glm::translate(model,traslacion);

        model = glm::rotate(model,glm::radians(rotacion.x),glm::vec3(1,0,0));
        model = glm::rotate(model,glm::radians(rotacion.y),glm::vec3(0,1,0));
        model = glm::rotate(model,glm::radians(rotacion.z),glm::vec3(0,0,1));

        model = glm::scale(model,escala);
    }

    // Carga objetos obj
    void Modelo::cargarOBJ(const std::string &ruta) {

        // Limpia los vectores
        vertices.clear();
        normales.clear();
        texCoords.clear();
        indices.clear();
        
        Assimp::Importer importer;
        // Se piede a assimp que genere normales savizadas si el .obj no las trae
        const aiScene* escena = importer.ReadFile(ruta, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices);

        if (!escena){
            throw std::runtime_error(importer.GetErrorString());
        }

        aiMesh* mesh = escena->mMeshes[0];

        for(unsigned int i = 0; i < mesh->mNumVertices; i++) {
            vertices.push_back(mesh->mVertices[i].x);
            vertices.push_back(mesh->mVertices[i].y);
            vertices.push_back(mesh->mVertices[i].z);

            // Extrae las normales (o las asigna si .obj no tiene)
            if (mesh->HasNormals()) {
                normales.push_back(mesh->mNormals[i].x);
                normales.push_back(mesh->mNormals[i].y);
                normales.push_back(mesh->mNormals[i].z);
            } else {
                normales.push_back(0.0f);
                normales.push_back(1.0f);
                normales.push_back(0.0f);
            }

            // Extrae las coordenadas de textura (canal 0) si existen
            if (mesh->HasTextureCoords(0)) {
                texCoords.push_back(mesh->mTextureCoords[0][i].x);
                texCoords.push_back(mesh->mTextureCoords[0][i].y);
            } else {
                texCoords.push_back(0.0f);
                texCoords.push_back(0.0f);
            }
        }

        for(unsigned int i = 0; i < mesh->mNumFaces;i++) {
            aiFace cara = mesh->mFaces[i];

            for(unsigned int j = 0; j < cara.mNumIndices; j++){
                indices.push_back(cara.mIndices[j]);
            }
        }

        numIndices = indices.size();
    }

    void Modelo::setTextura(std::shared_ptr<Textura> tex){
        material.textura = tex;
    }

    std::shared_ptr<Textura> Modelo::getTextura() const{
        return material.textura;
    }

    bool Modelo::tieneTextura() const{
        return material.textura != nullptr && material.textura->getId() != 0;
    }
}