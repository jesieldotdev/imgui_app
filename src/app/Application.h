#pragma once

#include "../model/ContatoModel.h"
#include "../controller/ContatoController.h"
#include "../view/ContatoView.h"

struct SDL_Window;
typedef void *SDL_GLContext;

/*
 * Application — ciclo de vida da aplicação: inicializa SDL2/OpenGL/ImGui,
 * roda o loop principal e libera os recursos. Faz a "ligação" entre
 * Model, Controller e View.
 */
class Application {
public:
    Application();
    ~Application();

    bool inicializar();   /* devolve false em caso de erro */
    void executar();      /* loop principal */

private:
    void processarEventos();
    void novoFrame();
    void renderizar();
    void encerrar();

    SDL_Window   *janela_  = nullptr;
    SDL_GLContext glCtx_   = nullptr;
    bool          rodando_ = true;

    ContatoModel      model_;
    ContatoController  controller_;
    ContatoView        view_;
};
