#pragma once
#include "../stb_image.h"
#include <glad/glad.h>

class Texture
{
public:
	Texture()
	{
		ID_ = 0;
		glGenTextures(1, &ID_);
	}
	~Texture()
	{
		ID_ = 0;
		glDeleteTextures(1, &ID_);
	}
	void loadTexture(char const* path);
	unsigned int getID() const { return ID_; }
private:
	unsigned int ID_;
};
