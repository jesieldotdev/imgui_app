/*
 * imgui_app — Gerenciador de Contatos (Dear ImGui + SDL2 + OpenGL3)
 *
 * Arquitetura MVC:
 *   model/      → dados e regras de negócio (Contato, ContatoModel)
 *   view/       → interface ImGui (ContatoView, Tema)
 *   controller/ → ações entre View e Model (ContatoController)
 *   app/        → ciclo de vida SDL/OpenGL/ImGui (Application)
 *
 * Compilar:
 *   Fedora:        sudo dnf install -y SDL2-devel mesa-libGL-devel && make
 *   Ubuntu/Debian: sudo apt install -y libsdl2-dev libgl-dev && make
 */

#include "app/Application.h"

int main(int, char **) {
    Application app;
    if (!app.inicializar())
        return 1;
    app.executar();
    return 0;
}
