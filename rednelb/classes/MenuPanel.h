#pragma once
#include "IPanel.h"
#include <imgui/imgui.h>
class MenuPanel : public IPanel {
public:
    MenuPanel() { isOpen = true; }
    bool getDrawGrid() const { return drawGrid_; }
    bool getDrawWorldGizmo() const { return drawWorldGizmo_; }
    void draw() override {
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("Debug")) {
                ImGui::MenuItem("Draw Grid", nullptr, &drawGrid_);
                ImGui::MenuItem("Draw World Axis", nullptr, &drawWorldGizmo_);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
    }
private:
    bool drawGrid_ = false;
    bool drawWorldGizmo_ = false;
};

