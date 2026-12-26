// nu2api/nucore_includes.cpp: placed by tools/new.py; file name from saga-pc.

#include "nucore/common.h"
#include <stddef.h>

// saga-pc's list node (nucore_includes.c), trimmed to what this function
// proves: the next at 0x00.
struct NULISTLNK {
    struct NULISTLNK *next; // 0x00
};

// saga-pc's list header, trimmed to what this function proves: the head at
// 0x00.
struct NULISTHDR {
    NULISTLNK *head; // 0x00
};

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOINDY 0x006ab120
NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node) {
    return node != NULL ? node->next : list->head;
}

i16 CurrentStringBank = 0;

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOINDY 0x006af650
void NuStringTableSetBank(i32 bank) {
    if ((u32)bank <= 2) {
        CurrentStringBank = (i16)bank;
    }
}
