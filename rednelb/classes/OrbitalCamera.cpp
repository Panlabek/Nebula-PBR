#include "OrbitalCamera.h"
std::tuple<glm::vec3, glm::vec3, glm::vec3> OrbitalCamera::basis() const {
	glm::vec3 forward(std::cos(pitch_) * std::cos(yaw_), std::sin(pitch_), std::cos(pitch_) * std::sin(yaw_));
	forward = glm::normalize(forward);
	const glm::vec3 worldUp(0, 1, 0);
	glm::vec3 right = glm::normalize(glm::cross(worldUp, forward));
	glm::vec3 up = glm::normalize(glm::cross(forward, right));
	return { right,up,forward };
}
void OrbitalCamera::orbit(float dx_px, float dy_px) {
	float sensYaw = 2.0f * glm::pi<float>() / float(std::max(1, vpW_));
	float sensPitch = 2.0f * glm::pi<float>() / float(std::max(1, vpH_));
	yaw_ += dx_px * sensYaw;
	pitch_ += dy_px * sensPitch;
	const float lim = 1.55f; // circa 90 deegres
	pitch_ = std::clamp(pitch_, -lim, lim);
}
void OrbitalCamera::pan(float dx_px, float dy_px) {
	float worldPerPixel = 2.0f * distance_ * std::tan(glm::radians(fov_deg_ * 0.5f)) / float(std::max(1, vpH_));
	auto b = basis();
	pivot_ -= right() * (dx_px * worldPerPixel);
	pivot_ += cameraUp() * (dy_px * worldPerPixel);
}
void OrbitalCamera::dolly(float scrollSteps) {
	float factor = std::pow(0.9f, scrollSteps);
	distance_ = std::clamp(distance_ * factor, 0.05f, 1e6f);
}
glm::mat4 OrbitalCamera::view() const {
	return glm::lookAt(position(), pivot_, cameraUp());
}
glm::mat4 OrbitalCamera::projection() const {
	float aspect = float(vpW_) / float(vpH_);
	return glm::perspective(glm::radians(fov_deg_), aspect, nearZ_, farZ_);
}
