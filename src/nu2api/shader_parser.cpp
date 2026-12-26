// nu2api/shader_parser.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#define SAGA_SHADER_PARSER_TYPES
#include "gamelib/util/CRC16.h"
#include "nu2api/shader_parser.h"
#include <string.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00675890
extern "C" bool ShaderConditionHigherPrecedence(const char *left, const char *right) {
    return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}

// FUNCTION: LEGOINDY 0x00675b40
extern "C" void fun_0074bef0(void) {
}

// FUNCTION: LEGOINDY 0x00675e20
void ShaderCompilerParser::BeginElse() {
    FlushText();
    tail = &branches[branch_count - 1]->if_false;
}

// FUNCTION: LEGOINDY 0x00675ee0
void ShaderCompilerParser::EndIf() {
    FlushText();
    while (branches[branch_count - 1] != scopes[scope_count - 1]) {
        --branch_count;
    }
    --branch_count;
    tail = &branches[branch_count]->next;
    --scope_count;
}

// FUNCTION: LEGOINDY 0x006778c0
void ShaderCompilerParser::ClearIncludes() {
    for (std::vector<ShaderParserInclude *>::iterator i = includes.begin(); i < includes.end(); i++) {
        delete *i;
    }
    includes.clear();
}

/* An out-of-line copy of the include-list member the parser's loops inline. */
template void std::vector<ShaderParserInclude *>::clear();

// FUNCTION: LEGOINDY 0x00675530
extern "C" void fun_0074b9f0(void) {
}

// FUNCTION: LEGOINDY 0x00675620
extern "C" void ShaderParserNuError(void) {
}

// FUNCTION: LEGOINDY 0x00675bf0
ShaderParserNode *ShaderCompilerParser::Parse(ShaderCompilerBufferAllocator *input, i32 offset, u8 emit, VirtualStackAllocator *memory) {
    arena = memory;
    emit_text = emit;
    head = NULL;
    tail = NULL;
    branch_count = 0;
    scope_count = 0;
    LoadSourceLines(input, offset);
    FlushText();
    ShaderParserNode *result = head;
    arena = NULL;
    emit_text = 0;
    return result;
}
