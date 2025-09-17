#pragma once
#include <glad/glad.h>
#include <functional>

class SceneViewport {
public:
	void create(int w, int h, bool hdr);
	void destroy();
	void resize(int w, int h);
	void bind();
	void unbind();
	GLuint colorTex() const { return color_; }
	int width() const { return w_; }
	int height() const { return h_; }
private:
	GLuint fbo_ = 0, color_ = 0, depth_ = 0;
	int w_ = 0, h_ = 0;
	bool hdr_ = false;
};
