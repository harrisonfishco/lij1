// nu2api/nucore_pc_includes.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/bgproc_pc.h"
#include "nu2api/nucore_pc_includes.h"
#include <string.h>
#include "nu2api/nucore/nucore_includes.h"
#include <stdarg.h>
#include <stdio.h>
#include "nu2api/huffdecode.h"
#include "nu2api/nudir_gen.h"
#include "nu2api/nufile_pc.h"
#include <windows.h>
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}
typedef void (*NUERRORFUNCTION)(char *, ...);

typedef void (*NUDEBUGTTYFUNCTION)(i32 channel, char *format, ...);

extern "C" {}
extern "C" {
    // Not paired with a LIJ1 address: the functions here need it.
    void NuWarningPrint(char *text) {
        PCNativeWarningPrint(&PCNativeWarningDebugState, "%s", text);
    }

    // FUNCTION: LEGOINDY 0x006b93c0
    static void NuWarningFunction(char *format, ...) {
        va_list args;
        if (!DisableDebugMsg) {
            sprintf(PCWarningOutputBuffer, "NuWarning - %s(%d) : ", nufile, nuline);
            va_start(args, format);
            vsprintf(PCWarningFormatBuffer, format, args);
            va_end(args);
            NuStrCat(PCWarningOutputBuffer, PCWarningFormatBuffer);
            NuStrCat(PCWarningOutputBuffer, "\n");
            if (nuwarning_handler != NULL) {
                nuwarning_handler(PCWarningOutputBuffer);
            }
            NuWarningPrint(PCWarningOutputBuffer);
        }
    }

    // FUNCTION: LEGOINDY 0x006b9450
    NUERRORFUNCTION NuWarningProlog(char *file, i32 line) {
        nufile = file;
        nuline = line;
        return NuWarningFunction;
    }

    // Not paired with a LIJ1 address: the functions here need it.
    static void NuDebugMsgFunction(char *format, ...) {
        char captxt[1024];
        va_list args;
        if (!DisableDebugMsg) {
            if (err_msg_filter[0] == 0 || strstr(nufile, err_msg_filter) != NULL) {
                sprintf(captxt, "NuDebugMsg - %s(%d) :", nufile, nuline);
                va_start(args, format);
                vsprintf(PCWarningFormatBuffer, format, args);
                va_end(args);
                NuStrCat(captxt, PCWarningFormatBuffer);
                NuStrCat(captxt, "\n");
                if (PCWarningHandler != NULL) {
                    PCWarningHandler(captxt);
                }
                PCNativeDebugPrint(&PCNativeWarningDebugState, "%s", captxt);
            }
        }
    }

    // Not paired with a LIJ1 address: the functions here need it.
    static void NuDebugMsgFunctionTTY(i32 channel, char *format, ...) {
    }

    // FUNCTION: LEGOINDY 0x006b95b0
    NUDEBUGMSGFUNCTION NuDebugMsgProlog(char *file, i32 line) {
        nufile = file;
        nuline = line;
        return NuDebugMsgFunction;
    }

    // FUNCTION: LEGOINDY 0x006b95d0
    NUDEBUGTTYFUNCTION NuDebugMsgPrologTTY(char *file, i32 line) {
        nufile = file;
        nuline = line;
        return NuDebugMsgFunctionTTY;
    }

    // GLOBAL: LEGOINDY 0x00b03bb0
    NULSTHDR *bgproc_procinfo_pool = 0;
    // GLOBAL: LEGOINDY 0x00b05808
    static volatile BGPROCINFO *bgproc_active = 0;

    // FUNCTION: LEGOINDY 0x006b9630
    BGPROCINFO *bgGetProcActive(void) {
        if (bgproc_active != NULL) {
            return (BGPROCINFO *)bgproc_active;
        }
        return (BGPROCINFO *)NuLstGetNext(bgproc_procinfo_pool, NULL);
    }

    // FUNCTION: LEGOINDY 0x006b9a30
    void bgProcCancelPending(void) {
        BGPROCINFO *info = (BGPROCINFO *)NuLstGetNext(bgproc_procinfo_pool, (NULNKHDR *)bgproc_active);
        do {
            BGPROCINFO *next;
            bgprocdofn *ack_fn;
            if (info == NULL) {
                break;
            }
            next = (BGPROCINFO *)NuLstGetNext(bgproc_procinfo_pool, (NULNKHDR *)info);
            info->work_finished = 1;
            ack_fn = info->ack_fn;
            if (ack_fn != NULL) {
                ack_fn(info);
            }
            NuLstFree((NULNKHDR *)info);
            info = next;
        } while (info != NULL);
        if (bgproc_active != NULL) {
            bgproc_active->work_finished = 1;
        }
    }

    // FUNCTION: LEGOINDY 0x006b9ab0
    void bgprocFreeze(void) {
        bgproc_freeze = 1;
        ResetEvent(bgproc_resume_event);
        SetEvent(bgproc_work_event);
    }

    // FUNCTION: LEGOINDY 0x006b9ae0
    void bgprocUnFreeze(void) {
        bgproc_freeze = 0;
        SetEvent(bgproc_resume_event);
    }

    // FUNCTION: LEGOINDY 0x006b9b00
    i32 bgprocIsFrozen(void) {
        return bgproc_frozen != 0;
    }

    // FUNCTION: LEGOINDY 0x006b9b10
    i32 bgprocIsFreezing(void) {
        return bgproc_frozen != 0 || bgproc_freeze != 0;
    }

    // FUNCTION: LEGOINDY 0x006b9b30
    i32 bgProcIsBgThread(void) {
        i32 result = 0;
        if (GetCurrentThreadId() == bgproc_thread_id) {
            result = 1;
        }
        return result;
    }

    // FUNCTION: LEGOINDY 0x006b9b80
    void fun_004ff0f0(void) {
    }

    // FUNCTION: LEGOINDY 0x006b9b90
    void PcInitializeStartupCriticalSection(void) {
        if (PcStartupCriticalSectionInitialized == 0) {
            InitializeCriticalSection(&PcStartupCriticalSection);
            PcStartupCriticalSectionInitialized = 1;
        }
    }

    // FUNCTION: LEGOINDY 0x006b9bb0
    i32 NuFileExists(char *filepath) {
        return NuFileExistQuiet(filepath);
    }

    // FUNCTION: LEGOINDY 0x006b9bc0
    i32 DEV_FormatName(NUFILE_DEVICE *device, char *formatted_name, char *path, i32 buf_size) {
        char buffer[512];
        i32 device_name_len;
        char *subpath;

        device_name_len = NuStrLen(device->name);

        /* PC accepts an already-qualified path unchanged. */
        if (NuStrStr(path, ":") != NULL) {
            NuStrCpy(buffer, path);
        } else if (NuStrNICmp(path, device->name, device_name_len) == 0) {
            subpath = path + NuStrLen(device->name);
            if (*subpath == '\\' || *subpath == '/') {
                NuStrCpy(buffer, path);
            } else {
                NuStrCpy(buffer, device->root);
                NuStrCat(buffer, device->cur_dir);
                NuStrCat(buffer, subpath);
            }
        } else {
            NuStrCpy(buffer, device->root);
            NuStrCat(buffer, device->cur_dir);
            NuStrCat(buffer, path);
        }

        NuFileUpCase(device, buffer + NuStrLen(device->root));
        NuFileReldirFix(device, buffer);

        if (NuStrLen(buffer) < buf_size) {
            NuStrCpy(formatted_name, buffer);
            return 1;
        }

        return 0;
    }

    // FUNCTION: LEGOINDY 0x006b9d10
    i32 DEVHOST_InterrogateAlt(NUFILE_DEVICE *device) {
        device->status = 1;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x006b9d20
    i32 DEVHOST_Interrogate(NUFILE_DEVICE *device) {
        device->status = 1;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x006b9d30
    i32 DEVHOST_InterrogateAlt2(NUFILE_DEVICE *device) {
        device->status = 1;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x006b9d40
    void fun_004ff2b0(void) {
    }

    // FUNCTION: LEGOINDY 0x006b9d50
    i32 fun_004ff2c0(void) {
        return 0;
    }

    // GLOBAL: LEGOINDY 0x00970bd0
    HANDLE pc_file_handles[32] = {
        INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
        INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
        INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
        INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
        INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
        INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    };

    /* Original bugs: scans 64 entries of the 32-entry table, and NuPSFileOpen then stores
       into entry -1 when none is free. */
    // FUNCTION: LEGOINDY 0x006b9d60
    i32 NuPSFileFindFreeHandle(void) {
        i32 index;
        for (index = 0; index < 64; index++) {
            if (pc_file_handles[index] == INVALID_HANDLE_VALUE) {
                return index;
            }
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x006b9d80
    i32 NuPSFileClose(i32 index) {
        BOOL closed = CloseHandle(pc_file_handles[index]);
        pc_file_handles[index] = INVALID_HANDLE_VALUE;
        return closed == FALSE;
    }

    // FUNCTION: LEGOINDY 0x006b9db0
    i32 NuPSFileRead(i32 index, void *destination, i32 size) {
        DWORD count = 0;
        ReadFile(pc_file_handles[index], destination, size, &count, NULL);
        return count;
    }

    // FUNCTION: LEGOINDY 0x006b9df0
    i32 NuPSFileWrite(i32 index, const void *source, i32 size) {
        DWORD count = 0;
        if (WriteFile(pc_file_handles[index], source, size, &count, NULL)) {
            return count;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x006b9e30
    i64 NuPSFileLSeek(i32 index, i64 offset, i32 origin) {
        DWORD method;
        LARGE_INTEGER distance;
        LARGE_INTEGER position;

        switch (origin) {
            case 0:
                method = FILE_BEGIN;
                break;
            case 1:
                method = FILE_CURRENT;
                break;
            default:
                method = FILE_END;
                break;
        }

        distance.QuadPart = offset;
        position.QuadPart = 0;
        if (SetFilePointerEx(pc_file_handles[index], distance, &position, method)) {
            return position.QuadPart;
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x006b9ea0
    void NuPSFileInitDevices(i32 device_id, i32 reboot_iop, i32 eject) {
    }

    // GLOBAL: LEGOINDY 0x00b03a20
    char dat_0091f0c8[256] = {0};

    // FUNCTION: LEGOINDY 0x006b9eb0
    void NuFileSetAppDirectory(const char *path) {
        strcpy(dat_0091f0c8, path);
    }

    // FUNCTION: LEGOINDY 0x006b9ed0
    void NuFileGetAppDirectory(char *path) {
        strcpy(path, dat_0091f0c8);
    }

    // FUNCTION: LEGOINDY 0x006b9ef0
    i32 FileHostMovePath(char *destination, char *source) {
        char formatted_destination[256];
        char formatted_source[256];
        FileDeviceFormatDefaultName(formatted_source, source, 256);
        FileDeviceFormatDefaultName(formatted_destination, destination, 256);
        DeleteFileA(formatted_destination);
        return MoveFileA(formatted_source, formatted_destination);
    }

    // FUNCTION: LEGOINDY 0x006ba360
    i32 SaveCreateDirectory(char *path) {
        SECURITY_ATTRIBUTES security;
        security.bInheritHandle = 1;
        security.nLength = sizeof(security);
        security.lpSecurityDescriptor = NULL;
        return CreateDirectoryA(path, &security);
    }

    // FUNCTION: LEGOINDY 0x006ba390
    i32 fun_004ff960(void) {
        return 0;
    }

    // FUNCTION: LEGOINDY 0x006ba3a0
    i32 NuFileGetInfo(char *path, AI_EDITOR_FILE_INFO *info) {
        WIN32_FILE_ATTRIBUTE_DATA attributes;
        SYSTEMTIME time;
        u32 flags;

        GetFileAttributesExA(path, GetFileExInfoStandard, &attributes);
        flags = (attributes.dwFileAttributes & FILE_ATTRIBUTE_ENCRYPTED) | 0x400;
        flags >>= 9;
        flags |= attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
        flags >>= 1;
        flags |= ~(attributes.dwFileAttributes << 1) & 2;
        info->flags = flags;
        info->name[0] = 0;
        info->size = attributes.nFileSizeLow;
        FileTimeToSystemTime(&attributes.ftCreationTime, &time);
        info->created_year = (i16)time.wYear;
        info->created_month = (i8)time.wMonth;
        info->created_day = (i8)time.wDay;
        info->created_hour = (i8)time.wHour;
        info->created_minute = (i8)time.wMinute;
        info->created_second = (i8)time.wSecond;
        FileTimeToSystemTime(&attributes.ftLastWriteTime, &time);
        info->year = (i16)time.wYear;
        info->month = (i8)time.wMonth;
        info->day = (i8)time.wDay;
        info->hour = (i8)time.wHour;
        info->minute = (i8)time.wMinute;
        info->second = (i8)time.wSecond;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x006ba480
    i32 FileHostDeletePath(const char *path) {
        return DeleteFileA(path);
    }

    // GLOBAL: LEGOINDY 0x00b03900
    CRITICAL_SECTION PCThreadCriticalSections[12] = {0};

    // FUNCTION: LEGOINDY 0x006ba4e0
    void PCThreadCriticalSectionDeleteNoOp(i32 index) {
    }

    // FUNCTION: LEGOINDY 0x006ba4f0
    void NuThreadCriticalSectionBegin(i32 section_index) {
        if (section_index >= 1 && section_index <= 12) {
            EnterCriticalSection(&PCThreadCriticalSections[section_index - 1]);
        }
    }

    // FUNCTION: LEGOINDY 0x006ba510
    void NuThreadCriticalSectionEnd(i32 section_index) {
        if (section_index >= 1 && section_index <= 12) {
            LeaveCriticalSection(&PCThreadCriticalSections[section_index - 1]);
        }
    }

    // GLOBAL: LEGOINDY 0x00b053e0
    i64 NuTime_TickBase = 0;

    // FUNCTION: LEGOINDY 0x006ba6c0
    void NuTimeGetTicksPS(u32 *low, i32 *high) {
        LARGE_INTEGER counter;
        QueryPerformanceCounter(&counter);
        if (counter.QuadPart > NuTime_TickBase) {
            counter.QuadPart -= NuTime_TickBase;
        } else {
            counter.QuadPart += 0x7fffffffffffffffLL - NuTime_TickBase;
        }
        *low = (u32)counter.QuadPart;
        *high = (i32)(counter.QuadPart >> 32);
    }

    // GLOBAL: LEGOINDY 0x00b038f8
    i64 NuTime_PerformanceFrequency = 0;

    // FUNCTION: LEGOINDY 0x006ba730
    void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high) {
        *low = (u32)NuTime_PerformanceFrequency;
        *high = (u32)(NuTime_PerformanceFrequency >> 32);
    }

    // FUNCTION: LEGOINDY 0x006ba750
    void PcInitializePerformanceTiming(void) {
        DWORD_PTR process_mask = 1;
        DWORD_PTR system_mask = 1;
        if (!GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask)) {
            process_mask = 1;
        }
        SetProcessAffinityMask(GetCurrentProcess(), 1);
        QueryPerformanceCounter((LARGE_INTEGER *)&NuTime_TickBase);
        QueryPerformanceFrequency((LARGE_INTEGER *)&NuTime_PerformanceFrequency);
        SetProcessAffinityMask(GetCurrentProcess(), process_mask);
    }
}
