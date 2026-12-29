// nu2api/nucore_pc_includes.cpp: ported from saga-pc (tools/mapping/port.py).
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "nu2api/huffdecode.h"
#include <windows.h>
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef void (*NUERRORFUNCTION)(char *, ...);

typedef void (*NUDEBUGTTYFUNCTION)(i32 channel, char *format, ...);

extern "C" {
    void NuErrorPrint(char *text) {
        PCNativeErrorPrint(&PCNativeWarningDebugState, "%s", text);
    }

    void NuErrorFunction(char *format, ...) {
        va_list args;
        sprintf(captxt, "NuError - %s(%d) : ", nufile, nuline);
        va_start(args, format);
        vsprintf(PCWarningFormatBuffer, format, args);
        va_end(args);
        NuStrCat(captxt, PCWarningFormatBuffer);
        NuStrCat(captxt, "\n");
        if (nuerror_handler != NULL) {
            nuerror_handler(captxt);
        }
        NuErrorPrint(captxt);
    }

    typedef void (*NuErrorFunctionPtr)(char *, ...);

    // from lb1 nu2api/nucore/nuerror.cpp
    NuErrorFunctionPtr NuErrorProlog(char *file, i32 line) {
        nufile = file;
        nuline = line;
        return NuErrorFunction;
    }

    void NuSevereWarningFunction(char *format, ...);

    // from lb1 nu2api/nucore/nuerror.cpp
    NuErrorFunctionPtr NuSevereWarningProlog(char *file, i32 line) {
        nufile = file;
        nuline = line;
        return NuSevereWarningFunction;
    }
}
