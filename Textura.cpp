#include "Textura.h"
#include "lodepng.h"
#include <glad/glad.h>
#include <vector>
#include <cstring>
#include <stdexcept>

namespace PAG {

    // Constructor por defecto
    Textura::Textura() {}

    // Constructor parametrizado
    Textura::Textura(const std::string& ruta) {
        cargarPNG(ruta);
    }

    // Destructor
    Textura::~Textura() {
        if (idTextura != 0) {
            glDeleteTextures(1, &idTextura);
            idTextura = 0;
        }
    }

    // Método para cargar la imagen, voltearla y subirla a la GPU
    void Textura::cargarPNG(const std::string& ruta) {
        std::vector<unsigned char> imagen;
        unsigned w = 0, h = 0;

        // Decodificación del archivo PNG con LodePNG (siempre devuelve RGBA de 4 canales)
        unsigned error = lodepng::decode(imagen, w, h, ruta);
        if (error) {
            throw std::runtime_error("[ERROR] No se pudo cargar la textura '" + ruta +
                                     "': " + lodepng_error_text(error));
        }

        // Voltero vertical de la imagen (PNG tiene Y=0 arriba; OpenGL tiene Y=0 abajo)
        const unsigned int bytesPorFila = w * 4; // 4 porque son 4 canales de color
        std::vector<unsigned char> filaTemporal(bytesPorFila);

            // Se intercambian las filas: la primera por la última (y viceversa), la segunda por la penúltima...
        for (unsigned int y = 0; y < h / 2; y++) {
            unsigned char* filaSuperior = imagen.data() + y * bytesPorFila;
            unsigned char* filaInferior = imagen.data() + (h - 1 - y) * bytesPorFila;

            std::memcpy(filaTemporal.data(), filaSuperior, bytesPorFila);
            std::memcpy(filaSuperior, filaInferior, bytesPorFila);
            std::memcpy(filaInferior, filaTemporal.data(), bytesPorFila);
        }

        // Si ya había una textura cargada en este objeto, se libera antes de crear la nueva
        if (idTextura != 0) {
            glDeleteTextures(1, &idTextura);
            idTextura = 0;
        }

        // Generación y configuración de la textura en OpenGL
        glGenTextures(1, &idTextura);
        if (idTextura == 0) {
            throw std::runtime_error("[ERROR] No se pudo generar el identificador de textura OpenGL.");
        }

        glBindTexture(GL_TEXTURE_2D, idTextura);

        // Modos de repetición (wrapping) en ejes S (U) y T (V)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        // Filtros de minificación (con mipmaps trilineales) y magnificación (bilineal)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Transferencia de los píxeles a la GPU y generación de los mipmaps
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, imagen.data());
        if (glGetError() != GL_NO_ERROR) {
            glBindTexture(GL_TEXTURE_2D, 0);
            glDeleteTextures(1, &idTextura);
            idTextura = 0;
            throw std::runtime_error("[ERROR] Fallo al transferir la textura a la GPU (glTexImage2D).");
        }

        glGenerateMipmap(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, 0); // Se desactiva la textura para no modificarla por error

        this->ancho = w;
        this->alto = h;
        this->rutaArchivo = ruta;
    }

    // Método para activar la textura en la unidad de textura indicada
    void Textura::activar(unsigned int unidad) const {
        glActiveTexture(GL_TEXTURE0 + unidad);
        glBindTexture(GL_TEXTURE_2D, idTextura);
    }

    // Getters
    GLuint Textura::getId() const {
        return idTextura;
    }

    unsigned int Textura::getAncho() const {
        return ancho;
    }

    unsigned int Textura::getAlto() const {
        return alto;
    }

    const std::string& Textura::getRuta() const {
        return rutaArchivo;
    }
}