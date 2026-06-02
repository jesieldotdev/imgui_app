#pragma once

#include <vector>
#include <cstddef>
#include "Contato.h"

/* ─── Estatísticas agregadas dos contatos ───────────────────────────────── */
struct Estatisticas {
    int total     = 0;
    int ativos    = 0;
    int inativos  = 0;
    int pendentes = 0;
};

/*
 * ContatoModel — guarda a coleção de contatos e a lógica de negócio.
 * Não conhece a interface gráfica (sem dependência de ImGui).
 */
class ContatoModel {
public:
    ContatoModel();                       /* carrega dados de exemplo */

    void adicionar(const Contato &c);
    void remover(int indice);

    const std::vector<Contato> &todos() const { return contatos_; }
    std::size_t quantidade() const            { return contatos_.size(); }

    Estatisticas estatisticas() const;

private:
    std::vector<Contato> contatos_;
};
