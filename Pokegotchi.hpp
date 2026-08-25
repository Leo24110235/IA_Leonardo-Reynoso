#pragma once
#include <string>
#include <vector>
#include <algorithm>

enum class Etapa { Huevo, Pichu, Pikachu, Raichu };
enum class Estado { Normal, Feliz, Enfermo, Muerto };

struct ResultadoAccion {
    bool ok;
    std::string mensaje;
};

class Pokegotchi {
public:
    std::string nombre;
    int hambre, animo, energia, aseo, salud;
    Etapa etapa;
    Estado estado;
    bool muerto;
    int contadorJuego;
    double tiempoTranscurrido;
    double cooldownCurar;

    Pokegotchi(const std::string& n = "Pikachu");

    ResultadoAccion alimentar();
    ResultadoAccion jugar();
    ResultadoAccion limpiar();
    ResultadoAccion entrenar();
    ResultadoAccion curar();
    void reiniciar();
    std::vector<std::string> update(float dt);
};