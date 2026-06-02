#pragma once

#include "../controller/ContatoController.h"

/*
 * ContatoView — responsável por desenhar a interface (ImGui) e capturar
 * a entrada do usuário, delegando as ações ao ContatoController.
 * Mantém apenas estado de UI (textos digitados, filtro, janelas abertas).
 */
class ContatoView {
public:
    explicit ContatoView(ContatoController &controller)
        : controller_(controller) {}

    /* Desenha menu + todas as janelas de um frame. */
    void render();

    /* O usuário pediu para encerrar o programa? */
    bool deveSair() const { return sair_; }

private:
    void renderMenuBar();
    void renderFormulario();
    void renderTabela();
    void renderStats();

    ContatoController &controller_;

    bool sair_              = false;
    bool formularioAberto_  = true;

    /* Estado do formulário de cadastro */
    char nome_[64]     = "";
    char email_[64]    = "";
    char telefone_[20] = "";
    int  statusIdx_    = 0;
    char msg_[128]     = "";
    char idade_[8]     = "";

    /* Estado da tabela */
    char filtro_[64]   = "";
};
