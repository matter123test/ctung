#ifndef TUNG_SHADER_H
#define TUNG_SHADER_H

#include <glad/glad.h>
#include "tung/defines.h"

typedef enum tung_ShaderCode {
    TUNG_SHADER_FAIL,
    TUNG_SHADER_SUCCESS,
} tung_ShaderCode;

typedef struct tung_Shader {
    GLuint          programId;
    GLuint          vertexId;
    GLuint          fragmentId;
    tung_ShaderCode success;
} tung_Shader;

typedef enum tung_ShaderType {
    TUNG_SHADER_VERTEX,
    TUNG_SHADER_FRAGMENT,
} tung_ShaderType;

tung_Shader tung_ShaderCreate(string const vertex, string const fragment);
void        tung_ShaderDestroy(tung_Shader* shader);

void          tung_ShaderUse(tung_Shader* shader);
static GLuint tung_ShaderCompile(string const    source,
                                 tung_ShaderType shaderType);

extern string tung_ShaderBasicVertex;
extern string tung_ShaderBasicFragment;

extern string tung_ShaderBasicColoredVertex;
extern string tung_ShaderBasicColoredFragment;

#endif  // !TUNG_SHADER_H
