#pragma once
#include <glad/glad.h>
#include <utility>
#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
class Shader {
public:
	Shader(const char* vertexPath, const char* fragmentPath);
	~Shader() { cleanup(); }
	// disable copying
	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;
	Shader(Shader&& other) noexcept: ID(std::exchange(other.ID,0)){}
	Shader& operator=(Shader&& other) noexcept;
	void use() {
		glUseProgram(ID);
	}
	unsigned int getID() {
		return ID;
	}
	void setVec3(const std::string& name, const glm::vec3& vec) const {
		glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, glm::value_ptr(vec));
	}
	void setInt(const std::string& name, const int value) const {
		glUniform1i(glGetUniformLocation(ID, name.c_str()),value);
	}
	void setFloat(const std::string& name, const float value) const {
		glUniform1f(glGetUniformLocation(ID, name.c_str()),value);
	}
	void setMat4(const std::string& name, const glm::mat4& mat) const {
		unsigned int modelLoc = glGetUniformLocation(ID, name.c_str());
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(mat));
	}
	void setMat3(const std::string& name, const glm::mat3& mat) const {
		unsigned int modelLoc = glGetUniformLocation(ID, name.c_str());
		glUniformMatrix3fv(modelLoc, 1, GL_FALSE, glm::value_ptr(mat));
	}
private:
	unsigned int ID;
	void cleanup() { if (ID) { glDeleteProgram(ID); ID = 0; } }
};
