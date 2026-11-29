#include "Luz.h"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>

namespace PAG {

    Luz::Luz() {} // Constructor por defecto
    Luz::~Luz() {} // Destructor

    // Constructor parametrizado
    Luz::Luz(TipoLuz tipoInicial) : tipo(tipoInicial) {}

    // Getters y Setters
    TipoLuz Luz::getTipo() const {
        return tipo;
    }
    void Luz::setTipo(TipoLuz nuevoTipo) {
        tipo = nuevoTipo;
    }

    bool Luz::isEncendida() const {
        return encendida;
    }
    void Luz::setEncendida(bool estado) {
        encendida = estado;
    }

    glm::vec3& Luz::getIa() {
        return Ia;
    }
    void Luz::setIa(const glm::vec3& color) {
        Ia = color;
    }

    glm::vec3& Luz::getId() {
        return Id;
    }
    void Luz::setId(const glm::vec3& color) {
        Id = color;
    }

    glm::vec3& Luz::getIs() {
        return Is;
    }
    void Luz::setIs(const glm::vec3& color) {
        Is = color;
    }

    glm::vec3& Luz::getPosicion() {
        return posicion;
    }
    void Luz::setPosicion(const glm::vec3& pos) {
        posicion = pos;
    }

    glm::vec3& Luz::getDireccion() {
        return direccion;
    }
    void Luz::setDireccion(const glm::vec3& dir) {
        direccion = dir;
    }

    float Luz::getGamma() const {
        return gamma;
    }
    void Luz::setGamma(float anguloGrados) {
        gamma = std::clamp(anguloGrados, 1.0f, 89.0f);
    }

    float Luz::getExponenteBordes() const {
        return exponenteBordes;
    }
    void Luz::setExponenteBordes(float s) {
        exponenteBordes = std::max(0.0f, s);
    }

    // Método para obtener y enviar los datos de a luz al shader
    void Luz::aplicar(unsigned int idSP, const glm::mat4 &view) const {
        const char* nombreSubrutina = "";
        switch (tipo) {
            case TipoLuz::AMBIENTE:
                nombreSubrutina = "colorAmbiente";
                break;

            case TipoLuz::PUNTUAL:
                nombreSubrutina = "colorPuntual";
                break;

            case TipoLuz::DIRECCIONAL:
                nombreSubrutina = "colorDireccional";
                break;

            case TipoLuz::FOCO:
                nombreSubrutina = "colorFoco";
                break;
        }

        GLuint idx = glGetSubroutineIndex(idSP, GL_FRAGMENT_SHADER, nombreSubrutina);
        if (idx != GL_INVALID_INDEX) {
            glUniformSubroutinesuiv(GL_FRAGMENT_SHADER, 1, &idx);
        }

        // Enviamos los datos de color y geometría en espacio de visión
        glUniform3fv(glGetUniformLocation(idSP, "Ia"), 1, glm::value_ptr(Ia));
        glUniform3fv(glGetUniformLocation(idSP, "Id"), 1, glm::value_ptr(Id));
        glUniform3fv(glGetUniformLocation(idSP, "Is"), 1, glm::value_ptr(Is));

        glm::vec3 posVision = glm::vec3(view * glm::vec4(posicion, 1.0f));
        glm::vec3 dirVision = glm::vec3(view * glm::vec4(direccion, 0.0f));
        glUniform3fv(glGetUniformLocation(idSP, "lightPosition"), 1, glm::value_ptr(posVision));
        glUniform3fv(glGetUniformLocation(idSP, "lightDirection"), 1, glm::value_ptr(dirVision));

        glUniform1f(glGetUniformLocation(idSP, "spotAngle"), gamma);
        glUniform1f(glGetUniformLocation(idSP, "spotExponent"), exponenteBordes);
    }
}