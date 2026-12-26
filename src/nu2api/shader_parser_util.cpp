// nu2api/shader_parser_util.cpp: from saga-pc's file of that name (tools/mapping/port.py).
/* The small out-of-line members of the shader lexer and parser: the slice and buffer helpers, the
 * operator precedence table, the declaration flags and semantics, and the include path. Retail keeps the
 * out-of-line copies of the parser header's inline helpers in this unit too. The file name is descriptive. */
#define SAGA_SHADER_PARSER_TYPES
#include "gamelib/util/CRC16.h"
#include "nu2api/shader_parser.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00674930
void ShaderCompilerBufferAllocator::AppendSlice(const ShaderLexicalSlice &slice) {
    AppendBytes(slice.begin, slice.length);
}

// FUNCTION: LEGOINDY 0x00674970
extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
    return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) | (pixel ? 0x1000u : 0u) | 0x20u;
}

// FUNCTION: LEGOINDY 0x00674a10
bool ShaderLexicalSlice::NotEquals(const char *text) {
    return !Equals(text);
}

// FUNCTION: LEGOINDY 0x00674c00
void ShaderCompilerParser::SetIncludeDirectories(const char *paths) {
    strcpy(include_directories, paths);
}

// FUNCTION: LEGOINDY 0x00674ce0
i32 ShaderConditionPrecedence(const char *token) {
    if (strcmp(token, "&&") == 0) {
        return 1;
    }
    if (strcmp(token, "||") == 0) {
        return 1;
    }
    if (strcmp(token, "==") == 0) {
        return 2;
    }
    if (strcmp(token, "<=") == 0) {
        return 2;
    }
    if (strcmp(token, ">=") == 0) {
        return 2;
    }
    if (strcmp(token, "<") == 0) {
        return 2;
    }
    if (strcmp(token, ">") == 0) {
        return 2;
    }
    if (strcmp(token, "!=") == 0) {
        return 2;
    }
    if (strcmp(token, "!") == 0) {
        return 3;
    }
    if (strcmp(token, "defined") == 0) {
        return 4;
    }
    if (strcmp(token, "\x80") == 0) {
        return 10;
    }
    return 1000;
}

// FUNCTION: LEGOINDY 0x00674de0
extern "C" i32 ShaderDeclarationSemantic(ShaderLexicalSlice *slice) {
    if (slice->Equals("default")) {
        return SHADER_SEMANTIC_DEFAULT;
    }
    if (slice->Equals("strict")) {
        return SHADER_SEMANTIC_TEXCOORDX;
    }
    if (slice->Equals("semantic_default")) {
        return SHADER_SEMANTIC_DEFAULT;
    }
    if (slice->Equals("semantic_position")) {
        return SHADER_SEMANTIC_POSITION;
    }
    if (slice->Equals("semantic_position1")) {
        return SHADER_SEMANTIC_POSITION1;
    }
    if (slice->Equals("semantic_vpos")) {
        return SHADER_SEMANTIC_VPOS;
    }
    if (slice->Equals("semantic_normal")) {
        return SHADER_SEMANTIC_NORMAL;
    }
    if (slice->Equals("semantic_tangent")) {
        return SHADER_SEMANTIC_TANGENT;
    }
    if (slice->Equals("semantic_binormal")) {
        return SHADER_SEMANTIC_BINORMAL;
    }
    if (slice->Equals("semantic_bitangent")) {
        return SHADER_SEMANTIC_BINORMAL;
    }
    if (slice->Equals("semantic_tangent1")) {
        return SHADER_SEMANTIC_TANGENT1;
    }
    if (slice->Equals("semantic_colorx")) {
        return SHADER_SEMANTIC_COLORX;
    }
    if (slice->Equals("semantic_color0")) {
        return SHADER_SEMANTIC_COLOR0;
    }
    if (slice->Equals("semantic_color1")) {
        return SHADER_SEMANTIC_COLOR1;
    }
    if (slice->Equals("semantic_fog")) {
        return SHADER_SEMANTIC_FOG;
    }
    if (slice->Equals("semantic_texcoordx")) {
        return SHADER_SEMANTIC_TEXCOORDX;
    }
    if (slice->Equals("semantic_texcoord0")) {
        return SHADER_SEMANTIC_TEXCOORD0;
    }
    if (slice->Equals("semantic_texcoord1")) {
        return SHADER_SEMANTIC_TEXCOORD1;
    }
    if (slice->Equals("semantic_texcoord2")) {
        return SHADER_SEMANTIC_TEXCOORD2;
    }
    if (slice->Equals("semantic_texcoord3")) {
        return SHADER_SEMANTIC_TEXCOORD3;
    }
    if (slice->Equals("semantic_texcoord4")) {
        return SHADER_SEMANTIC_TEXCOORD4;
    }
    if (slice->Equals("semantic_texcoord5")) {
        return SHADER_SEMANTIC_TEXCOORD5;
    }
    if (slice->Equals("semantic_texcoord6")) {
        return SHADER_SEMANTIC_TEXCOORD6;
    }
    if (slice->Equals("semantic_texcoord7")) {
        return SHADER_SEMANTIC_TEXCOORD7;
    }
    if (slice->Equals("semantic_blendIndices0")) {
        return SHADER_SEMANTIC_BLENDINDICES0;
    }
    if (slice->Equals("semantic_blendWeight0")) {
        return SHADER_SEMANTIC_BLENDWEIGHT0;
    }
    if (slice->Equals("semantic_index")) {
        return SHADER_SEMANTIC_INDEX;
    }
    return SHADER_SEMANTIC_CUSTOM;
}
