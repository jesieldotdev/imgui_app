#include "Application.h"
#include "../view/Tema.h"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_sdl2.h"
#include "imgui/imgui_impl_opengl3.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>

#include <cstdio>

Application::Application()
    : controller_(model_), view_(controller_) {}

Application::~Application() {
    encerrar();
}

bool Application::inicializar() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return false;
    }

    /* OpenGL 3.3 Core */
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    janela_ = SDL_CreateWindow(
        "Gerenciador de Contatos",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1200, 820,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
    );
    if (!janela_) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        return false;
    }

    glCtx_ = SDL_GL_CreateContext(janela_);
    SDL_GL_MakeCurrent(janela_, glCtx_);
    SDL_GL_SetSwapInterval(1); /* vsync */

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;   /* janelas encaixáveis */

    /* ── Escala da interface (texto + componentes) ──────────────────────── */
    const float kEscala = 1.4f;          /* aumente/diminua aqui (1.0 = padrão) */
    const float kFonteBase = 16.0f;      /* tamanho base da fonte em px        */

    /* Carrega uma fonte TTF maior (nítida). Se não achar, usa a padrão
       embutida escalonada via FontGlobalScale (aceitável, porém mais suave). */
    const char *fontes[] = {
        "/usr/share/fonts/google-noto/NotoSans-Regular.ttf",
        "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf",
        "/usr/share/fonts/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/liberation-sans-fonts/LiberationSans-Regular.ttf",
    };
    bool fonteCarregada = false;
    for (const char *caminho : fontes) {
        if (io.Fonts->AddFontFromFileTTF(caminho, kFonteBase * kEscala)) {
            fonteCarregada = true;
            break;
        }
    }
    if (!fonteCarregada)
        io.FontGlobalScale = kEscala;    /* fallback: escala a fonte padrão */

    tema::aplicarEscuro(kEscala);

    ImGui_ImplSDL2_InitForOpenGL(janela_, glCtx_);
    ImGui_ImplOpenGL3_Init("#version 330");

    return true;
}

void Application::executar() {
    while (rodando_) {
        processarEventos();
        novoFrame();

        view_.render();
        if (view_.deveSair())
            rodando_ = false;

        renderizar();
    }
}

void Application::processarEventos() {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        ImGui_ImplSDL2_ProcessEvent(&ev);
        if (ev.type == SDL_QUIT)
            rodando_ = false;
        if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE)
            rodando_ = false;
    }
}

void Application::novoFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
}

void Application::renderizar() {
    ImGui::Render();
    int w, h;
    SDL_GetWindowSize(janela_, &w, &h);
    glViewport(0, 0, w, h);
    glClearColor(0.08f, 0.09f, 0.11f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    SDL_GL_SwapWindow(janela_);
}

void Application::encerrar() {
    if (!janela_ && !glCtx_) return;   /* já encerrado */

    if (ImGui::GetCurrentContext()) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL2_Shutdown();
        ImGui::DestroyContext();
    }
    if (glCtx_)  { SDL_GL_DeleteContext(glCtx_); glCtx_  = nullptr; }
    if (janela_) { SDL_DestroyWindow(janela_);   janela_ = nullptr; }
    SDL_Quit();
}
