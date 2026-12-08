#ifndef SHADER_H
#define SHADER_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>


#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t ui8;
typedef uint16_t ui16;
typedef uint32_t ui32;
typedef uint64_t ui64;

typedef float f32;
typedef double f64;

using namespace std;

class Shader{
	public: 
		ui8 ID;

		Shader(const char* vertexPath, const char* fragmentPath) {}

		void use() { glUseProgram(ID); }

		void setInt(const char* name, int value){
			glUniform1i(glGetUniformLocation(ID, name), value);
		}

		void setFloat(const char* name, float value){
			glUniform1f(glGetUniformLocation(ID, name), value);
		}

		void setMat4(const char* name, const glm::mat4& mat){
			glUniformMatrix4fv(glGetUniformLocation(ID, name), 1, GL_FALSE, &mat[0][0]);
		}
};

#endif
