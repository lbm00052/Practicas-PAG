#ifndef PRACTICA1_TEXTURA_H
#define PRACTICA1_TEXTURA_H

#include <string>

using GLuint = unsigned int;

namespace PAG {

    /**
     * @brief Clase encargada de cargar imágenes PNG y gestionar su textura 2D en OpenGL.
     */
    class Textura {
        private:
            // Identificador de la textura
            GLuint idTextura = 0;
            // Ancho y alto de la imagen
            unsigned int ancho = 0;
            unsigned int alto = 0;
            // Ruta de la imagen
            std::string rutaArchivo = "";

        public:
            // Constructores y destructor
            Textura();
            Textura(const std::string& ruta);
            ~Textura();

            // Evitamos copias directas para no hacer doble glDeleteTextures sobre el mismo ID
            Textura(const Textura&) = delete;
            Textura& operator=(const Textura&) = delete;

            // Carga una imagen PNG desde disco, la voltea y la sube a la GPU
            void cargarPNG(const std::string& ruta);

            // Activa la textura en la unidad de textura indicada (por defecto GL_TEXTURE0)
            void activar(unsigned int unidad = 0) const;

            // Getters
            GLuint getId() const;
            unsigned int getAncho() const;
            unsigned int getAlto() const;
            const std::string& getRuta() const;
    };
}

#endif //PRACTICA1_TEXTURA_H