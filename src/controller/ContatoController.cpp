#include "ContatoController.h"

#include <cstring>

namespace {
/* Cópia segura: respeita o tamanho do destino e garante terminador nulo. */
template <std::size_t N>
void copiar(char (&dst)[N], const char *src) {
    std::strncpy(dst, src ? src : "", N - 1);
    dst[N - 1] = '\0';
}
}

bool ContatoController::adicionarContato(const char *nome, const char *email,
                                         const char *telefone, const char *status, const char *idade) {
    /* Nome e e-mail são obrigatórios. */
    if (!nome || !nome[0] || !email || !email[0])
        return false;

    Contato novo{};
    copiar(novo.nome,     nome);
    copiar(novo.email,    email);
    copiar(novo.telefone, telefone);
    copiar(novo.status,   status);
    copiar(novo.idade, idade);

    model_.adicionar(novo);
    return true;
}

void ContatoController::removerContato(int indice) {
    model_.remover(indice);
}
