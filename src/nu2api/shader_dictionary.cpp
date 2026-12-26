// nu2api/shader_dictionary.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "gamelib/util/CRC16.h"
#include "nu2api/nucore/nustring.h"
#include <stdio.h>
#include <new>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x0066f110
extern "C" i32 fun_00746520(u32 flags) {
    return (flags >> 5) & 1;
}

// FUNCTION: LEGOINDY 0x0066f120
extern "C" bool fun_00746530(u32 flags) {
    return (flags & 0x4020) == 0x4020;
}

// FUNCTION: LEGOINDY 0x0066f140
extern "C" i32 fun_00746550(u32 flags) {
    return (flags >> 13) & 1;
}

// FUNCTION: LEGOINDY 0x0066f150
extern "C" i32 fun_00746560(u32 flags) {
    return (flags >> 12) & 1;
}

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

// FUNCTION: LEGOINDY 0x0066fc40
bool ShaderCompilerDictionary::EvaluateCondition(ShaderConditionNode *node, i32 *result) {
    for (;;) {
        if (strcmp(node->token, "defined") == 0) {
            *result = FindDefinition(node->left->left->token) != NULL;
            return true;
        }
        if (strcmp(node->token, "\x80") != 0) {
            break;
        }
        node = node->left;
    }
    const char *token = node->token;
    if (strcmp(token, "!") == 0) {
        if (!EvaluateCondition(node->left, result)) {
            return false;
        }
        *result = *result == 0;
        return true;
    }
    i32 left;
    i32 right;
    if (strcmp(token, "&&") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left != 0 && right != 0;
        return true;
    }
    if (strcmp(token, "||") == 0) {
        if (EvaluateCondition(node->left, &left) && left != 0) {
            *result = left;
            return true;
        }
        if (!EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = right;
        return true;
    }
    if (strcmp(token, "==") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left == right;
        return true;
    }
    if (strcmp(token, "<=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left <= right;
        return true;
    }
    if (strcmp(token, ">=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left >= right;
        return true;
    }
    if (strcmp(token, "<") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left < right;
        return true;
    }
    if (strcmp(token, ">") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left > right;
        return true;
    }
    if (strcmp(token, "!=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left != right;
        return true;
    }
    ShaderMacroDefinition *definition = FindDefinition(token);
    const char *value;
    if (definition != NULL) {
        ShaderMacroDefinition *next;
        do {
            next = FindDefinition(definition->value);
            if (next != NULL) {
                definition = next;
            }
        } while (next != NULL);
        value = definition->value;
    } else {
        // This input is reloaded after the definition lookup.
        value = reinterpret_cast<const volatile ShaderConditionNode *>(node)->token;
    }
    if (value == NULL || !IsNumericToken(value)) {
        return false;
    }
    *result = NuAToI(const_cast<char *>(value));
    return true;
}

// FUNCTION: LEGOINDY 0x00670ed0
i32 ShaderCompilerDictionary::EvaluateValue(ShaderConditionNode *node) {
    i32 value;
    return EvaluateCondition(node, &value) ? value : 0;
}

// FUNCTION: LEGOINDY 0x0066f1c0
ShaderSourceNode::ShaderSourceNode(u32 input_flags, i32 input_type, i32 input_array_count, const char *input_name, i32 input_semantic,
                                   const char *input_custom_semantic, i32 input_vertex_register, i32 input_pixel_register) {
    flags = input_flags;
    type = input_type;
    array_count = input_array_count;
    name = input_name;
    semantic = input_semantic;
    custom_semantic = input_custom_semantic;
    vertex_register = input_vertex_register;
    pixel_register = input_pixel_register;
    expansion_state = 0;
}

// GLOBAL: LEGOINDY 0x0096c0b0
static const char *ShaderCompilerTypeNames[22] = {
    "undefined", "float", "float",   "float2",  "float3", "float4", "float3x3",  "float4x4",  "half",      "half",        "half2",
    "half3",     "half4", "half3x3", "half4x4", "bool",   "int",    "sampler1D", "sampler2D", "sampler3D", "samplerCUBE", "hook"};

// FUNCTION: LEGOINDY 0x0066f230
const char *ShaderSourceNode::SemanticName() {
    switch (semantic) {
        case SHADER_SEMANTIC_CUSTOM:
            return custom_semantic;
        case SHADER_SEMANTIC_DEFAULT:
            return "DEFAULT";
        case SHADER_SEMANTIC_POSITION:
            return "POSITION";
        case SHADER_SEMANTIC_POSITION1:
            return "POSITION1";
        case SHADER_SEMANTIC_VPOS:
            return "VPOS";
        case SHADER_SEMANTIC_NORMAL:
            return "NORMAL";
        case SHADER_SEMANTIC_TANGENT:
            return "TANGENT";
        case SHADER_SEMANTIC_BINORMAL:
            return "BINORMAL";
        case SHADER_SEMANTIC_TANGENT1:
            return "TANGENT1";
        case SHADER_SEMANTIC_COLORX:
            return "COLORX";
        case SHADER_SEMANTIC_COLOR0:
            return "COLOR0";
        case SHADER_SEMANTIC_COLOR1:
            return "COLOR1";
        case SHADER_SEMANTIC_FOG:
            return "FOG";
        case SHADER_SEMANTIC_TEXCOORDX:
            return "TEXCOORDX";
        case SHADER_SEMANTIC_TEXCOORD0:
            return "TEXCOORD0";
        case SHADER_SEMANTIC_TEXCOORD1:
            return "TEXCOORD1";
        case SHADER_SEMANTIC_TEXCOORD2:
            return "TEXCOORD2";
        case SHADER_SEMANTIC_TEXCOORD3:
            return "TEXCOORD3";
        case SHADER_SEMANTIC_TEXCOORD6:
            return "TEXCOORD6";
        case SHADER_SEMANTIC_TEXCOORD7:
            return "TEXCOORD7";
        case SHADER_SEMANTIC_BLENDINDICES0:
            return "BLENDINDICES0";
        case SHADER_SEMANTIC_BLENDWEIGHT0:
            return "BLENDWEIGHT0";
        case SHADER_SEMANTIC_INDEX:
            return "INDEX";
        default:
            return "INVALID";
    }
}

// GLOBAL: LEGOINDY 0x00839f90
static const i32 ShaderCompilerTypeComponents[22] = {-1, 1, 1, 2, 3, 4, 9, 16, 1, 1, 2, 3, 4, 9, 16, 1, 1, -1, -1, -1, -1, -1};

// FUNCTION: LEGOINDY 0x0066f630
const char *ShaderRegisterComponents(i32 first, i32 count) {
    switch (first) {
        case 0:
            if (count == 1) {
                return ".x";
            }
            if (count == 2) {
                return ".xy";
            }
            if (count == 3) {
                return ".xyz";
            }
            if (count == 4) {
                return ".xyzw";
            }
            return "????";
        case 1:
            if (count == 1) {
                return ".y";
            }
            if (count == 2) {
                return ".yz";
            }
            if (count == 3) {
                return ".yzw";
            }
            return "????";
        case 2:
            if (count == 1) {
                return ".z";
            }
            if (count == 2) {
                return ".zw";
            }
            return "????";
        case 3:
            if (count == 1) {
                return ".w";
            }
            return "????";
        default:
            return "??????";
    }
}

// FUNCTION: LEGOINDY 0x0066f1a0
ShaderMacroDefinition::ShaderMacroDefinition(const char *name, const char *value, u8 emit) : name(name), value(value), emit(emit) {
}

// FUNCTION: LEGOINDY 0x0066f210
i32 ShaderSourceNode::GetComponentCount() {
    return ShaderCompilerTypeComponents[type];
}

// FUNCTION: LEGOINDY 0x0066f220
const char *ShaderSourceNode::GetTypeName() {
    return ShaderCompilerTypeNames[type];
}

// FUNCTION: LEGOINDY 0x0066f350
void ShaderRegisterBlock::SetRegisterBlock(const char *block_name, i32 count) {
    PCByteCopy(name, block_name, NuStrLen(block_name) + 1);
    register_count = count;
}

// FUNCTION: LEGOINDY 0x0066f570
void ShaderCompilerDictionary::AppendConditionText(ShaderConditionNode *node, char *text) {
    if (node->left != NULL) {
        AppendConditionText(node->left, text);
    }
    strcat(text, node->token);
    if (node->right != NULL) {
        AppendConditionText(node->right, text);
    }
}

// FUNCTION: LEGOINDY 0x0066f160
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena) {
    i32 length = (i32)strlen(source);
    char *result = reinterpret_cast<char *>(arena->cursor);
    arena->cursor += length + 1;
    memcpy(result, source, length + 1);
    return result;
}
