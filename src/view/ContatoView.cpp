#include "ContatoView.h"
#include "Tema.h"

#include "imgui/imgui.h"

#include <cstdio>
#include <cstring>

static const char *kOpcoesStatus[] = { "Ativo", "Inativo", "Pendente" };

void ContatoView::render() {
    renderMenuBar();
    if (formularioAberto_)
        renderFormulario();
    renderTabela();
    renderStats();
}

/* ─── Barra de menu global ──────────────────────────────────────────────── */
void ContatoView::renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("Arquivo")) {
            if (ImGui::MenuItem("Novo contato", "Ctrl+N")) formularioAberto_ = true;
            ImGui::Separator();
            if (ImGui::MenuItem("Sair", "Esc")) sair_ = true;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Ajuda")) {
            ImGui::MenuItem("Sobre Dear ImGui");
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}

/* ─── Janela: Formulário de cadastro ────────────────────────────────────── */
void ContatoView::renderFormulario() {
    ImGui::SetNextWindowSize(ImVec2(480, 360), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(60, 80),    ImGuiCond_FirstUseEver);

    if (!ImGui::Begin("  Novo Contato", &formularioAberto_)) {
        ImGui::End();
        return;
    }

    ImGui::TextDisabled("Preencha os dados do contato");
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##nome", "Nome completo", nome_, sizeof(nome_));
    ImGui::Spacing();

    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##idade", "Idade", idade_, sizeof(idade_));
    ImGui::Spacing();

    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##email", "E-mail", email_, sizeof(email_));
    ImGui::Spacing();

    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##tel", "Telefone", telefone_, sizeof(telefone_));
    ImGui::Spacing();

    ImGui::Text("Status:");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(160);
    ImGui::Combo("##status", &statusIdx_, kOpcoesStatus, 3);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    bool podeSalvar = nome_[0] && email_[0];

    if (!podeSalvar) ImGui::BeginDisabled();
    if (ImGui::Button("  Salvar", ImVec2(120, 34))) {
        if (controller_.adicionarContato(nome_, email_, telefone_,
                                         kOpcoesStatus[statusIdx_], idade_)) {
            nome_[0] = email_[0] = telefone_[0] = idade_[0] = '\0';
            statusIdx_ = 0;
            snprintf(msg_, sizeof(msg_), "Contato salvo com sucesso!");
        }
    }
    if (!podeSalvar) ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button("Limpar", ImVec2(80, 34))) {
        nome_[0] = email_[0] = telefone_[0] = idade_[0] = '\0';
        statusIdx_ = 0;
        msg_[0] = '\0';
    }

    if (msg_[0]) {
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.3f, 0.85f, 0.5f, 1.f), "%s", msg_);
    }

    if (!podeSalvar)
        ImGui::TextDisabled("Nome e e-mail sao obrigatorios.");

    ImGui::End();
}

/* ─── Janela: Tabela de contatos ────────────────────────────────────────── */
void ContatoView::renderTabela() {
    ImGui::SetNextWindowSize(ImVec2(760, 420), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(60, 460),   ImGuiCond_FirstUseEver);

    ImGui::Begin("  Contatos cadastrados");

    const auto &contatos = controller_.model().todos();

    ImGui::SetNextItemWidth(260);
    ImGui::InputTextWithHint("##busca", "Buscar por nome ou e-mail...",
                             filtro_, sizeof(filtro_));
    ImGui::SameLine();
    ImGui::TextDisabled("(%zu registros)", contatos.size());

    ImGui::Spacing();

    ImGuiTableFlags flags =
        ImGuiTableFlags_Borders        |
        ImGuiTableFlags_RowBg          |
        ImGuiTableFlags_ScrollY        |
        ImGuiTableFlags_Sortable       |
        ImGuiTableFlags_Resizable      |
        ImGuiTableFlags_SizingStretchProp;

    if (ImGui::BeginTable("tabela_contatos", 6, flags,
                          ImVec2(0, ImGui::GetContentRegionAvail().y - 10))) {

        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("#",        ImGuiTableColumnFlags_WidthFixed, 36);
        ImGui::TableSetupColumn("Nome",     ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Idade",     ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("E-mail",   ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Telefone", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn("Status",   ImGuiTableColumnFlags_WidthFixed, 90);
        ImGui::TableHeadersRow();

        int linhaVis = 0;
        int removerIdx = -1;   /* exclusão adiada para o fim do loop */

        for (int i = 0; i < (int)contatos.size(); i++) {
            const Contato &ct = contatos[i];

            if (filtro_[0]) {
                bool nomeMatch  = strstr(ct.nome,  filtro_) != nullptr;
                bool emailMatch = strstr(ct.email, filtro_) != nullptr;
                if (!nomeMatch && !emailMatch) continue;
            }

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextDisabled("%d", i + 1);

            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%s", ct.nome);

            ImGui::TableSetColumnIndex(2);
            ImGui::TextDisabled("%s", ct.email);

            ImGui::TableSetColumnIndex(3);
            ImGui::TextDisabled("%s", ct.idade);

            ImGui::TableSetColumnIndex(4);
            ImGui::Text("%s", ct.telefone[0] ? ct.telefone : "—");

            ImGui::TableSetColumnIndex(5);
            ImGui::PushID(i);
            tema::desenharBadge(ct.status);

            ImGui::SameLine();
            ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0, 0, 0, 0));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.2f, 0.2f, 0.5f));
            if (ImGui::SmallButton("x"))
                removerIdx = i;
            ImGui::PopStyleColor(2);
            ImGui::PopID();

            linhaVis++;
        }

        if (linhaVis == 0) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(1);
            ImGui::TextDisabled(contatos.empty()
                ? "Nenhum contato cadastrado ainda."
                : "Nenhum resultado para o filtro.");
        }

        ImGui::EndTable();

        if (removerIdx >= 0)
            controller_.removerContato(removerIdx);
    }
    ImGui::End();
}

/* ─── Janela: Painel de estatísticas ────────────────────────────────────── */
void ContatoView::renderStats() {
    ImGui::SetNextWindowSize(ImVec2(300, 160), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(840, 80),   ImGuiCond_FirstUseEver);

    ImGui::Begin("  Resumo");

    Estatisticas e = controller_.model().estatisticas();

    auto Card = [&](const char *label, int val, ImVec4 cor) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg,
                              ImVec4(cor.x * 0.18f, cor.y * 0.18f, cor.z * 0.18f, 1.f));
        ImGui::BeginChild(label, ImVec2(-1, 52), true);
        ImGui::TextColored(cor, "%d", val);
        ImGui::SameLine(50);
        ImGui::TextDisabled("%s", label);
        ImGui::EndChild();
        ImGui::PopStyleColor();
        ImGui::Spacing();
    };

    Card("Total",     e.total,     ImVec4(0.50f, 0.70f, 1.00f, 1.f));
    Card("Ativos",    e.ativos,    ImVec4(0.20f, 0.80f, 0.45f, 1.f));
    Card("Inativos",  e.inativos,  ImVec4(0.80f, 0.25f, 0.25f, 1.f));
    Card("Pendentes", e.pendentes, ImVec4(0.85f, 0.65f, 0.10f, 1.f));

    ImGui::End();
}
