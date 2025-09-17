#include "SceneViewport.h"
#include <stdexcept>
#include <iostream>
#include <assert.h>

void SceneViewport::create(int w, int h, bool hdr) {
	hdr_ = hdr; w_ = w; h_ = h;
	glGenFramebuffers(1, &fbo_);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

	glGenTextures(1, &color_);
	glBindTexture(GL_TEXTURE_2D, color_);
	glTexImage2D(GL_TEXTURE_2D, 0, hdr ? GL_RGBA16F : GL_RGBA8, w, h, 0, GL_RGBA, hdr ? GL_FLOAT : GL_UNSIGNED_BYTE, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color_, 0);
	glGenRenderbuffers(1, &depth_);
	glBindRenderbuffer(GL_RENDERBUFFER, depth_);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, w, h);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, depth_);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		throw std::runtime_error("SceneViewport FBO incomplete!");
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
void SceneViewport::destroy() {
	if (fbo_) glDeleteFramebuffers(1, &fbo_);
	if (depth_) glDeleteRenderbuffers(1, &depth_);
	if (color_) glDeleteTextures(1, &color_);
	depth_ = color_ = fbo_ = 0;
}

void SceneViewport::resize(int w, int h) {
	if (w == w_ && h == h_) return;
	destroy();
	create(w, h, hdr_);
}

void SceneViewport::bind() { glBindFramebuffer(GL_FRAMEBUFFER, fbo_); }
void SceneViewport::unbind() { glBindFramebuffer(GL_FRAMEBUFFER, 0); }