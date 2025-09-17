#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <tuple>
#include <algorithm>
class OrbitalCamera {
public:
	OrbitalCamera(glm::vec3 pivot, float distance, float fov_deg, int vpW, int vpH) :
		pivot_(pivot), distance_(distance), fov_deg_(fov_deg), vpW_(vpW), vpH_(vpH) {
	}
	void setViewport(int w, int h) {
		vpW_ = std::max(1, w);
		vpH_ = std::max(1, h);
	}
	void orbit(float dx_px, float dy_px);
	void pan(float dx_px, float dy_px);
	void dolly(float scrollSteps);
	glm::mat4 view() const;
	glm::mat4 projection() const;
	glm::vec3 forward() const { return std::get<2>(basis()); }
	glm::vec3 right() const { return std::get<0>(basis()); }
	glm::vec3 cameraUp() const { return std::get<1>(basis()); }
	glm::vec3 position() const {
		return pivot_ + forward() * distance_;
	}
	// getters and setters
	bool get_mmb_clicked() const {
		return mmb_;
	}
	void set_mmb(bool val) {
		mmb_ = val;
	}
	bool get_first() const {
		return first_;
	}
	void set_first(bool val) {
		first_ = val;
	}
	float get_lastX() const {
		return lastX_;
	}
	float get_lastY() const {
		return lastY_;
	}
	void set_lastX(float val) {
		lastX_ = val;
	}
	void set_lastY(float val) {
		lastY_ = val;
	}
private:
	glm::vec3 pivot_{ 0.0f,0.0f,0.0f };
	float yaw_ = 1.55f;
	float pitch_ = 0.7f;
	float distance_ = 5.0f;
	float fov_deg_ = 50.0f;
	float nearZ_ = 0.1f, farZ_ = 1000.0f;
	int vpW_ = 800, vpH_ = 600;
	bool mmb_ = false;
	bool first_ = false;
	float lastX_ = vpW_ / 2;
	float lastY_ = vpH_ / 2;
	std::tuple<glm::vec3, glm::vec3, glm::vec3> basis() const;
};
