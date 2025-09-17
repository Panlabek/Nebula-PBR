#include "Window.h"

Window::Window(const Config& cfg): cfg_(cfg) {
	(void)GlfwContext::instance();
	// hints settings boilerplate
	glfwDefaultWindowHints();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, cfg_.gl_major);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, cfg_.gl_minor);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, cfg_.core_profile ? GLFW_OPENGL_CORE_PROFILE : GLFW_OPENGL_ANY_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, cfg_.resizable ? GLFW_TRUE : GLFW_FALSE);
	glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, cfg_.transparent_fb ? GLFW_TRUE : GLFW_FALSE);
	glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);
	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
	if (cfg_.debug_context) glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
	// window creation
	handle_ = glfwCreateWindow(cfg_.width, cfg_.height, cfg_.title.c_str(), nullptr, nullptr);
	if (!handle_) throw std::runtime_error("glfwCreateWindow() failed!");
	// setting user pointer so we can set up callbacks easily
	glfwSetWindowUserPointer(handle_, this);

	makeContextCurrent();
	setVsync(cfg_.vsync);
	// current dims
	int fbw, fbh;
	glfwGetFramebufferSize(handle_, &fbw, &fbh);
	fb_width_ = fbw; fb_height_ = fbh;
	// Setting up Callbacks
	glfwSetFramebufferSizeCallback(handle_, [](GLFWwindow* w, int W, int H) {
		auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
		self->fb_width_ = W; self->fb_height_ = H;
		if (self->onResize) self->onResize(W, H);
	});
	glfwSetWindowCloseCallback(handle_, [](GLFWwindow* w) {
		auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
		self->should_close_ = true;
	});
	glfwSetKeyCallback(handle_, [](GLFWwindow* w, int key, int scancode, int action, int mods) {
		auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
		if (self->onKey) self->onKey(key, scancode, action, mods);
	});
	glfwSetCursorPosCallback(handle_, [](GLFWwindow* w, double x, double y) {
		auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
		if (self->onMouseMove) self->onMouseMove(x, y);
	});
	glfwSetMouseButtonCallback(handle_, [](GLFWwindow* w, int button, int action, int mods) {
		auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
		if (self->onMouseButton) self->onMouseButton(button, action, mods);
	});
	glfwSetScrollCallback(handle_, [](GLFWwindow* w, double dx, double dy) {
		auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
		if (self->onScroll) self->onScroll(dx, dy);
	});
	last_tp_ = clock::now();
}
void Window::moveFrom(Window&& o) {
	cfg_ = std::move(o.cfg_);
	handle_ = o.handle_; o.handle_ = nullptr;
	vsync_ = o.vsync_;
	fb_width_ = o.fb_width_; fb_height_ = o.fb_height_;
	should_close_ = o.should_close_;
	onResize = std::move(o.onResize);
	onKey = std::move(o.onKey);
	onMouseMove = std::move(o.onMouseMove);
	onMouseButton = std::move(o.onMouseButton);
	onScroll = std::move(o.onScroll);
	last_tp_ = o.last_tp_;
	if (handle_) glfwSetWindowUserPointer(handle_, this);
}