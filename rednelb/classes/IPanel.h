#pragma once
struct IPanel {
	virtual ~IPanel() = default;
	virtual void draw() = 0;
	bool isOpen = true;
};
