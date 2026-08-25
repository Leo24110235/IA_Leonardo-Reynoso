#include "Pokegotchi.hpp"

Pokegotchi::Pokegotchi(const std::string& n)
    : nombre(n), hambre(80), animo(80), energia(80), aseo(80), salud(100),
      etapa(Etapa::Huevo), estado(Estado::Normal), muerto(false),
      contadorJuego(0), tiempoTranscurrido(0.0), cooldownCurar(0.0) {}

ResultadoAccion Pokegotchi::alimentar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No puedes alimentar ahora." };
    hambre = std::min(100, hambre + 25);
    animo = std::min(100, animo + 5);
    if (salud > 20 && estado == Estado::Enfermo) estado = Estado::Normal;
    return { true, nombre + " comio gustosamente." };
}

ResultadoAccion Pokegotchi::jugar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No puedes jugar ahora." };
    if (energia < 15) return { false, nombre + " esta muy cansado para jugar." };

    animo = std::min(100, animo + 25);
    energia = std::max(0, energia - 15);
    hambre = std::max(0, hambre - 10);
    contadorJuego++;

    if (estado != Estado::Enfermo) estado = Estado::Feliz;

    if (etapa == Etapa::Pichu && contadorJuego >= 5) {
        etapa = Etapa::Pikachu;
        return { true, "¡Tu Pichu ha evolucionado a Pikachu!" };
    } else if (etapa == Etapa::Pikachu && contadorJuego >= 15) {
        etapa = Etapa::Raichu;
        return { true, "¡Tu Pikachu ha evolucionado a Raichu!" };
    }
    return { true, "¡Jugaste con " + nombre + "!" };
}

ResultadoAccion Pokegotchi::limpiar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No se puede limpiar." };
    aseo = 100;
    return { true, "¡Area y Pokemon limpios!" };
}

ResultadoAccion Pokegotchi::entrenar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No puedes entrenar." };
    if (energia < 25) return { false, "Demasiado cansado para entrenar." };

    energia = std::max(0, energia - 25);
    hambre = std::max(0, hambre - 15);
    animo = std::min(100, animo + 15);
    return { true, "¡Gran sesion de entrenamiento!" };
}

ResultadoAccion Pokegotchi::curar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No se puede curar." };
    if (cooldownCurar > 0) return { false, "Cura en enfriamiento (" + std::to_string((int)cooldownCurar) + "s)." };

    salud = 100;
    estado = Estado::Normal;
    cooldownCurar = 60.0;
    return { true, "¡Pokemon curado con exito!" };
}

void Pokegotchi::reiniciar() {
    *this = Pokegotchi("Pikachu");
}

std::vector<std::string> Pokegotchi::update(float dt) {
    std::vector<std::string> msgs;
    if (muerto) return msgs;

    tiempoTranscurrido += dt;
    if (cooldownCurar > 0) cooldownCurar = std::max(0.0, cooldownCurar - dt);

    if (etapa == Etapa::Huevo) {
        if (tiempoTranscurrido >= 5.0) {
            etapa = Etapa::Pichu;
            estado = Estado::Normal;
            msgs.push_back("¡El huevo ha eclosionado! Nacio Pichu.");
        }
        return msgs;
    }

    hambre = std::max(0, (int)(hambre - dt * 1.5f));
    animo = std::max(0, (int)(animo - dt * 1.0f));
    energia = std::max(0, (int)(energia - dt * 0.8f));
    aseo = std::max(0, (int)(aseo - dt * 0.5f));

    if (hambre <= 0) {
        salud = std::max(0, (int)(salud - dt * 4.0f));
        estado = Estado::Enfermo;
    }

    if (salud <= 0) {
        muerto = true;
        estado = Estado::Muerto;
        msgs.push_back("Fin del Juego: " + nombre + " ha fallecido.");
    }

    return msgs;
}