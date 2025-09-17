#pragma once
#include "IPanel.h"
#include <imgui/imgui.h>
#include <cstdint>

class ScenePanel : public IPanel {
public:
	void setSceneTexture(unsigned int tex) { sceneTex = tex; }
	ImVec2 contentSize() const { return lastAvail; }
	bool isHovered() const { return hovered; }
	bool isFocused() const { return focused; }
	void draw() override {
		ImGui::Begin("Scene", &isOpen, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
		lastAvail = ImGui::GetContentRegionAvail();
		if (sceneTex) {
			ImGui::Image((ImTextureID)(intptr_t)sceneTex, lastAvail, ImVec2(0, 1), ImVec2(1, 0));
			hovered = ImGui::IsItemHovered();
			focused = ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows);
		}
		else {
			ImGui::TextDisabled("No scene texture");
			hovered = ImGui::IsItemHovered();
			focused = ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows);
		}
		ImGui::End();
	}

private:
	unsigned int sceneTex= 0;
	ImVec2 lastAvail{ 0,0 };
	bool hovered = false, focused = false;
};
