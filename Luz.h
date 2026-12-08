#ifndef PRACTICA1_LUZ_H
#define PRACTICA1_LUZ_H

#include <glm/glm.hpp>
#include <string>

namespace PAG {

    // Emun con los cuatro tipos de luces
    enum class TipoLuz {
        AMBIENTE,
        PUNTUAL,
        DIRECCIONAL,
        FOCO
    };

    /**
     * @brief Clase encargada de representar una fuente luminosa en la escena.
     */
    class Luz {
        private:
            // Tipo de luz y bool para comprobar que esté encendida
            TipoLuz tipo = TipoLuz::PUNTUAL;
            bool encendida = true;

            // Intensidades de color de la luz
            glm::vec3 Ia = glm::vec3(0.2f, 0.2f, 0.2f); // Ambiente
            glm::vec3 Id = glm::vec3(0.8f, 0.8f, 0.8f); // Difusa
            glm::vec3 Is = glm::vec3(1.0f, 1.0f, 1.0f); // Especular

            // Geometría de la luz (en espacio del mundo)
            glm::vec3 posicion  = glm::vec3(0.0f, 0.0f, 0.0f);
            glm::vec3 direccion = glm::vec3(0.0f, 0.0f, 0.0f);

            // Parámetros exclusivos del foco (Spot light)
            float gamma = 20.0f;           // Ángulo de apertura en grados
            float exponenteBordes = 50.0f; // Suavizado de bordes (s)

        public:

            // Constructores y destructor
            Luz();
            Luz(TipoLuz tipoInicial);
            ~Luz();

            // Getters y Setters
            TipoLuz getTipo() const;
            void setTipo(TipoLuz nuevoTipo);

            bool isEncendida() const;
            void setEncendida(bool estado);

            glm::vec3& getIa();
            void setIa(const glm::vec3& color);

            glm::vec3& getId();
            void setId(const glm::vec3& color);

            glm::vec3& getIs();
            void setIs(const glm::vec3& color);

            glm::vec3& getPosicion();
            void setPosicion(const glm::vec3& pos);

            glm::vec3& getDireccion();
            void setDireccion(const glm::vec3& dir);

            float getGamma() const;
            void setGamma(float anguloGrados);

            float getExponenteBordes() const;
            void setExponenteBordes(float s);

            std::string getNombreSubrutina() const;

            // Método para obtener y enviar los datos de a luz al shader
            void aplicar(unsigned int idSP, const glm::mat4& view) const;
    };
}

#endif // PRACTICA1_LUZ_H