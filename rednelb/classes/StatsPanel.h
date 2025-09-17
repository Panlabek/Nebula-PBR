#pragma once
#include "IPanel.h"
#include <imgui/imgui.h>
#include <functional>
class StatsPanel : public IPanel {
public:
	void smooth(double dt) {
		if (ema < 0.0) ema = dt;
		else ema = 0.9 * ema + 0.1 * dt;
	}
	void draw() override {
		ImGui::Begin("Stats", &isOpen);
		double ms = ema * 1000.0;
		double fps = (ema > 0.0) ? 1.0 / ema : 0.0;
		ImGui::Text("Frame %.2f ms", ms);
		ImGui::Text("FPS: %.0f", fps);
		ImGui::End();
	}
private:
	float ema = -1;
};
