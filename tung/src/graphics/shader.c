#include "tung/graphics/shader.h"
#include <glad/glad.h>
#include "log.h"

#define SHADER_LOG_SIZE 512

string tung_ShaderBasicVertex =
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{"
    "gl_Position = vec4(aPos, 1.0);\n"
    "}";

string tung_ShaderBasicFragment =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()"
    "{"
    "FragColor = vec4(1.0, 1.0, 0.0, 1.0);\n"
    "}";

string tung_ShaderBasicColoredVertex =
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in vec3 aColor;"
    "out vec3 color;\n"
    "void main()\n"
    "{"
    "color = aColor;\n"
    "gl_Position = vec4(aPos, 1.0);\n"
    "}";

string tung_ShaderBasicColoredFragment =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec3 color;\n"
    "void main()"
    "{"
    "FragColor = vec4(color, 1.0);\n"
    "}";

tung_Shader tung_ShaderCreate(string const vertex, string const fragment) {
    if (!vertex || !fragment) {
        LOG_ERR("failed to create shader\n");
        return (tung_Shader){0};
    };

    tung_Shader shader = {0};

    shader.vertexId = tung_ShaderCompile(vertex, TUNG_SHADER_VERTEX);
    shader.fragmentId = tung_ShaderCompile(fragment, TUNG_SHADER_FRAGMENT);

    shader.programId = glCreateProgram();
    glAttachShader(shader.programId, shader.vertexId);
    glAttachShader(shader.programId, shader.fragmentId);
    glLinkProgram(shader.programId);

    i32 success;
    i8  infoLog[SHADER_LOG_SIZE];
    glGetProgramiv(shader.programId, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(shader.programId, SHADER_LOG_SIZE, NULL, infoLog);
        LOG_ERR("failed to link shader program log: %s", infoLog);

        shader.success = TUNG_SHADER_FAIL;
        return shader;
    }
    shader.success = TUNG_SHADER_SUCCESS;

    LOG_INFO("success shader program linking");
    LOG_INFO("created shader id: %i", shader.programId);

    return shader;
}

void tung_ShaderDestroy(tung_Shader* shader) {
    if (!shader) return;

    glDeleteShader(shader->vertexId);
    glDeleteShader(shader->fragmentId);
    glDeleteProgram(shader->programId);

    LOG_INFO("destroyed shader id: %i", shader->programId);
}

void tung_ShaderUse(tung_Shader* shader) {
    if (!shader) return;

    glUseProgram(shader->programId);
}
static GLuint tung_ShaderCompile(string const    source,
                                 tung_ShaderType shaderType) {
    GLenum glShaderType = GL_NONE;
    string shaderName;

    switch (shaderType) {
        case TUNG_SHADER_FRAGMENT:
            glShaderType = GL_FRAGMENT_SHADER;
            shaderName = "fragment";
            break;
        case TUNG_SHADER_VERTEX:
            glShaderType = GL_VERTEX_SHADER;
            shaderName = "vertex";
            break;
        default:
            LOG_ERR("unknown shader type: %i", shaderType);
            return GL_NONE;
    }

    GLuint shaderId = glCreateShader(glShaderType);
    glShaderSource(shaderId, 1, &source, NULL);
    glCompileShader(shaderId);

    // shader.fragmentId = glCreateShader(GL_FRAGMENT_SHADER);
    // glShaderSource(shader.fragmentId, 1, &fragment, NULL);
    // glCompileShader(shader.fragmentId);

    i32 success;
    i8  infoLog[SHADER_LOG_SIZE];
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shaderId, SHADER_LOG_SIZE, NULL, infoLog);
        LOG_ERR("failed %s shader compilation log: %s", shaderName, infoLog);
        return GL_NONE;
    }
    LOG_INFO("success %s shader compilation", shaderName);

    return shaderId;
}
