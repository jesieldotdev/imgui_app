#include "ContatoModel.h"

#include <cstring>

ContatoModel::ContatoModel() {
    contatos_ = {
        {"Ana Souza",    "ana@email.com",   "(92) 98765-4321", "Ativo"   },
        {"Bruno Lima",   "bruno@email.com", "(92) 91234-5678", "Inativo" },
        {"Carla Mendes", "carla@email.com", "",                "Pendente"},
        {"Diego Farias", "diego@email.com", "(95) 99988-7766", "Ativo"   },
        {"Elena Torres", "elena@email.com", "(92) 98001-2233", "Ativo"   },
    };
}

void ContatoModel::adicionar(const Contato &c) {
    contatos_.push_back(c);
}

void ContatoModel::remover(int indice) {
    if (indice >= 0 && indice < (int)contatos_.size())
        contatos_.erase(contatos_.begin() + indice);
}

Estatisticas ContatoModel::estatisticas() const {
    Estatisticas e;
    e.total = (int)contatos_.size();
    for (const auto &c : contatos_) {
        if      (strcmp(c.status, "Ativo")   == 0) e.ativos++;
        else if (strcmp(c.status, "Inativo") == 0) e.inativos++;
        else                                       e.pendentes++;
    }
    return e;
}
