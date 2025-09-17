module;
#include "Util.h"
#include <vector>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
export module MeshGen;
export MeshData genCube() {
	const float hx = 1.0f * 0.5f;
	const float hy = 1.0f * 0.5f;
	const float hz = 1.0f * 0.5f;
	std::vector<Vertex> vertices = {
		// back face
		Vertex(glm::vec3(hx, -hy, -hz), {0,0,-1}, {0,0},{0,0,0}, 0),
		Vertex(glm::vec3(-hx, -hy, -hz), {0,0,-1}, {1,0},{0,0,0},0),
		Vertex(glm::vec3(-hx,  hy, -hz), {0,0,-1}, {1,1},{0,0,0},0),
		Vertex(glm::vec3(hx, hy, -hz), {0,0,-1},{0,1}, {0,0,0}, 0),

		// front face
		Vertex(glm::vec3(-hx, -hy,  hz), {0,0,1},{0,0}, {0,0,0}, 0),
		Vertex(glm::vec3(hx, -hy,  hz),{0,0,1},{1,0}, {0,0,0}, 0),
		Vertex(glm::vec3(hx,  hy,  hz),{0,0,1}, {1,1}, {0,0,0}, 0),
		Vertex(glm::vec3(-hx, hy,  hz), {0,0,1},{0,1},{0,0,0},0),

		// left face
		Vertex(glm::vec3(-hx,  -hy,  -hz), {-1,0,0}, {0,0}, {0,0,0}, 0),
		Vertex(glm::vec3(-hx,  -hy, hz), {-1,0,0}, {1,0}, {0,0,0}, 0),
		Vertex(glm::vec3(-hx, hy, hz), {-1,0,0}, {1,1}, {0,0,0}, 0),
		Vertex(glm::vec3(-hx,  hy,  -hz),{-1,0,0},{0,1}, {0,0,0}, 0),

		// right face
		Vertex(glm::vec3(hx,  -hy,  hz), {1,0,0},{0,0}, {0,0,0},0),
		Vertex(glm::vec3(hx,  -hy, -hz),{1,0,0},{1,0}, {0,0,0},0),
		Vertex(glm::vec3(hx, hy, -hz), {1,0,0}, {1,1},{0,0,0},0),
		Vertex(glm::vec3(hx,  hy,  hz), {1,0,0},{0,1}, {0,0,0}, 0),

		// bottom face
		Vertex(glm::vec3(-hx, -hy, -hz), {0,-1,0},{0,0}, {0,0,0},0),
		Vertex(glm::vec3(hx, -hy, -hz), {0,-1,0},{1,0}, {0,0,0},0),
		Vertex(glm::vec3(hx, -hy,  hz), {0,-1,0}, {1,1}, {0,0,0},0),
		Vertex(glm::vec3(-hx, -hy, hz), {0,-1,0},{0,1},{0,0,0},0),

		// top face
		Vertex(glm::vec3(-hx,  hy, -hz), {0,1,0},{0,1}, {0,0,0},0),
		Vertex(glm::vec3(hx,  hy, -hz), {0,1,0}, {1,1}, {0,0,0},0),
		Vertex(glm::vec3(hx,  hy,  hz), {0,1,0}, {1,0}, {0,0,0},0),
		Vertex(glm::vec3(-hx,  hy,  hz), {0,1,0}, {0,0}, {0,0,0},0),
	};
	std::vector<unsigned int> indices = {
		// back face
		0, 1, 2,
		0, 2, 3,

		// front face
		4, 5, 6,
		4, 6, 7,

		// left face
		8, 9, 10,
		8, 10, 11,

		// right face
		12, 13, 14,
		12, 14, 15,

		// bottom face
		16, 17, 18,
		16, 18, 19,

		// top face
		20, 21, 22,
		20, 22, 23
	};
	MeshData out;
	out.vertices = vertices;
	out.indices = indices;
	return out;
}
export MeshData genQuad()
{
	std::vector<Vertex> vertices = {
		Vertex(glm::vec3(-1,-1,0),glm::vec3(1,0,0), glm::vec2(0,0), glm::vec3(0), 0),
		Vertex(glm::vec3(1,-1,0),glm::vec3(1,0,0), glm::vec2(1,0), glm::vec3(0), 0),
		Vertex(glm::vec3(1,1,0),glm::vec3(1,0,0), glm::vec2(1,1), glm::vec3(0), 0),
		Vertex(glm::vec3(-1,1,0),glm::vec3(1,0,0), glm::vec2(0,1), glm::vec3(0), 0),
	};
	std::vector<unsigned int> indices = {
		0,1,2,
		0,2,3
	};
	MeshData out;
	out.vertices = vertices;
	out.indices = indices;
	return out;
}
void calculateTangent(Vertex v0, Vertex v1, Vertex v2)
{
	// we calculate tangent vector using "triangles" method
	glm::vec3 e1 = v1.pos - v0.pos;
	glm::vec3 e2 = v2.pos - v0.pos;
	glm::vec2 duv1 = v1.uv - v0.uv;
	glm::vec2 duv2 = v2.uv - v0.uv;
	float denominator = duv1.x * duv2.y - duv1.y * duv2.x;
	float determinant = 1.0f / denominator;
	glm::vec3 T = (e1 * duv2.y - e2 * duv1.y) * determinant;
	glm::vec3 B = (e2 * duv1.x - e1 * duv2.x) * determinant;
	v0.tan += T; v1.tan += T; v2.tan += T;
	// we store orientation of the system for mirrored uv case
	float w = glm::dot(glm::cross(v0.nrm, T), B) < 0.0f ? -1.0f : 1.0f;
	v0.orientation += w; v1.orientation += w; v2.orientation += w;

}
void finalizeTangent(Vertex v)
{
	glm::vec3 T = v.tan;
	// we project T onto N so they are orthogonal, given that we have "average" tanget for vertex that may not be always the case
	T = glm::normalize(T - v.nrm * glm::dot(v.nrm, T));
	float orient = (v.orientation >= 0) ? 1.0f : -1.0f;
	v.tan = T;
	v.orientation = orient;
}

export MeshData uvSphere(int rings, int segments, float radius)
{
	MeshData out;
	rings = rings < 2 ? 2 : rings;
	segments = segments < 3 ? 3 : segments;
	// we add 1 to index so we can wrap around
	const int vRows = rings + 1;
	const int vCols = segments + 1;
	out.vertices.resize(vRows * vCols);
	auto vidx = [vCols](int i, int j) {return i * vCols + j; };

	// generate sphere mesh from sphere parametrization
	for (int i = 0; i <= rings; ++i)
	{
		// [0,pi] (theta in sphere parametrization)
		float v = float(i) / float(rings);
		float theta = glm::pi<float>() * v;
		float sinT = std::sin(theta);
		float cosT = std::cos(theta);
		for (int j = 0; j <= segments; ++j)
		{
			// [0,2pi] (phi in sphere param)
			float u = float(j) / float(segments);
			float phi = glm::two_pi<float>() * u;
			float sinP = std::sin(phi);
			float cosP = std::cos(phi);
			glm::vec3 n(sinT * cosP, cosT, sinT * sinP);
			glm::vec3 p = radius * n;
			Vertex vert{};
			vert.pos = p;
			vert.nrm = glm::normalize(n);
			vert.uv = glm::vec2(u, v);
			vert.tan = glm::vec3(0.0f);
			vert.orientation = 0.0f;
			out.vertices[vidx(i, j)] = vert;
		}
	}
	// generate indices for EBO
	out.indices.reserve(rings * segments * 6);
	for (int i = 0; i < rings; ++i)
	{
		for (int j = 0; j < segments; ++j)
		{
			uint32_t a = vidx(i, j);
			uint32_t b = vidx(i+1, j);
			uint32_t c = vidx(i+1, j+1);
			uint32_t d = vidx(i, j+1);
			out.indices.push_back(a); out.indices.push_back(b); out.indices.push_back(c);
			out.indices.push_back(a); out.indices.push_back(c); out.indices.push_back(d);
		}
	}
	// get tangents
	for (size_t k = 0; k < out.indices.size(); k+=3)
	{
		Vertex v0 = out.vertices[out.indices[k + 0]];
		Vertex v1 = out.vertices[out.indices[k + 1]];
		Vertex v2 = out.vertices[out.indices[k + 2]];
		calculateTangent(v0, v1, v2);
	}
	for (auto& v: out.vertices)
	{
		finalizeTangent(v);
	}
	return out;
}
 export MeshData genGizmo(float L)
{
	std::vector<Vertex> AXIS_VERT = {
		Vertex(glm::vec3(0,0,0), glm::vec3(1,0,0), glm::vec2(0), glm::vec3(0), 0),
		Vertex(glm::vec3(L,0,0), glm::vec3(1,0,0), glm::vec2(0), glm::vec3(0), 0),

		Vertex(glm::vec3(0,0,0), glm::vec3(0,1,0), glm::vec2(0), glm::vec3(0), 0),
		Vertex(glm::vec3(0,L,0), glm::vec3(0,1,0), glm::vec2(0), glm::vec3(0), 0),

		Vertex(glm::vec3(0,0,0), glm::vec3(0,0,1), glm::vec2(0), glm::vec3(0), 0),
		Vertex(glm::vec3(0,0,L), glm::vec3(0,0,1), glm::vec2(0), glm::vec3(0), 0),
	};
	std::vector<uint32_t> indices = {
		0,1,
		2,3,
		4,5,
	};
	MeshData out;
	out.vertices = AXIS_VERT;
	out.indices = indices;
	return out;
}
