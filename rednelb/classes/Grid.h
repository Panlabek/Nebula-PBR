#pragma once
#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"
class Grid {
public:
	Grid(Shader& shader,glm::vec3 baseColor):
	shader_(&shader), baseColor_(baseColor){
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);
		glGenBuffers(1, &EBO);
		glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(Quad), Quad, GL_STATIC_DRAW);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
	}
	void draw(glm::vec3 cameraPos, glm::mat4 model, glm::mat4 view, glm::mat4 projection) {
		shader_->use();
		shader_->setMat4("view", view);
		shader_->setVec3("BaseColor", baseColor_);
		shader_->setMat4("projection", projection);
		shader_->setMat4("model", model);
		shader_->setVec3("cameraPos", cameraPos);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);
	}
	~Grid() {
		glDeleteVertexArrays(1, &VAO);
		glDeleteBuffers(1, &VBO);
		glDeleteBuffers(1, &EBO);
	}
private:
	const float Quad[12] = {
		-10000.0f,0.0f,-10000.0f,
		10000.0f,0.0f, -10000.0f,
		10000.0f, 0.0f, 10000.0f,
		-10000.0f, 0.0f, 10000.0f,
	};
	unsigned int indices[6] = {
		3, 2,0,
		2,1,0
	};
	unsigned int VAO, VBO, EBO;
	glm::vec3 baseColor_;
	Shader* shader_;
};
