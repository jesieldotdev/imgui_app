#pragma once

/* ─── Modelo de dados de um contato ─────────────────────────────────────── */
struct Contato {
    char nome[64];
    char email[64];
    char telefone[20];
    char status[16];   /* "Ativo" | "Inativo" | "Pendente" */
    char idade[8];
};
