#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Util.h"
#include <glad/glad.h>
class Mesh
{
public:
	void upload(const MeshData&);
	void draw()const;
	void draw(GLenum)const;
	Mesh()=default;
	~Mesh();
	Mesh(Mesh&&)noexcept = default;
	Mesh& operator=(Mesh&&) noexcept = default;
	Mesh(const Mesh&) = delete;
	Mesh& operator=(const Mesh&) = delete;
private:
	unsigned int VAO = 0, VBO = 0, EBO = 0;
	unsigned int indexCount = 0;
};
