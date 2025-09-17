#pragma once
#include "IPanel.h"
#include <imgui/imgui.h>
#include "glm/glm.hpp"

class InspectorPanel : public IPanel {
public:
    void draw() override {
        ImGui::Begin("Inspector", &isOpen);
        ImGui::Separator();
        const char* current = materials[selected_mat].c_str();
        if (ImGui::BeginCombo("Material", current)) {
            for (int i = 0; i < materials.size(); i++) {
                bool is_selected = (selected_mat == i);
                if (ImGui::Selectable(materials[i].c_str(), is_selected)) {
                    selected_mat = i;
                }
                if (is_selected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }

        ImGui::Separator();
        const char* current_env = env[selected_env].c_str();
        if (ImGui::BeginCombo("Environment", current_env)) {
            for (int i = 0; i < env.size(); i++) {
                bool is_selected = (selected_env == i);
                if (ImGui::Selectable(env[i].c_str(), is_selected)) {
                    selected_env = i;
                }
                if (is_selected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }

        ImGui::Separator();

        ImGui::Checkbox("Orbit Light", &orbit_light);

        ImGui::Separator();
        ImGui::SliderFloat("Light R", &lightColor.x, 0.0f, 1000.0f, "%.1f");
        ImGui::SliderFloat("Light G", &lightColor.y, 0.0f, 1000.0f, "%.1f");
        ImGui::SliderFloat("Light B", &lightColor.z, 0.0f, 1000.0f, "%.1f");

        ImGui::End();
    }

    int selected_mat = 0;
    int selected_env = 0;
    std::vector<std::string> materials = { "iron", "gold", "plastic" , "titanium" };
    std::vector<std::string> env = { "cosmos", "loft", "restaurant" };

    bool orbit_light = true;
    glm::vec3 getLightColor() const { return lightColor; }

private:
    float rough = 0.5f, metal = 0.0f;
    glm::vec3 lightColor= glm::vec3(150.0f,150.0f,150.0f);
};

