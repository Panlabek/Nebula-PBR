#pragma once
#include "Texture.h"
class Material
{
public:
	Material(const char* albedo, const char* metallic, const char* normal, const char* roughness)
	{
		albedo_ = Texture();
		albedo_.loadTexture(albedo);
		metallic_ = Texture();
		metallic_.loadTexture(metallic);
		normal_ = Texture();
		normal_.loadTexture(normal);
		roughness_ = Texture();
		roughness_.loadTexture(roughness);
	}
	void apply()const
	{
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, albedo_.getID());
        glActiveTexture(GL_TEXTURE4);
        glBindTexture(GL_TEXTURE_2D, normal_.getID());
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, metallic_.getID());
        glActiveTexture(GL_TEXTURE6);
        glBindTexture(GL_TEXTURE_2D, roughness_.getID());
	}
private:
	Texture albedo_;
	Texture metallic_;
	Texture normal_;
	Texture roughness_;
};