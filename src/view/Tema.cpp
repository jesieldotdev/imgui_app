#include "Tema.h"

#include "imgui/imgui.h"
#include <cstring>

namespace tema {

void aplicarEscuro(float escala) {
    ImGuiStyle &s = ImGui::GetStyle();
    ImVec4 *c = s.Colors;

    /* Arredondamento global */
    s.WindowRounding    = 6.0f;
    s.ChildRounding     = 6.0f;
    s.FrameRounding     = 4.0f;
    s.PopupRounding     = 4.0f;
    s.ScrollbarRounding = 4.0f;
    s.GrabRounding      = 4.0f;
    s.TabRounding       = 4.0f;

    /* Espaçamento */
    s.WindowPadding     = ImVec2(14, 14);
    s.FramePadding      = ImVec2(8, 5);
    s.ItemSpacing       = ImVec2(8, 6);
    s.ItemInnerSpacing  = ImVec2(6, 4);
    s.ScrollbarSize     = 12.0f;
    s.GrabMinSize       = 10.0f;
    s.WindowBorderSize  = 1.0f;
    s.FrameBorderSize   = 0.0f;

    /* Paleta de cores — fundo escuro azulado como VS Code */
    c[ImGuiCol_WindowBg]          = ImVec4(0.11f, 0.12f, 0.14f, 1.00f);
    c[ImGuiCol_ChildBg]           = ImVec4(0.13f, 0.14f, 0.17f, 1.00f);
    c[ImGuiCol_PopupBg]           = ImVec4(0.13f, 0.14f, 0.17f, 1.00f);
    c[ImGuiCol_Border]            = ImVec4(0.24f, 0.25f, 0.30f, 1.00f);
    c[ImGuiCol_FrameBg]           = ImVec4(0.16f, 0.17f, 0.21f, 1.00f);
    c[ImGuiCol_FrameBgHovered]    = ImVec4(0.20f, 0.22f, 0.27f, 1.00f);
    c[ImGuiCol_FrameBgActive]     = ImVec4(0.22f, 0.24f, 0.30f, 1.00f);
    c[ImGuiCol_TitleBg]           = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
    c[ImGuiCol_TitleBgActive]     = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
    c[ImGuiCol_MenuBarBg]         = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
    c[ImGuiCol_ScrollbarBg]       = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
    c[ImGuiCol_ScrollbarGrab]     = ImVec4(0.30f, 0.32f, 0.38f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.38f, 0.40f, 0.48f, 1.00f);
    c[ImGuiCol_CheckMark]         = ImVec4(0.35f, 0.65f, 1.00f, 1.00f);
    c[ImGuiCol_SliderGrab]        = ImVec4(0.35f, 0.65f, 1.00f, 1.00f);
    c[ImGuiCol_SliderGrabActive]  = ImVec4(0.45f, 0.75f, 1.00f, 1.00f);

    /* Azul de destaque (cor de acento, como o azul do VS Code) */
    c[ImGuiCol_Button]            = ImVec4(0.24f, 0.48f, 0.90f, 1.00f);
    c[ImGuiCol_ButtonHovered]     = ImVec4(0.30f, 0.55f, 1.00f, 1.00f);
    c[ImGuiCol_ButtonActive]      = ImVec4(0.18f, 0.40f, 0.80f, 1.00f);
    c[ImGuiCol_Header]            = ImVec4(0.24f, 0.48f, 0.90f, 0.35f);
    c[ImGuiCol_HeaderHovered]     = ImVec4(0.24f, 0.48f, 0.90f, 0.55f);
    c[ImGuiCol_HeaderActive]      = ImVec4(0.24f, 0.48f, 0.90f, 0.75f);
    c[ImGuiCol_Tab]               = ImVec4(0.14f, 0.15f, 0.18f, 1.00f);
    c[ImGuiCol_TabHovered]        = ImVec4(0.24f, 0.48f, 0.90f, 0.70f);
    c[ImGuiCol_TabActive]         = ImVec4(0.20f, 0.40f, 0.80f, 1.00f);
    c[ImGuiCol_TabUnfocusedActive]= ImVec4(0.16f, 0.30f, 0.60f, 1.00f);
    c[ImGuiCol_Separator]         = ImVec4(0.24f, 0.25f, 0.30f, 1.00f);
    c[ImGuiCol_Text]              = ImVec4(0.86f, 0.87f, 0.90f, 1.00f);
    c[ImGuiCol_TextDisabled]      = ImVec4(0.45f, 0.47f, 0.52f, 1.00f);

    /* Escala paddings, espaçamentos e arredondamentos proporcionalmente. */
    if (escala != 1.0f)
        s.ScaleAllSizes(escala);
}

void desenharBadge(const char *status) {
    ImVec4 cor;
    if      (strcmp(status, "Ativo")   == 0) cor = ImVec4(0.18f, 0.70f, 0.40f, 1.f);
    else if (strcmp(status, "Inativo") == 0) cor = ImVec4(0.65f, 0.20f, 0.20f, 1.f);
    else                                     cor = ImVec4(0.75f, 0.55f, 0.10f, 1.f);

    ImGui::PushStyleColor(ImGuiCol_Button,        cor);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, cor);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  cor);
    ImGui::SmallButton(status);
    ImGui::PopStyleColor(3);
}

} // namespace tema
