// the # lines which wrap the code are called include gaurds
// they ensure if shader.h is included into multiple files, it is not
// read multiple times by the compiler!
#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <fstream> // file stream
#include <sstream> // use << >> operators for strings, used to read files
// into strings
#include <iostream>


// class blueprint
class Shader {
    public:
        // program ID: stores the openGL shader program ID
        // returned by glCreateProgram()
        unsigned int ID;

        // constructor reads and builds the shader
        // pass file paths, it will read these from disc
        Shader(const char* vertexPath, const char* fragmentPath) {
            // 1. Retrieve the vertex/fragment source code
            std::string vertexCode; 
            std::string fragmentCode;
            std::ifstream vShaderFile;
            std::ifstream fShaderFile;

            // tell ifstream objects they can throw exceptions
            vShaderFile.exceptions(std::ifstream::failbit | 
                std::ifstream::badbit);
            fShaderFile.exceptions(std::ifstream::failbit | 
                std::ifstream::badbit);
            try {
                // open the files
                vShaderFile.open(vertexPath);
                fShaderFile.open(fragmentPath);
                std::stringstream vShaderStream, fShaderStream;
                // read file's into streams
                vShaderStream << vShaderFile.rdbuf();
                fShaderStream << fShaderFile.rdbuf();
                // close file handlers
                vShaderFile.close();
                fShaderFile.close();
                // convert stream into string
                vertexCode = vShaderStream.str();
                fragmentCode = fShaderStream.str();
            } catch(std::ifstream::failure e) {
                std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ" 
                    << std::endl;
            }
            // store code as constant chars
            const char* vShaderCode = vertexCode.c_str();
            const char* fShaderCode = fragmentCode.c_str();

            // 2. Compile the shaders
            unsigned int vertex, fragment;
            int success;
            char infoLog[512];

            // vertex shader
            vertex = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vertex, 1, &vShaderCode, NULL);
            glCompileShader(vertex);
            // print compile errors
            glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
            if(!success) {
                glGetShaderInfoLog(vertex, 512, NULL, infoLog);
                std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
                    << infoLog << std::endl;
            }
            fragment = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragment, 1, &fShaderCode, NULL);
            glCompileShader(fragment);
            // print compile errors
            glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
            if(!success) {
                glGetShaderInfoLog(fragment, 512, NULL, infoLog);
                std::cout 
                    << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n"
                    << infoLog << std::endl;
            }

            // shader program
            ID = glCreateProgram();
            glAttachShader(ID, vertex);
            glAttachShader(ID, fragment);
            glLinkProgram(ID);
            // print linking errors
            glGetProgramiv(ID, GL_LINK_STATUS, &success);
            if(!success){
                glGetProgramInfoLog(ID, 512, NULL, infoLog);
                std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" 
                    << infoLog << std::endl;
            }

            // delete the shaders to conserve GPU space.
            glDeleteShader(vertex);
            glDeleteShader(fragment);
        };
        // use/activate the shader, shortcut for glUseProgram(ID);
        void use() {
            glUseProgram(ID);
        }
        // utility uniform functions, makes it easy to send uniform data!
        void setBool(const std::string &name, bool value) const {
            glUniform1i(glGetUniformLocation(ID, name.c_str()), 
                (int)value);
        }
        void setInt(const std::string &name, int value) const {
            glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
        }
        void setFloat(const std::string &name, float value) const {
            glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
        }
        void setVec4(const std::string &name, glm::vec4 value) const {
            glUniform4f(glGetUniformLocation(ID, name.c_str()), value.x, 
                value.y, value.z, value.w);
        }
        void setMat4(const std::string &name, const glm::mat4 &mat) const {
            glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1,
             GL_FALSE, &mat[0][0]);
        }
};

#endif