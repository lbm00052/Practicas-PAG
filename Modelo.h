#ifndef PRACTICA1_MODELO_H
#define PRACTICA1_MODELO_H

#include <glm/glm.hpp>
#include <glm/mat4x4.hpp>
#include <string>
#include <memory>
#include "Textura.h"

// Aquí no puedo poner el include de glad porque da problemas de
// dependencias (la biblioteca glad se propagaba a una clase que
// ya la incluía), por lo que, como GLuint es un unsigned int pongo
// esto para que tome donde ponga GLuint como unsigned int
using GLuint = unsigned int;

namespace PAG {

    // Estructura para agrupar las propiedades del material
    struct Material {
        glm::vec3 ambiente = glm::vec3(0.1f, 0.1f, 0.1f);
        glm::vec3 difuso   = glm::vec3(0.8f, 0.8f, 0.8f);
        glm::vec3 especular= glm::vec3(1.0f, 1.0f, 1.0f);
        float exponenteEspecular = 32.0f;
        // Textura asociada al material (nullptr si no tiene)
            // std::shared_ptr, puntero inteligente de propiedad compartida
            // permite que varios objetos compartan la misma instancia (así
            // dos objetos pueden tener la misma textura sin tener que cargarlas
            // varias veces en memoria)
        std::shared_ptr<Textura> textura = nullptr;
    };

    // Enum para el modo de visualización (sólido, alambre o con textura)
    enum class ModoVisualizacion {
        SOLIDO, ALAMBRE, TEXTURA
    };

    /**
     * @brief Clase encargada de representar un modelo
     */
    class Modelo {
        private:

            // Identificadores de la geometría
            GLuint idVAO = 0;           // Identificador del vertex array object
            GLuint idVBO = 0;           // Identificador del vertex buffer object
            GLuint idIBO = 0;           // Identificador del index buffer object

            // Solo para VBO no entrelazado
            GLuint idVBOColor = 0;      // Identificador del VBO del color
            GLuint idVBONormales = 0;   // Identificador del VBO de las normales
            GLuint idVBOTexturas = 0;   // Identificador del VBO de las coordenadas de textura

            // Matriz de modelado
            glm::mat4 model = glm::mat4(1.0f);

            // Matrices para las transformaciones
            glm::vec3 traslacion = glm::vec3(0.0f);
            glm::vec3 rotacion = glm::vec3(0.0f);
            glm::vec3 escala = glm::vec3(1.0f);

            // Material del modelo
            Material material;

            // Modo de visualización por defecto (sólido)
            ModoVisualizacion modoVis = ModoVisualizacion::SOLIDO;

            // Vectores para los vertices, normales e indices del objeto
            std::vector<float> vertices;
            std::vector<float> normales;
            std::vector<float> texCoords;
            std::vector<unsigned int> indices;
            unsigned int numIndices = 0; // Numero de indices

        public:

            // Constructor
            Modelo();

            // Destructor
            ~Modelo();

            // Dibuja la geometría del modelo en pantalla
            void dibujar();

            // Método para crear el VAO para el modelo a renderizar
            void crearModelo();

            // Getter para la matriz de modelado
            glm::mat4& getModelMatrix();

            // Getters de las matrices para las transformaciones
            glm::vec3& getTraslacion();
            glm::vec3& getRotacion();
            glm::vec3& getEscala();

            // Getter y setter para el material del modelo
            Material& getMaterial();
            void setMaterial(const Material& mat);

            // Getter y Setter para el modo de visualización
            ModoVisualizacion getModoVisualizacion() const;
            void setModoVisualizacion(ModoVisualizacion modo);

            // Métodos para la textura del material (getter, setter y bool)
            void setTextura(std::shared_ptr<Textura> tex);
            std::shared_ptr<Textura> getTextura() const;
            bool tieneTextura() const;

            // Crea un triángulo
            void crearTriangulo();

            // Actualiza la matriz de modelado
            void actualizarMatrizModelo();

            // Carga objetos obj
            void cargarOBJ(const std::string& ruta);
    };
}

#endif //PRACTICA1_MODELO_H