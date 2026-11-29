#version 410

in vec3 position;
in vec3 vNormal;

out vec4 colorFragmento;

// Propiedades del material
uniform vec3 Ka;
uniform vec3 Kd;
uniform vec3 Ks;
uniform float shininess;

// Propiedades de la luz (en espacio de visión cuando aplique)
uniform vec3 Ia;
uniform vec3 Id;
uniform vec3 Is;
uniform vec3 lightPosition;  // Posición en espacio de visión (puntual y foco)
uniform vec3 lightDirection; // Dirección en espacio de visión (direccional y foco)
uniform float spotAngle;     // Ángulo gamma en grados (foco)
uniform float spotExponent;  // Exponente s para bordes suaves (foco)

// 1. Definición del tipo de la subrutina (firma de la función)
subroutine vec4 fCalcularColor();

// 2. Uniform asociado a la subrutina
subroutine uniform fCalcularColor uMetodoColorElegido;

// 3. Implementación

    // 1: Modo Alambre (devuelve color fijo rojo)
subroutine (fCalcularColor)
vec4 colorAlambre(){
    return vec4(1.0, 0.0, 0.0, 1.0);
}

    // 2: Luz ambiente
subroutine (fCalcularColor)
vec4 colorAmbiente() {
    vec3 ambient = Ia * Ka;
    return vec4(ambient, 1.0);
}

    // 3: Luz puntual
subroutine (fCalcularColor)
vec4 colorPuntual() {
    vec3 n = normalize(vNormal);
    vec3 l = normalize(lightPosition - position);
    vec3 v = normalize(-position);
    vec3 r = reflect(-l, n);

    vec3 diffuse  = Id * Kd * max(dot(l, n), 0.0);
    vec3 specular = Is * Ks * pow(max(dot(r, v), 0.0), shininess);

    return vec4(diffuse + specular, 1.0);
}

    // 4: Luz direccional
subroutine (fCalcularColor)
vec4 colorDireccional() {
    vec3 n = normalize(vNormal);
    vec3 l = normalize(-lightDirection); // Dirección desde el fragmento hacia la luz
    vec3 v = normalize(-position);
    vec3 r = reflect(-l, n);

    vec3 diffuse  = Id * Kd * max(dot(l, n), 0.0);
    vec3 specular = Is * Ks * pow(max(dot(r, v), 0.0), shininess);

    return vec4(diffuse + specular, 1.0);
}

    // 5: Foco de luz con bordes suaves
subroutine (fCalcularColor)
vec4 colorFoco() {
    vec3 l = normalize(lightPosition - position);
    vec3 d = normalize(lightDirection);
    float cosGamma = cos(radians(spotAngle));
    float cosTheta = dot(-l, d);

    float spotFactor = 0.0;
    if (cosTheta >= cosGamma) {
        // Borde suavizado usando el exponente s (spotExponent)
        spotFactor = pow(cosTheta, spotExponent);
    }

    vec3 n = normalize(vNormal);
    vec3 v = normalize(-position);
    vec3 r = reflect(-l, n);

    vec3 diffuse  = Id * Kd * max(dot(l, n), 0.0);
    vec3 specular = Is * Ks * pow(max(dot(r, v), 0.0), shininess);

    return vec4(spotFactor * (diffuse + specular), 1.0);
}

void main(){
    // Invoca automáticamente a la subrutina seleccionada desde C++
    colorFragmento = uMetodoColorElegido();
}