#include "overlay.hpp"
#include "../../imgui/imgui_internal.h"
void m_class::m_overlay::refresh_window() {
	SetWindowPos(D11Overlay, NULL, NULL, NULL, 1920, 1080, 0);
}





static int current_tab = 0;
static float tab_anim = 0.0f;

static bool nigga;
static bool hackfov;
static bool supahack;
static bool supahack2;
static float rusina = 5;
static ImColor fov_color = ImColor(255, 255, 255);

void DrawCustomCursor()
{
    // Hide the Windows system cursor
    while (ShowCursor(FALSE) >= 0); // Keep calling until cursor is hidden

    // Hide ImGui cursor as well
    ImGui::SetMouseCursor(ImGuiMouseCursor_None);

    // Get mouse position
    ImVec2 mouse_pos = ImGui::GetMousePos();

    // Get foreground draw list so cursor is always on top
    ImDrawList* draw_list = ImGui::GetForegroundDrawList();

    // Style 1: Simple Arrow Cursor
    {
        ImVec2 points[3] = {
            mouse_pos,                                        // tip
            ImVec2(mouse_pos.x + 8.0f, mouse_pos.y + 20.0f), // bottom left
            ImVec2(mouse_pos.x + 16.0f, mouse_pos.y + 12.0f) // bottom right
        };

        // Draw filled triangle with outline
        draw_list->AddTriangleFilled(points[0], points[1], points[2], IM_COL32(255, 255, 255, 255));
        draw_list->AddTriangle(points[0], points[1], points[2], IM_COL32(0, 0, 0, 255), 2.0f);
    }
}

static inline const char* hitboxes[] = { "head", "neck", "chest", "pelvis", "random" };
static inline const char* target_mode[] = { "crosshair", "distance" };
static inline const char* boxes_type[] = { "normal", "filled" };
static inline const char* kills_type[] = { "kills", "k", "n" };
static inline const char* level_type[] = { "level", "lvl", "l", "n" };
static inline const char* rank_type[] = { "text", "images" };
static inline const char* snaplines_type[] = { "above", "center", "below" };


auto aimbot_tab() -> void {
    const float child_w = 180.0f;
    const float child_h = 165.0f;
    const float spacing = 10.0f; // space between children

    float total_row_width = child_w * 2 + spacing; // 2 children per row
    float avail_width = ImGui::GetContentRegionAvail().x;
    float offset_x = (avail_width - total_row_width) * 1.2f;
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    // ---- FIRST ROW ----
    ImGui::SetCursorPosX(offset_x);
    ImGui::BeginChild("child_1", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("main");
    ImGui::Checkbox("enable aimbot", &variables_m.aimbot_m.aimbot);
    ImGui::Checkbox(hash_str("enable visibility check"), &variables_m.aimbot_m.visibility_check);

    ImGui::SliderFloat("smoothness", &variables_m.aimbot_m.smoothness, 1, 20);
    ImGui::EndChild();
    // -----


    ImGui::SameLine();
    ImGui::BeginChild("child_2", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("drawing");
    ImGui::Checkbox("enable radius", &variables_m.aimbot_m.show_fov);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(200.0f);

    ImGui::ColorEdit3("", (float*)&m_class::m_visuals_queuery::fov_color, ImGuiColorEditFlags_NoInputs);
    ImGui::SliderFloat("fov", &variables_m.aimbot_m.fov, 1, 300);
    ImGui::EndChild();

    // ---- SECOND ROW ----
    ImGui::Spacing();
    ImGui::Spacing();

    ImGui::SetCursorPosX(offset_x);
    ImGui::BeginChild("child_3", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("target");
    ImGui::Spacing();
    ImGui::SliderFloat("hitchance/accuracy", &variables_m.aimbot_m.hit_chance_acc, 10, 100);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(10.0f / 255.0f, 10.0f / 255.0f, 10.0f / 255.0f, 1.0f));


    const char* bone_type[] = { "head", "chest", "pelvis", "random" };

    // Styl popupu
    ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(40, 40, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.5f);

    // Position for drawing outline later
    ImVec2 combo_pos1 = ImGui::GetCursorScreenPos();
    float combo_width1 = ImGui::CalcItemWidth();
    float combo_height1 = ImGui::GetFrameHeight();

    const char* preview_value = bone_type[variables_m.aimbot_m.hitbox];

    // --- FIX CHILD CLIPPING ---
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImGui::PushClipRect(window->InnerClipRect.Min, window->InnerClipRect.Max, true);
    // --------------------------

    if (ImGui::BeginCombo("bone", preview_value))
    {
        for (int i = 0; i < IM_ARRAYSIZE(bone_type); i++)
        {
            bool checked = (variables_m.aimbot_m.hitbox == i);

            if (ImGui::Checkbox(bone_type[i], &checked))
            {
                if (checked)
                    variables_m.aimbot_m.hitbox = i;
            }
        }

        ImGui::EndCombo();
    }

    ImGui::PopClipRect(); // ← mandatory to restore clipping

    // Outline

    draw_list->AddRect(
        combo_pos1,
        ImVec2(combo_pos1.x + combo_width1, combo_pos1.y + combo_height1),
        IM_COL32(0, 0, 0, 255),
        0.0f, 0, 1.0f
    );

    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(7);


    const char* target_type[] = { "crosshair", "distance" };

    // Styl popupu
    ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(40, 40, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.5f);

    ImVec2 combo_pos21 = ImGui::GetCursorScreenPos();
    float combo_width21 = ImGui::CalcItemWidth();
    float combo_height21 = ImGui::GetFrameHeight();

    const char* preview_value1 = target_type[variables_m.aimbot_m.target_mode];

    if (ImGui::BeginCombo("target", preview_value1))  // ← ZMIENIONE ID!
    {
        for (int i = 0; i < IM_ARRAYSIZE(target_type); i++)
        {
            bool checked = (variables_m.aimbot_m.target_mode == i);

            if (ImGui::Checkbox(target_type[i], &checked))
            {
                if (checked)
                    variables_m.aimbot_m.target_mode = i;
            }
        }

        ImGui::EndCombo();
    }

    // Outline
    draw_list->AddRect(
        combo_pos21,
        ImVec2(combo_pos21.x + combo_width21, combo_pos21.y + combo_height21),
        IM_COL32(0, 0, 0, 255),
        0.0f, 0, 1.0f
    );

    ImGui::PopStyleVar(1);   // ← POPRAWIONE: tylko 1 StyleVar
    ImGui::PopStyleColor(6); // ← POPRAWIONE: tylko 6 kolorów
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("child_4", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("misc");


    enum DisableFlags_ {
        DisableFlags_None = 0,
        DisableFlags_Knocked = 1 << 0,
        DisableFlags_Team = 1 << 1,
        DisableFlags_Bots = 1 << 2,
        DisableFlags_Spectators = 1 << 3,
        DisableFlags_Building = 1 << 4,
        DisableFlags_Pickaxe = 1 << 5
    };

    static int disable_flags = 0;

    int selected_count = 0;
    if (disable_flags & DisableFlags_Knocked) selected_count++;
    if (disable_flags & DisableFlags_Team) selected_count++;
    if (disable_flags & DisableFlags_Bots) selected_count++;
    if (disable_flags & DisableFlags_Spectators) selected_count++;
    if (disable_flags & DisableFlags_Building) selected_count++;
    if (disable_flags & DisableFlags_Pickaxe) selected_count++;

    char preview[64];
    if (selected_count == 0)
        sprintf(preview, "none");
    else if (selected_count == 1)
        sprintf(preview, "1 option");
    else
        sprintf(preview, "%d options", selected_count);

    // Ustaw style dla popup
    ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(40, 40, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.5f);

    ImGui::SetNextWindowSizeConstraints(ImVec2(0, 0), ImVec2(FLT_MAX, 300.0f));

    // Pobierz pozycję i rozmiar przed BeginCombo
    ImVec2 combo_pos = ImGui::GetCursorScreenPos();
    float combo_width = ImGui::CalcItemWidth();
    float combo_height = ImGui::GetFrameHeight();

    if (ImGui::BeginCombo("disable when", preview))
    {
        bool knocked = disable_flags & DisableFlags_Knocked;
        if (ImGui::Checkbox(hash_str("knocked/dying"), &knocked)) {
            if (knocked) disable_flags |= DisableFlags_Knocked;
            else disable_flags &= ~DisableFlags_Knocked;
        }

        bool team = disable_flags & DisableFlags_Team;
        if (ImGui::Checkbox(hash_str("team"), &team)) {
            if (team) disable_flags |= DisableFlags_Team;
            else disable_flags &= ~DisableFlags_Team;
        }

        bool bots = disable_flags & DisableFlags_Bots;
        if (ImGui::Checkbox(hash_str("bots"), &bots)) {
            if (bots) disable_flags |= DisableFlags_Bots;
            else disable_flags &= ~DisableFlags_Bots;
        }

        bool spectators = disable_flags & DisableFlags_Spectators;
        if (ImGui::Checkbox(hash_str("spectators"), &spectators)) {
            if (spectators) disable_flags |= DisableFlags_Spectators;
            else disable_flags &= ~DisableFlags_Spectators;
        }

        bool building = disable_flags & DisableFlags_Building;
        if (ImGui::Checkbox(hash_str("building"), &building)) {
            if (building) disable_flags |= DisableFlags_Building;
            else disable_flags &= ~DisableFlags_Building;
        }

        bool pickaxe = disable_flags & DisableFlags_Pickaxe;
        if (ImGui::Checkbox(hash_str("pickaxing"), &pickaxe)) {
            if (pickaxe) disable_flags |= DisableFlags_Pickaxe;
            else disable_flags &= ~DisableFlags_Pickaxe;
        }

        ImGui::EndCombo();
    }

    ImVec2 combo_min = combo_pos;
    ImVec2 combo_max = ImVec2(combo_pos.x + combo_width, combo_pos.y + combo_height);
    draw_list->AddRect(combo_min, combo_max, IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.f);

    ImGui::PopStyleVar();
    ImGui::PopStyleColor(6);

    // Synchronizuj z istniejącymi boolami
    variables_m.aimbot_m.ignore_knocked = disable_flags & DisableFlags_Knocked;
    variables_m.aimbot_m.ignore_team = disable_flags & DisableFlags_Team;
    variables_m.aimbot_m.ignore_bots = disable_flags & DisableFlags_Bots;
    variables_m.aimbot_m.disable_spectator = disable_flags & DisableFlags_Spectators;
    variables_m.aimbot_m.disable_building = disable_flags & DisableFlags_Building;
    variables_m.aimbot_m.disable_pickaxe = disable_flags & DisableFlags_Pickaxe;
    ImGui::TextDisabled("Smooth while spectators");
    ImGui::SliderFloat("smoothness", &variables_m.aimbot_m.spectator_smoothness, 1, 100);
    ImGui::EndChild();
}



auto visuals_tab() -> void {
    const float child_w = 180.0f;
    const float child_h = 165.0f;
    const float spacing = 10.0f;

    float total_row_width = child_w * 2 + spacing; // 2 children per row
    float avail_width = ImGui::GetContentRegionAvail().x;
    float offset_x = (avail_width - total_row_width) * 1.2f;
    ImGuiWindowFlags child_flags = ImGuiWindowFlags_NoScrollbar;
    // ---- FIRST ROW ----


    ImGui::SetCursorPosX(offset_x);
    ImGui::BeginChild("child_1", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("main");
    ImGui::Checkbox("enable visuals", &variables_m.visuals_m.enable);
    ImGui::Checkbox(hash_str("enable visibility check"), &variables_m.visuals_m.visibility_check);
    ImGui::Checkbox(hash_str("draw box"), &variables_m.visuals_m.box);

    ImGui::Checkbox(hash_str("skeleton"), &variables_m.visuals_m.skeleton);
    ImGui::Checkbox(hash_str("player state"), &variables_m.visuals_m.player_state);
    ImGui::Checkbox(hash_str("snaplines"), &variables_m.visuals_m.snaplines);
    ImGui::EndChild();
    // -----


    ImGui::SameLine();
    ImGui::BeginChild("child_2", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("text");
    ImGui::Checkbox("platforms", &variables_m.visuals_m.platform);
    ImGui::Checkbox("distance", &variables_m.visuals_m.distance);
    ImGui::Checkbox("username", &variables_m.visuals_m.username);
    ImGui::Checkbox("current weapon", &variables_m.visuals_m.draw_weapon);
    ImGui::Checkbox("kills", &variables_m.visuals_m.kills);
    ImGui::Checkbox("level", &variables_m.visuals_m.level);
    ImGui::Checkbox("rank", &variables_m.visuals_m.rank);
    ImGui::Checkbox(hash_str("spectators"), &variables_m.visuals_m.spectators);
    ImGui::Checkbox(hash_str("building state"), &variables_m.visuals_m.building_state);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(200.0f);
    ImGui::ColorEdit3("", (float*)&fov_color, ImGuiColorEditFlags_NoInputs);
    ImGui::SliderFloat("fov", &variables_m.aimbot_m.fov, 1, 300);
    ImGui::EndChild();

    // ---- SECOND ROW ----
    ImGui::Spacing();
    ImGui::Spacing();

    ImGui::SetCursorPosX(offset_x);
    ImGui::BeginChild("child_3", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("type");
    ImGui::Spacing();
    const char* boxes_type[] = { "2D", "3D", "Cornered", "Filled" };

    // Styl popupu
    ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(40, 40, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.5f);

    // Position for drawing outline later
    ImVec2 combo_pos = ImGui::GetCursorScreenPos();
    float combo_width = ImGui::CalcItemWidth();
    float combo_height = ImGui::GetFrameHeight();

    const char* preview_value = boxes_type[variables_m.visuals_m.box_type];

    // --- FIX CHILD CLIPPING ---
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImGui::PushClipRect(window->InnerClipRect.Min, window->InnerClipRect.Max, true);
    // --------------------------

    if (ImGui::BeginCombo("box", preview_value))
    {
        for (int i = 0; i < IM_ARRAYSIZE(boxes_type); i++)
        {
            bool checked = (variables_m.visuals_m.box_type == i);

            if (ImGui::Checkbox(boxes_type[i], &checked))
            {
                if (checked)
                    variables_m.visuals_m.box_type = i;
            }
        }

        ImGui::EndCombo();
    }

    ImGui::PopClipRect(); // ← mandatory to restore clipping

    // Outline
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    draw_list->AddRect(
        combo_pos,
        ImVec2(combo_pos.x + combo_width, combo_pos.y + combo_height),
        IM_COL32(0, 0, 0, 255),
        0.0f, 0, 1.0f
    );

    ImGui::PopStyleVar();
    ImGui::PopStyleColor(6);

    const char* snapline_type[] = { "above", "center", "below" };

    // Styl popupu
    ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(40, 40, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.5f);

    // Position for drawing outline later
    ImVec2 combo_pos3 = ImGui::GetCursorScreenPos();
    float combo_width3 = ImGui::CalcItemWidth();
    float combo_height3 = ImGui::GetFrameHeight();

    const char* preview_value3 = snapline_type[variables_m.visuals_m.snapline_pos];

    // --- FIX CHILD CLIPPING ---
    ImGuiWindow* window5 = ImGui::GetCurrentWindow();
    ImGui::PushClipRect(window5->InnerClipRect.Min, window5->InnerClipRect.Max, true);
    // --------------------------

    if (ImGui::BeginCombo("snapline", preview_value3))
    {
        for (int i = 0; i < IM_ARRAYSIZE(snapline_type); i++)
        {
            bool checked = (variables_m.visuals_m.snapline_pos == i);

            if (ImGui::Checkbox(snapline_type[i], &checked))
            {
                if (checked)
                    variables_m.visuals_m.snapline_pos = i;
            }
        }

        ImGui::EndCombo();
    }

    ImGui::PopClipRect(); // ← mandatory to restore clipping


    draw_list->AddRect(
        combo_pos,
        ImVec2(combo_pos.x + combo_width, combo_pos.y + combo_height),
        IM_COL32(0, 0, 0, 255),
        0.0f, 0, 1.0f
    );

    ImGui::PopStyleVar();
    ImGui::PopStyleColor(6);

    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("child_4", ImVec2(child_w, child_h), true);
    ImGui::TextDisabled("misc");
    ImGui::Checkbox(hash_str("colors based on teamid"), &variables_m.visuals_m.colors_based_on_team);
    ImGui::Checkbox(hash_str("ignore self"), &variables_m.visuals_m.ignore_self_esp);
    ImGui::Checkbox(hash_str("ignore knocked/dying"), &variables_m.visuals_m.ignore_knocked);
    ImGui::Checkbox(hash_str("ignore team"), &variables_m.visuals_m.ignore_team);
    ImGui::Checkbox(hash_str("ignore bots"), &variables_m.visuals_m.ignore_bots);

    ImGui::EndChild();
}

bool invisible_hacker_button(const char* label)
{
    ImVec2 text_sizeito = ImGui::CalcTextSize(label);
    ImGui::InvisibleButton(label, text_sizeito);

    bool hovered = ImGui::IsItemHovered();
    bool clicked = ImGui::IsItemClicked();

    ImGui::GetWindowDrawList()->AddText(
        ImGui::GetItemRectMin(),
        hovered ? IM_COL32(255, 80, 80, 255) : IM_COL32_WHITE,
        label
    );

    return clicked;
}

BOOL m_class::m_overlay::m_initialize_imgui()
{
	
	ADVANCED_PRINT();
    ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.IniFilename = NULL;

    ImFontConfig fontConfig;
    fontConfig.RasterizerMultiply = 1.4f;

    creato_font = io.Fonts->AddFontFromMemoryTTF(&creato, sizeof creato, 11, NULL, io.Fonts->GetGlyphRangesCyrillic());
    creato_font_esp = io.Fonts->AddFontFromMemoryTTF(&creato, sizeof creato, 40, NULL, io.Fonts->GetGlyphRangesCyrillic());
    proggy_clean = io.Fonts->AddFontDefault();
    cfelllllllllll_font = io.Fonts->AddFontFromMemoryTTF((void*)cfel_font, sizeof(cfel_font), 9.0f, NULL, NULL);

    cfelllllllllll_font_esp = io.Fonts->AddFontFromMemoryTTF((void*)cfel_font, sizeof(cfel_font), 13.0f, NULL, NULL);
    {
        D3DX11_IMAGE_LOAD_INFO image; ID3DX11ThreadPump* pump{ nullptr };
    }

    if (ImGui_ImplWin32_Init(D11Overlay)) {
        if (ImGui_ImplDX11_Init(p_device, p_device_context))
            return TRUE;
    }
    return FALSE;
}

BOOL m_class::m_overlay::m_create_render_target()
{
	
	ADVANCED_PRINT();
    ID3D11Texture2D* RenderBuffer = nullptr;
    if (SUCCEEDED(p_swap_chain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<LPVOID*>(&RenderBuffer)))) {
        p_device->CreateRenderTargetView(RenderBuffer, NULL, &p_render_target);
        RenderBuffer->Release();
    }
    return TRUE;
}

void m_class::m_overlay::m_load_styles()
{
	

    ImGuiStyle& style = ImGui::GetStyle();

    auto color = style.Colors;
    // --- main window ---
    color[ImGuiCol_WindowBg] = ImColor(20, 20, 20, 255);
    color[ImGuiCol_Border] = ImColor(40, 40, 40, 255);

    // --- combo box ---
    color[ImGuiCol_Header] = ImColor(70, 70, 70, 255);   // selected item
    color[ImGuiCol_HeaderHovered] = ImColor(100, 100, 100, 255); // hovered item
    color[ImGuiCol_HeaderActive] = ImColor(222, 12, 37, 255);    // active/pressed

    // --- buttons ---
    color[ImGuiCol_Button] = ImColor(50, 50, 50, 255);   // normal
    color[ImGuiCol_ButtonHovered] = ImColor(75, 75, 75, 255);   // hover
    color[ImGuiCol_ButtonActive] = ImColor(75, 75, 75, 255);  // pressed (green accent)

    color[ImGuiCol_FrameBg] = ImColor(70, 70, 70, 255);
    color[ImGuiCol_FrameBgActive] = ImColor(222, 12, 37, 255);
    color[ImGuiCol_FrameBgHovered] = ImColor(150, 150, 150, 255);
    color[ImGuiCol_CheckMark] = ImColor(222, 12, 37, 255);


    // ---explains it ---
    color[ImGuiCol_TitleBg] = ImColor(25, 25, 25, 255);   // unfocused
    color[ImGuiCol_TitleBgActive] = ImColor(40, 40, 40, 255);   // focused
    color[ImGuiCol_TitleBgCollapsed] = ImColor(20, 20, 20, 255);   // collapsed

    // ---childs ---
    //color[ImGuiCol_ChildBg] = ImColor(25, 25, 25, 255);


// --- combo box ---
    color[ImGuiCol_FrameBg] = ImColor(38, 38, 38, 255);          // combo box background
    color[ImGuiCol_FrameBgHovered] = ImColor(50, 50, 50, 255);   // ADD THIS - combo box hover
    color[ImGuiCol_FrameBgActive] = ImColor(60, 60, 60, 255);    // ADD THIS - combo box active/clicked
    color[ImGuiCol_Header] = ImColor(222, 12, 37, 255);           // selected item in dropdown
    color[ImGuiCol_HeaderHovered] = ImColor(222, 12, 37, 255); // hovered item in dropdown
    color[ImGuiCol_HeaderActive] = ImColor(222, 12, 37, 255);    // active/pressed item
    color[ImGuiCol_PopupBg] = ImColor(30, 30, 30, 0);          // dropdown


    style.ScrollbarSize = 10.0f;   // cienki scrollbar
    style.ScrollbarRounding = 2.0f;    // lekkie zaokrąglenie jak reszta UI

    // --- KOLORY ---
    style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.05f, 0.05f, 1.0f); // bardzo ciemne tło
    style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.80f, 0.05f, 0.05f, 1.0f); // czerwony grab
    style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1.00f, 0.10f, 0.10f, 1.0f); // jaśniejszy na hover
    style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.70f, 0.00f, 0.00f, 1.0f); // ciemniejszy na click

    // --- BORDER SCROLLBARA ---
    style.FrameBorderSize = 1.0f;                // włącza border
    style.Colors[ImGuiCol_Border] = ImVec4(0, 0, 0, 0.8f);  // mocny czarny border



    // optional: make rounding consistent
    style.FrameRounding = 0.0f;
    style.WindowRounding = 0.0f;
    style.GrabRounding = 0.0f;
    style.ChildBorderSize = 1.4f;
}



void m_class::m_overlay::m_draw_menu()
{
    DrawCustomCursor();
    m_load_styles();
    char username[256];
    DWORD username_len = sizeof(username);
    GetUserNameA(username, &username_len);

    ImGui::PushFont(cfelllllllllll_font);

    ImGui::SetNextWindowSize(ImVec2(415, 465));
    ImGui::Begin("haxx menu", NULL, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoDecoration);

    ImGui::Text("russsian hax.gg");
    ImGui::SameLine();

    ImGui::Dummy(ImVec2(-10.0f, -10.0f));
    ImGui::SameLine();

    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddLine(
        ImVec2(pos.x, pos.y),
        ImVec2(pos.x, pos.y + ImGui::GetTextLineHeight()),
        IM_COL32(255, 255, 255, 255),
        1.0f
    );

    ImGui::Dummy(ImVec2(0.0f, 0.0f));
    ImGui::SameLine();
    ImGui::Text("%s", username);
    ImGui::SameLine();
    float hacker_width = ImGui::GetWindowSize().x;
    float textxd = ImGui::CalcTextSize("X").x;
    ImGui::SetCursorPosX(hacker_width - textxd - 10);

    if (invisible_hacker_button("X")) {
        // bluescreen"
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::BeginChild("tab child", ImVec2(400, 28), true, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoDecoration);

    static const char* tabs[] = { "combat", "visuals", "miscellaneous", "others", "config" };
    static int tab_count = IM_ARRAYSIZE(tabs);

    static float anim_x = 0.0f;
    static float anim_w = 0.0f;
    static bool anim_initialized = false;

    ImVec2 tab_min[16];
    ImVec2 tab_max[16];

    const float tab_spacing = 25.0f;

    for (int i = 0; i < tab_count; i++)
    {
        if (i > 0) ImGui::SameLine(0, tab_spacing);

        ImVec2 textSize = ImGui::CalcTextSize(tabs[i]);

        ImGui::InvisibleButton(tabs[i], ImVec2(textSize.x, textSize.y + 4.0f));

        bool hovered = ImGui::IsItemHovered();
        bool clicked = ImGui::IsItemClicked();

        if (clicked)
            current_tab = i;

        ImU32 col = (current_tab == i) ? IM_COL32(222, 12, 37, 255) :
            (hovered ? IM_COL32(255, 255, 255, 255) : IM_COL32(255, 255, 255, 180));

        ImGui::GetWindowDrawList()->AddText(ImGui::GetItemRectMin(), col, tabs[i]);

        // store rects for animated underline
        tab_min[i] = ImGui::GetItemRectMin();
        tab_max[i] = ImGui::GetItemRectMax();
    }

    if (!anim_initialized)
    {
        anim_x = tab_min[current_tab].x;
        anim_w = tab_max[current_tab].x - tab_min[current_tab].x;
        anim_initialized = true;
    }

    float target_x = tab_min[current_tab].x;
    float target_w = tab_max[current_tab].x - tab_min[current_tab].x;
    anim_x = ImLerp(anim_x, target_x, 0.18f);
    anim_w = ImLerp(anim_w, target_w, 0.18f);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    float line_y = tab_max[current_tab].y + 2.0f;
    dl->AddRectFilled(
        ImVec2(anim_x, line_y),
        ImVec2(anim_x + anim_w, line_y + 3.0f),
        IM_COL32(222, 12, 37, 255),
        1.0f
    );

    ImGui::EndChild();


    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(30, 30, 30, 255)); // dark gray background
    // ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(100, 100, 100, 255)); // darker border
    ImGui::BeginChild("main child", ImVec2(400, 365), true, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoDecoration);

    ImGui::PopStyleColor(1);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(35, 35, 35, 255)); // dark gray background
    switch (current_tab) {
    case 0:
        aimbot_tab();
        break;
    case 1:
        visuals_tab();
    }
    ImGui::PopStyleColor(1);

    ImGui::EndChild();


time:
    {
        ImGui::PushFont(cfelllllllllll_font);
        std::time_t t = std::time(nullptr);
        std::tm timeInfo{};
        localtime_s(&timeInfo, &t);   // safe

        char timeStr[32];
        std::strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeInfo);

        float windowHeight = ImGui::GetWindowSize().y + 5;
        float footerOffset = 25.0f;

        ImGui::SetCursorPosY(windowHeight - footerOffset);

        float textWidth = ImGui::CalcTextSize(timeStr).x;
        float windowWidth = ImGui::GetWindowSize().x;

        ImGui::SetCursorPosX((windowWidth - textWidth) * 0.5f);

        ImGui::Text("%s", timeStr);
        ImGui::PopFont();
    }

    ImGui::End();
    ImGui::PopFont();

}

static inline bool enable = false;

BOOL m_class::m_overlay::m_create_swapchain()
{
	
	ADVANCED_PRINT();
    DXGI_SWAP_CHAIN_DESC SwapChainDC{};
    ZeroMemory(&SwapChainDC, sizeof(SwapChainDC));
    SwapChainDC.BufferCount = 2;
    SwapChainDC.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    SwapChainDC.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    SwapChainDC.OutputWindow = D11Overlay;
    SwapChainDC.SampleDesc.Count = 1;
    SwapChainDC.Windowed = TRUE;
    SwapChainDC.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    SwapChainDC.BufferDesc.RefreshRate.Numerator = 240;
    SwapChainDC.BufferDesc.RefreshRate.Denominator = 1;
    SwapChainDC.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    D3D_FEATURE_LEVEL vFeatureLevel;
    D3D_FEATURE_LEVEL vFeatureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };

    HRESULT create = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0,
        vFeatureLevelArray, 2, D3D11_SDK_VERSION, &SwapChainDC, &p_swap_chain,
        &p_device, &vFeatureLevel, &p_device_context);

    if (FAILED(create))
        return FALSE;

    if (!m_create_render_target())
        return FALSE;

    p_device_context->OMSetRenderTargets(1, &p_render_target, NULL);
    return TRUE;
}

BOOL m_class::m_overlay::m_initialize_overlay()
{
	
	ADVANCED_PRINT();
    if (!m_hijack())
        return FALSE;

    if (!m_create_swapchain())
        return FALSE;

    if (!m_initialize_imgui())
        return FALSE;

    return TRUE;
}

void circle(const uengine::fvector2d& pos, int radius, uint32_t color, int segments, float thickness) {
	
	ADVANCED_PRINT();
    ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(pos.x, pos.y), radius, color, segments, thickness);
}

void draw_fov_circle(float x, float y, float radius, ImColor color, int segments, float thickness) {
	
	ADVANCED_PRINT();
    circle(uengine::fvector2d(x, y), radius, color, segments, thickness);
}

inline void c_draw_fov() {
	
	ADVANCED_PRINT();
    float AimRadius = (variables_m.aimbot_m.fov * variables_m.screen_m.screen_center_w / uengine::camera.field_of_view) / 10;
    draw_fov_circle(variables_m.screen_m.screen_center_w, variables_m.screen_m.screen_center_h, AimRadius, ImColor(255, 255, 255), 99, 0.0f);
}

void m_class::m_overlay::toggle_clickability(bool enable) {
	
	ADVANCED_PRINT();
    LONG style = GetWindowLongA(D11Overlay, GWL_EXSTYLE);

    if (enable) {
        style &= ~WS_EX_TRANSPARENT;
        style &= ~WS_EX_LAYERED;
    }
    else {
        style |= WS_EX_TRANSPARENT;
        style |= WS_EX_LAYERED;
    }

    SetWindowLongA(D11Overlay, GWL_EXSTYLE, style);
}
HCURSOR invisible_cursor = NULL;
HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

void setcursor(bool visible, DWORD size) // set bool visible = 0 - invisible, bool visible = 1 - visible
{
    if (size == 0)
    {
        size = 20;	// default cursor size Changing to numbers from 1 to 20, decreases cursor width
    }
    CONSOLE_CURSOR_INFO lpCursor;
    lpCursor.bVisible = visible;
    lpCursor.dwSize = size;
    SetConsoleCursorInfo(console, &lpCursor);
}

BOOL m_class::m_overlay::m_initialize_render()
{
	
	ADVANCED_PRINT();
    static ImVec4 vCleanColor{ 0, 0, 0, 0 };
    auto draw_list = ImGui::GetBackgroundDrawList();

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    m_class::m_overlay::toggle_clickability( enable );


    {
		if ( GetAsyncKeyState( VK_F2 ) )
		{
			refresh_window( );
		}
		/*if (variables_m.aimbot_m.show_fov)
		{
			c_draw_fov();
		}
     */
        //if (variables_m.visuals_m.radar)
        //{
        //    m_class::m_visuals_queuery::render_radar_base( );
        //}
        m_class::m_visuals_queuery::visuals( );
       /* m_class::m_visuals_queuery::render_radar_base();*/
		
	/*	if ( variables_m.world_m.enable )
		{*/
			m_class::m_world_queuery::tick( draw_list );
		

        if (GetAsyncKeyState(VK_INSERT) & 1) enable = !enable;
        if ( enable )
        {

            m_class::m_overlay::m_draw_menu();
            ImGuiIO& io = ImGui::GetIO();
			io.MouseDown[0] = true;

            POINT p_cursor;
            GetCursorPos(&p_cursor);
            io.MousePos.x = p_cursor.x;
            io.MousePos.y = p_cursor.y;

            if (GetAsyncKeyState(VK_LBUTTON)) {
                io.MouseDown[0] = true;
                io.MouseClicked[0] = true;
                io.MouseClickedPos[0].x = io.MousePos.x;
                io.MouseClickedPos[0].x = io.MousePos.y;

            }
            else
                io.MouseDown[0] = false;
        }
       

    }

    ImGui::Render();

    p_device_context->OMSetRenderTargets(1, &p_render_target, NULL);
    p_device_context->ClearRenderTargetView(p_render_target, (float*)&vCleanColor);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    p_swap_chain->Present(variables_m.vsync, 0); 
    return TRUE;
}

BOOL m_class::m_overlay::tick()
{
	
	ADVANCED_PRINT();
    auto overlay = m_initialize_overlay( );

    std::thread([]() { m_entity::queuery::execute(); }).detach();
    std::thread([]() { m_class::m_world_queuery::tick(); }).detach();
	std::thread([]() { m_class::m_aimbot_queuery::tick(); }).detach();

    if ( !overlay )
        return FALSE;

    switch ( overlay ) {
    case 0: {
        break;
    }
    case 1: {

        while (m_initialize_render()) {

        }
        break;
    }
    }

    return TRUE;
}
