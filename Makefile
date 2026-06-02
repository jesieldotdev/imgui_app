# ─────────────────────────────────────────────────────────────────────────────
#  Makefile — imgui_app  (Dear ImGui + SDL2 + OpenGL3)
#
#  Fedora:        sudo dnf install -y SDL2-devel mesa-libGL-devel
#  Ubuntu/Debian: sudo apt install -y libsdl2-dev libgl-dev
#  macOS:         brew install sdl2
#
#  Uso:
#    make setup   → baixa Dear ImGui automaticamente
#    make         → compila
#    make clean   → limpa
# ─────────────────────────────────────────────────────────────────────────────

CXX     = g++
CXXFLAGS = -std=c++17 -Wall -O2 -Iinclude -Iinclude/imgui

# Detecta SDL2 e OpenGL via pkg-config
SDL2_FLAGS  = $(shell pkg-config --cflags --libs sdl2)
GL_FLAGS    = -lGL

IMGUI_DIR   = include/imgui
IMGUI_SRC   = $(IMGUI_DIR)/imgui.cpp \
              $(IMGUI_DIR)/imgui_draw.cpp \
              $(IMGUI_DIR)/imgui_tables.cpp \
              $(IMGUI_DIR)/imgui_widgets.cpp \
              $(IMGUI_DIR)/imgui_impl_sdl2.cpp \
              $(IMGUI_DIR)/imgui_impl_opengl3.cpp

# Todos os .cpp do projeto (estrutura MVC: model/ view/ controller/ app/)
APP_SRC     = $(shell find src -name '*.cpp')
SRC         = $(APP_SRC) $(IMGUI_SRC)
SAIDA       = gerenciador

.PHONY: all setup clean

all: $(SAIDA)

$(SAIDA): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) $(SDL2_FLAGS) $(GL_FLAGS) -o $(SAIDA)
	@echo ""
	@echo "✓ Compilado: ./$(SAIDA)"

# ── Baixa Dear ImGui do GitHub (roda uma única vez) ──────────────────────
# Usa a branch "docking" — necessária para ImGuiConfigFlags_DockingEnable
IMGUI_TAG = docking

setup:
	@echo "Baixando Dear ImGui $(IMGUI_TAG)..."
	@mkdir -p $(IMGUI_DIR)
	@BASE=https://raw.githubusercontent.com/ocornut/imgui/$(IMGUI_TAG); \
	for f in imgui.cpp imgui.h imgui_draw.cpp imgui_internal.h \
	          imgui_tables.cpp imgui_widgets.cpp imconfig.h imstb_rectpack.h \
	          imstb_textedit.h imstb_truetype.h; do \
	    echo "  → $$f"; \
	    curl -fsSL $$BASE/$$f -o $(IMGUI_DIR)/$$f; \
	done; \
	for f in imgui_impl_sdl2.cpp imgui_impl_sdl2.h \
	          imgui_impl_opengl3.cpp imgui_impl_opengl3.h \
	          imgui_impl_opengl3_loader.h; do \
	    echo "  → backends/$$f"; \
	    curl -fsSL $$BASE/backends/$$f -o $(IMGUI_DIR)/$$f; \
	done
	@echo "✓ Dear ImGui baixado em include/imgui/"
	@echo "  Agora rode: make"

clean:
	rm -f $(SAIDA)
