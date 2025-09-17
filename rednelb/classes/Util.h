#pragma once
#include <glm/glm.hpp>
#include <vector>
struct Vertex
{
	glm::vec3 pos;
	glm::vec3 nrm;
	glm::vec2 uv;
	glm::vec3 tan;
	float orientation;
};

struct MeshData
{
	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;
};

