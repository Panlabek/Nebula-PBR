#pragma once
#include <iostream>
#include <functional>
#include <GLFW/glfw3.h>
#include <chrono>

// singleton for initializing Glfw
class GlfwContext {
public:
    GlfwContext(const GlfwContext&) = delete;
    GlfwContext& operator=(const GlfwContext&) = delete;
    GlfwContext(GlfwContext&&) = delete;
    GlfwContext& operator=(GlfwContext&&) = delete;
    static GlfwContext& instance() {
        static GlfwContext ctx;
        return ctx;
    }
private:
    GlfwContext() {
        glfwSetErrorCallback([](int code, const char* msg) {
            fprintf(stderr, "[GLFW Error %d] %s\n", code, msg);
        });
        if (!glfwInit()) throw std::runtime_error("glfwInit() failed!");
    }
    ~GlfwContext() {
        glfwTerminate();
    }
};

class Window {
public:
    struct Config {
        int width = 1280;
        int height = 720;
        std::string title = "GLFW Window";
        bool vsync = true;
        int gl_major = 4;
        int gl_minor = 6;
        bool core_profile = true;
        bool resizable = true;
        bool transparent_fb = false;
        bool debug_context = false;
    };
    explicit Window(const Config& cfg);
    ~Window() {
        if (handle_) {
            glfwDestroyWindow(handle_);
            handle_ = nullptr;
        }
    }
    // no copying
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    // move operation
    Window(Window&& other) noexcept { moveFrom(std::move(other)); }
    Window& operator=(Window&& other) noexcept {
        if (this != &other) { this->~Window(); moveFrom(std::move(other)); }
        return *this;
    }
    // core functions
    bool shouldClose() const { return should_close_ || glfwWindowShouldClose(handle_); }
    void requestClose() { should_close_ = true; }
    void poll() { glfwPollEvents(); }
    void swap() { glfwSwapBuffers(handle_); }
    void makeContextCurrent() { glfwMakeContextCurrent(handle_); }
    void detachContext() { glfwMakeContextCurrent(nullptr); }
    void setVsync(bool on) { glfwSwapInterval(on ? 1 : 0); vsync_ = on; }
    bool vsync() const { return vsync_; }
    GLFWwindow* raw() const { return handle_; }
    int width() const { int w, h; glfwGetWindowSize(handle_, &w, &h); return w; }
    int height() const { int w, h; glfwGetWindowSize(handle_, &w, &h); return h; }
    int fbWidth() const { return fb_width_; }
    int fbHeight() const { return fb_height_; }
    void setTitle(const std::string& t) { glfwSetWindowTitle(handle_, t.c_str()); }
    bool keyDown(int key) const { return glfwGetKey(handle_, key) == GLFW_PRESS; }
    bool mouseDown(int button) const { return glfwGetMouseButton(handle_, button) == GLFW_PRESS; }
    std::pair<double, double> cursorPos() const { double x, y; glfwGetCursorPos(handle_, &x, &y); return { x,y }; }
    //delta time
    double tick() {
        auto now = clock::now();
        std::chrono::duration<double> d = now - last_tp_;
        last_tp_ = now;
        return d.count();
    }
    //user settable callbacks
    std::function<void(int, int)> onResize;
    std::function<void(int, int, int, int)> onKey;
    std::function<void(int, int)> onMouseMove;
    std::function<void(int, int, int)> onMouseButton;
    std::function<void(double, double)> onScroll;
private:
    using clock = std::chrono::high_resolution_clock;
    clock::time_point last_tp_{};
    GLFWwindow* handle_ = nullptr;
    Config cfg_;
    bool vsync_ = true;
    bool should_close_ = false;
    int fb_width_ = 0, fb_height_ = 0;
    void moveFrom(Window&& o);
};
