#pragma once

namespace tema {
/* Aplica o tema escuro (estilo VS Code) ao contexto ImGui atual.
 * 'escala' multiplica paddings, espaçamentos e arredondamentos. */
void aplicarEscuro(float escala = 1.0f);

/* Desenha um "badge" colorido conforme o status do contato. */
void desenharBadge(const char *status);
}
