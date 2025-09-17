#pragma once
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>
#include "IPanel.h"

class UIManager {
public:
	void init(GLFWwindow* window, const char* glsl = "#version 460");
	void beginFrame(); // NewFrame + DockSpace
	void drawPanels();
	void endFrame(); // Render
	void shutdown();
	template<typename T, typename... Args>
	T* addPanel(Args&&... args) {
		panels.emplace_back(std::make_unique<T>(std::forward<Args>(args)...));
		return static_cast<T*>(panels.back().get());
	}
private:
	void drawDockSpace();
	std::vector<std::unique_ptr<IPanel>> panels;
	bool layoutBuilt_ = false;
};
