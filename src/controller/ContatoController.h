#pragma once

#include "../model/ContatoModel.h"

/*
 * ContatoController — recebe as intenções da View e aplica-as ao Model.
 * Centraliza as regras de validação e manipulação dos dados.
 */
class ContatoController {
public:
    explicit ContatoController(ContatoModel &model) : model_(model) {}

    /* Cria um contato; devolve false se os dados obrigatórios faltarem. */
    bool adicionarContato(const char *nome, const char *email,
                          const char *telefone, const char *status, const char *idade);

    void removerContato(int indice);

    /* Acesso somente-leitura para a View renderizar. */
    const ContatoModel &model() const { return model_; }

private:
    ContatoModel &model_;
};
