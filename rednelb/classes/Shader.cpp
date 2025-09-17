#include "Shader.h"
Shader& Shader::operator=(Shader&& other) noexcept {
	if (this != &other) {
		cleanup();
		ID = std::exchange(other.ID, 0);
	}
	return *this;
}
static std::string loadTextFile(const char* path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error(std::string("Failed to open: ") + path);

    std::stringstream buf;
    buf << file.rdbuf();
    std::string s = buf.str();

    if (s.size() >= 3 &&
        (unsigned char)s[0] == 0xEF &&
        (unsigned char)s[1] == 0xBB &&
        (unsigned char)s[2] == 0xBF) {
        s.erase(0, 3);
    }
    return s;
}
Shader::Shader(const char* vertexPath, const char* fragmentPath) {
    ID = 0;
    std::string vsrc = loadTextFile(vertexPath);
    std::string fsrc = loadTextFile(fragmentPath);
    const char* vcode = vsrc.c_str();
    const char* fcode = fsrc.c_str();
    auto compile = [](GLenum type, const char* src, const char* name) -> GLuint {
        GLuint sh = glCreateShader(type);
        glShaderSource(sh, 1, &src, nullptr);
        glCompileShader(sh);

        GLint ok = GL_FALSE;
        glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            GLint len = 0;
            glGetShaderiv(sh, GL_INFO_LOG_LENGTH, &len);
            std::string log(len ? len : 1, '\0');
            glGetShaderInfoLog(sh, len, nullptr, log.data());
            std::cerr << "ERROR::SHADER::" << name << "::COMPILATION_FAILED\n" << log << "\n";
        }
        return sh;
        };

    GLuint vs = compile(GL_VERTEX_SHADER, vcode, "VERTEX");
    GLuint fs = compile(GL_FRAGMENT_SHADER, fcode, "FRAGMENT");

    ID = glCreateProgram();
    glAttachShader(ID, vs);
    glAttachShader(ID, fs);
    glLinkProgram(ID);

    GLint linked = GL_FALSE;
    glGetProgramiv(ID, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint len = 0;
        glGetProgramiv(ID, GL_INFO_LOG_LENGTH, &len);
        std::string log(len ? len : 1, '\0');
        glGetProgramInfoLog(ID, len, nullptr, log.data());
        std::cerr << "ERROR::SHADER::PROGRAM::LINK_FAILED\n" << log << "\n";
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
}
