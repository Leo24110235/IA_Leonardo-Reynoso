#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <cmath>
#include <map>
#include <vector>
#include "Pokegotchi.hpp"
#include "GestorGuardado.hpp"
#include "DiagramaEstados.hpp"

const float M_PI_F = 3.14159265358979323846f;

void dibujarPieChart(sf::RenderWindow& window, sf::Vector2f center, float radius, float porcentaje, sf::Color color, const std::string& label, const sf::Font& font) {
    sf::CircleShape bg(radius);
    bg.setOrigin(sf::Vector2f(radius, radius));
    bg.setPosition(center);
    bg.setFillColor(sf::Color(60, 60, 60));
    window.draw(bg);

    if (porcentaje > 0) {
        sf::VertexArray pie(sf::TriangleFan);
        pie.append(sf::Vertex(center, color));
        
        int puntos = static_cast<int>(30 * (porcentaje / 100.0f));
        float anguloMax = (porcentaje / 100.0f) * 2.0f * M_PI_F;

        for (int i = 0; i <= puntos; ++i) {
            float angle = (i / 30.0f) * 2.0f * M_PI_F - (M_PI_F / 2.0f);
            if (angle > anguloMax - (M_PI_F / 2.0f)) angle = anguloMax - (M_PI_F / 2.0f);
            sf::Vector2f pos = center + sf::Vector2f(std::cos(angle) * radius, std::sin(angle) * radius);
            pie.append(sf::Vertex(pos, color));
        }
        window.draw(pie);
    }

    sf::Text txt;
    txt.setFont(font);
    txt.setString(label + "\n" + std::to_string((int)porcentaje) + "%");
    txt.setCharacterSize(11);
    txt.setFillColor(sf::Color::White);
    txt.setPosition(center + sf::Vector2f(radius + 5, -radius / 2));
    window.draw(txt);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(1200, 600), "Pokegotchi - Edicion POO Modular", sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        font.loadFromFile("arial.ttf");
    }

    std::map<std::string, sf::Texture> texturas;
    std::vector<std::string> nombresTexturas = {
        "img/fondo", "img/Huevo",
        "img/pichu_normal", "img/pichu_feliz", "img/pichu_enfermo", "img/pichu_muerto",
        "img/pikachu_normal", "img/pikachu_feliz", "img/pikachu_enfermo", "img/pikachu_muerto",
        "img/raychu_normal", "img/raychu_feliz", "img/raychu_enfermo", "img/raychu_muerto",
        "img/btn_alimentar", "img/btn_jugar", "img/btn_limpiar", "img/btn_entrenar", "img/btn_curar"
    };

    for (const auto& name : nombresTexturas) {
        sf::Texture tex;
        if (tex.loadFromFile(name + ".png")) {
            texturas[name] = tex;
        }
    }

    // Instanciación de Clases
    Pokegotchi pokemon;
    GestorGuardado guardado("pokedex.txt");
    DiagramaEstados diagrama;

    guardado.cargar(pokemon);

    sf::Clock clock;
    std::string ultimoMensaje = "¡Bienvenido a Pokegotchi!";

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        std::vector<std::string> btnKeys = { "btn_alimentar", "btn_jugar", "btn_limpiar", "btn_entrenar", "btn_curar" };
        std::vector<sf::Sprite> btnSprites;

        for (size_t i = 0; i < btnKeys.size(); ++i) {
            sf::Sprite sp;
            if (texturas.count(btnKeys[i])) {
                sp.setTexture(texturas[btnKeys[i]]);
                sp.setScale(sf::Vector2f(100.0f / texturas[btnKeys[i]].getSize().x, 40.0f / texturas[btnKeys[i]].getSize().y));
            }
            sp.setPosition(sf::Vector2f(30.0f + i * 115.0f, 500.0f));
            btnSprites.push_back(sp);
        }

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f mousePosFloat(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

                    if (pokemon.muerto) {
                        if (mousePosFloat.x >= 300 && mousePosFloat.x <= 500 && mousePosFloat.y >= 350 && mousePosFloat.y <= 400) {
                            pokemon.reiniciar();
                            ultimoMensaje = "¡Juego Reiniciado!";
                        }
                    } else {
                        ResultadoAccion res = { false, "" };

                        if (btnSprites[0].getGlobalBounds().contains(mousePosFloat)) res = pokemon.alimentar();
                        else if (btnSprites[1].getGlobalBounds().contains(mousePosFloat)) res = pokemon.jugar();
                        else if (btnSprites[2].getGlobalBounds().contains(mousePosFloat)) res = pokemon.limpiar();
                        else if (btnSprites[3].getGlobalBounds().contains(mousePosFloat)) res = pokemon.entrenar();
                        else if (btnSprites[4].getGlobalBounds().contains(mousePosFloat)) res = pokemon.curar();

                        if (!res.mensaje.empty()) ultimoMensaje = res.mensaje;
                    }
                }
            }
        }

        auto msgs = pokemon.update(dt);
        if (!msgs.empty()) ultimoMensaje = msgs.back();

        window.clear(sf::Color(30, 30, 30));

        if (texturas.count("fondo")) {
            sf::Sprite bg(texturas["fondo"]);
            bg.setScale(sf::Vector2f(900.0f / texturas["fondo"].getSize().x, 600.0f / texturas["fondo"].getSize().y));
            window.draw(bg);
        }

        std::string keySprite = "Huevo";
        if (pokemon.etapa != Etapa::Huevo) {
            std::string prefix = (pokemon.etapa == Etapa::Pichu) ? "pichu_" :
                                 (pokemon.etapa == Etapa::Pikachu) ? "pikachu_" : "raychu_";
            std::string suf = (pokemon.estado == Estado::Enfermo) ? "enfermo" :
                              (pokemon.estado == Estado::Feliz) ? "feliz" :
                              (pokemon.estado == Estado::Muerto) ? "muerto" : "normal";
            keySprite = prefix + suf;
        }

        if (texturas.count(keySprite)) {
            sf::Sprite pSprite(texturas[keySprite]);
            pSprite.setPosition(sf::Vector2f(80.0f, 150.0f));
            pSprite.setScale(sf::Vector2f(1.8f, 1.8f));
            window.draw(pSprite);
        }

        float startX = 520.0f, startY = 80.0f, gapY = 80.0f;
        dibujarPieChart(window, { startX, startY }, 22.0f, (float)pokemon.hambre, sf::Color(255, 165, 0), "Hambre", font);
        dibujarPieChart(window, { startX, startY + gapY }, 22.0f, (float)pokemon.animo, sf::Color(255, 105, 180), "Animo", font);
        dibujarPieChart(window, { startX, startY + gapY * 2 }, 22.0f, (float)pokemon.energia, sf::Color(30, 144, 255), "Energia", font);
        dibujarPieChart(window, { startX, startY + gapY * 3 }, 22.0f, (float)pokemon.aseo, sf::Color(50, 205, 50), "Limpieza", font);
        dibujarPieChart(window, { startX, startY + gapY * 4 }, 22.0f, (float)pokemon.salud, sf::Color(220, 20, 60), "Salud", font);

        if (pokemon.muerto) {
            sf::Text finText;
            finText.setFont(font);
            finText.setString("¡FIN DEL JUEGO!");
            finText.setCharacterSize(35);
            finText.setFillColor(sf::Color::Red);
            finText.setPosition(sf::Vector2f(250.0f, 250.0f));
            window.draw(finText);

            sf::RectangleShape btnReset(sf::Vector2f(200.0f, 50.0f));
            btnReset.setPosition(sf::Vector2f(300.0f, 350.0f));
            btnReset.setFillColor(sf::Color(180, 40, 40));
            window.draw(btnReset);

            sf::Text resetText;
            resetText.setFont(font);
            resetText.setString("Reiniciar Juego");
            resetText.setCharacterSize(18);
            resetText.setFillColor(sf::Color::White);
            resetText.setPosition(sf::Vector2f(330.0f, 362.0f));
            window.draw(resetText);
        } else {
            for (size_t i = 0; i < btnSprites.size(); ++i) {
                if (i == 4 && pokemon.cooldownCurar > 0) {
                    btnSprites[i].setColor(sf::Color(100, 100, 100, 180));
                } else {
                    btnSprites[i].setColor(sf::Color(255, 255, 255, 255));
                }
                window.draw(btnSprites[i]);
            }
        }

        sf::Text logText;
        logText.setFont(font);
        logText.setString("> " + ultimoMensaje);
        logText.setCharacterSize(15);
        logText.setFillColor(sf::Color::Yellow);
        logText.setPosition(sf::Vector2f(30.0f, 460.0f));
        window.draw(logText);

        // Renderizado usando la clase DiagramaEstados
        diagrama.renderizar(window, pokemon, font);

        window.display();
    }

    guardado.guardar(pokemon);
    return 0;
}