# Gerenciador de Contatos — Dear ImGui

Interface escura profissional com **Dear ImGui + SDL2 + OpenGL3**.

Tem 3 janelas flutuantes e encaixáveis:
- **Formulário** — campos de texto, combo, validação, botão desabilitado até preenchimento
- **Tabela** — busca em tempo real, badges coloridos por status, botão de excluir por linha
- **Resumo** — cards de métricas (total, ativos, inativos, pendentes)

---

## Instalação e compilação no Fedora

```bash
# 1. Dependências do sistema
sudo dnf install -y SDL2-devel mesa-libGL-devel curl gcc-c++

# 2. Baixa Dear ImGui automaticamente
make setup

# 3. Compila
make

# 4. Roda
./gerenciador
```

---

## Ubuntu / Debian

```bash
sudo apt install -y libsdl2-dev libgl-dev curl g++
make setup
make
./gerenciador
```

---

## macOS

```bash
brew install sdl2
make setup
make
./gerenciador
```

---

## Estrutura do projeto

```
imgui_app/
├── src/
│   └── main.cpp          ← código principal (~300 linhas)
├── include/
│   └── imgui/            ← criada pelo "make setup"
│       ├── imgui.h
│       ├── imgui.cpp
│       ├── imgui_impl_sdl2.*
│       ├── imgui_impl_opengl3.*
│       └── ...
└── Makefile
```

---

## O que o código demonstra

| Recurso ImGui | Onde no código |
|---|---|
| `InputTextWithHint` | Campos com placeholder |
| `Combo` | Seletor de status |
| `BeginDisabled/EndDisabled` | Botão desabilitado até formulário válido |
| `BeginTable` com flags | Tabela com scroll, sort, resize, zebra |
| `BeginChild` com cor | Cards de métricas coloridos |
| `BeginMainMenuBar` | Menu de arquivo no topo |
| `PushStyleColor` | Badges coloridos por status |
| `SmallButton` | Botão "x" por linha na tabela |
| Tema customizado | Função `AplicarTemaEscuro()` |

---

## Próximos passos

- **Salvar em arquivo** — use `fopen` + `fprintf` para exportar CSV
- **Mais janelas** — chame `ImGui::Begin("Nome")` para adicionar painéis
- **Gráficos** — adicione [ImPlot](https://github.com/epezent/implot) para gráficos de barras/linhas
- **Fontes personalizadas** — `io.Fonts->AddFontFromFileTTF("fonte.ttf", 15.0f)`
- **Ícones** — integre [Font Awesome](https://github.com/juliettef/IconFontCppHeaders) para ícones inline

---

## Links

| Recurso | Link |
|---|---|
| Dear ImGui | https://github.com/ocornut/imgui |
| Exemplos oficiais | https://github.com/ocornut/imgui/tree/master/examples |
| ImPlot (gráficos) | https://github.com/epezent/implot |
| Temas prontos | https://github.com/ocornut/imgui/issues/707 |
