#include "loading1.h"

#include "funks.h"
#include "crush1.h"
#include "graphics1.h"
#include "font.h"
#include "piping.h"
#include "powerup.h"
#include "world3.h"
#include "opponent.h"
#include "flicplay.h"
#include "pratcam.h"
#include "physics.h"
#include "smash.h"
#include "errors.h"
#include "aiworld.h"
#include "phil.h"
#include "pedestrn.h"
#include "lighting.h"
#include "sound.h"
#include "packfile.h"
#include "utility.h"
#include "platform.h"
#include "globvars.h"
#include "globvrpb.h"
#ifdef CARPOCALYPSE2_MATCHING
#if defined(_MSC_VER)
#define C2_MATCHING_INLINE __inline
#else
#define C2_MATCHING_INLINE inline
#endif
#else
#define C2_MATCHING_INLINE
#endif

// GLOBAL: CARMA2_HW 0x0068b88c
int gKey_map_index;

// GLOBAL: CARMA2_HW 0x00655e30
int gDecode_thing = '@';

// GLOBAL: CARMA2_HW 0x00658610
int gAllow_open_to_fail = 1;

// GLOBAL: CARMA2_HW 0x00658614
int g_source_exists = 1;

// GLOBAL: CARMA2_HW 0x006585f0
const tU8 gLong_key[16] = {
    0x6c, 0x1b, 0x99, 0x5f, 0xb9, 0xcd, 0x5f, 0x13,
    0xcb, 0x04, 0x20, 0x0e, 0x5e, 0x1c, 0xa1, 0x0e,
};

// GLOBAL: CARMA2_HW 0x00658600
const tU8 gOther_long_key[16] = {
    0x67, 0xa8, 0xd6, 0x26, 0xb6, 0xdd, 0x45, 0x1b,
    0x32, 0x7e, 0x22, 0x13, 0x15, 0xc2, 0x94, 0x37,
};

// GLOBAL: CARMA2_HW 0x00763540
int gFunk_groove_flags[30];

#include "carpocalypse2_macros.h"

#include <ctype.h>
#include <stdarg.h>
#include "c2_string.h"

#ifdef CARPOCALYPSE2_MATCHING
#include <windows.h>
#endif

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_size_t C2_HOOK_FASTCALL PFfread(void* buf, br_size_t size, unsigned int n, void* f);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_NORETURN C2_HOOK_CDECL FatalError();
extern int C2_HOOK_FASTCALL PDFileUnlock(const char* pThe_path);
extern int C2_HOOK_FASTCALL PFfclose(FILE* pFile);
extern int C2_HOOK_FASTCALL PFfeof(FILE* pFile);
extern int C2_HOOK_FASTCALL PFfgetc(FILE* pFile);
extern char* C2_HOOK_FASTCALL PFfgets(char* buffer, br_size_t size, FILE* pFile);
extern FILE* C2_HOOK_FASTCALL PFfopen(const char* pPath, const char* mode);
extern int C2_HOOK_FASTCALL PFungetc(int ch, FILE* pFile);
extern tFrontend_spec gFrontend_QUIT;
extern char gNext_crush_actor_id[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gQuickTime_call_component_with_storage[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL DRfgetc2(FILE* pFile);
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0058ff10[];
extern char gData_00657a3c[];
extern char gFloat_00594db6[];
extern char gFloat_006586d4[];
extern char gFloat_006586f4[];
extern char gFloat_00658724[];
extern char gString_00658618[];
extern char gString_00658718[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0058ff10[];
extern char gMatchFloat_006586d4[];
extern char gMatchFloat_006586f4[];
extern char gMatchFloat_00658724[];
extern char gMatchString_00658618[];
extern char gMatchString_00658718[];
#endif
// FUNCTION: CARMA2_HW 0x0048f830
tU32 C2_HOOK_FASTCALL ReadU32(FILE* pF) {
    tU32 raw_long;

    PFfread(&raw_long, sizeof(raw_long), 1, pF);
    // FIXME: byteswap for BE (introduce LittleEndianToNative macro)
    return raw_long;
}

// FUNCTION: CARMA2_HW 0x0048f890
float C2_NAKED C2_HOOK_FASTCALL ReadF32(FILE* pF) {
#ifndef CARPOCALYPSE2_MATCHING
    float f;

    PFfread(&f, sizeof(f), 1, pF);
    // FIXME: byteswap for BE
    return f;
#else
    __asm {
            push ecx
            push ecx
            push 1
            mov edx, 4
            lea ecx, [esp + 8]
            call PFfread
            mov eax, dword ptr [esp]
            mov dword ptr [esp], eax
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            pop ecx
            ret
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0048f8b0
tS32 C2_HOOK_FASTCALL ReadS32(FILE* pF) {
    tS32 raw_long;

    PFfread(&raw_long, sizeof(raw_long), 1, pF);
    // FIXME: byteswap for BE
    return raw_long;
}

// FUNCTION: CARMA2_HW 0x0048f910
void C2_HOOK_FASTCALL WriteU32L(FILE* pF, tU32 pNumber) {
    tU32 raw_long;

    raw_long = pNumber;
    PFfwrite(&raw_long, sizeof(raw_long), 1, pF);
    // FIXME: byteswap for BE
}

// FUNCTION: CARMA2_HW 0x0048f930
void C2_HOOK_FASTCALL WriteU16L(FILE* pF, tU16 pNumber) {
    tU16 raw_short;

    raw_short = pNumber;
    PFfwrite(&raw_short, sizeof(raw_short), 1, pF);
    // FIXME: byteswap for BE
}

// FUNCTION: CARMA2_HW 0x0048f960
void C2_HOOK_FASTCALL WriteU8L(FILE* pF, tU8 pNumber) {
    tU8 raw_byte;

    raw_byte = pNumber;
    PFfwrite(&raw_byte, sizeof(raw_byte), 1, pF);
}

// FUNCTION: CARMA2_HW 0x0048fa00
tU32 C2_HOOK_FASTCALL MemReadU32(char** pPtr) {
    tU32 raw_long;

    memcpy(&raw_long, *pPtr, sizeof(raw_long));
    *pPtr += sizeof(raw_long);
    // FIXME: byteswap for BE
    return raw_long;
}

// FUNCTION: CARMA2_HW 0x0048fa10
tU16 C2_HOOK_FASTCALL MemReadU16(char** pPtr) {
    tU16 raw_short;

    memcpy(&raw_short, *pPtr, sizeof(raw_short));
    *pPtr += sizeof(raw_short);
    // FIXME: byteswap for BE
    return raw_short;
}

// FUNCTION: CARMA2_HW 0x0048fa20
tU8 C2_HOOK_FASTCALL MemReadU8(char** pPtr) {
    tU8 raw_byte;

    memcpy(&raw_byte, *pPtr, sizeof(raw_byte));
    *pPtr += sizeof(raw_byte);
    return raw_byte;
}

// FUNCTION: CARMA2_HW 0x0048fa40
tS16 C2_HOOK_FASTCALL MemReadS16(char** pPtr) {
    tS16 raw_short;

    memcpy(&raw_short, *pPtr, sizeof(raw_short));
    *pPtr += sizeof(raw_short);
    // FIXME: byteswap for BE
    return raw_short;
}

// FUNCTION: CARMA2_HW 0x0048fa50
tS8 C2_HOOK_FASTCALL MemReadS8(char** pPtr) {
    tS8 raw_byte;

    memcpy(&raw_byte, *pPtr, sizeof(raw_byte));
    *pPtr += sizeof(raw_byte);
    return raw_byte;
}

// FUNCTION: CARMA2_HW 0x0048fa60
void C2_HOOK_FASTCALL MemSkipBytes(char** pPtr, int pBytes_to_skip) {
    *pPtr += pBytes_to_skip;
}

// FUNCTION: CARMA2_HW 0x0048fa70
int C2_HOOK_FASTCALL GetALineAndInterpretCommand(FILE* pF, const char** pString_list, int pCount) {
    int i;
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < pCount; i++) {
        if (DRStricmp(str, pString_list[i]) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x0048fb00
int C2_HOOK_FASTCALL GetAnInt(FILE* pF) {
    char s[256];
    int value;
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &value);
    return value;
}

// FUNCTION: CARMA2_HW 0x004900e0
float C2_HOOK_FASTCALL GetAFloat(FILE* pF) {
    char s[256];
    char *str;
    float f;

    PossibleService();
    GetALineWithNoPossibleService(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &f);
    return f;
}

// FUNCTION: CARMA2_HW 0x0048fbd0
float C2_HOOK_FASTCALL FUN_0048fbd0(FILE* pF) {
    char s[256];
    char* str;
    float f;

    PossibleService();
    GetALineWithNoPossibleService(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &f);
    return f * 0.01f;
}

// FUNCTION: CARMA2_HW 0x0048fc20
void C2_HOOK_FASTCALL GetPairOfFloats(FILE* pF, float* pF1, float* pF2) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
}

// FUNCTION: CARMA2_HW 0x0048fc90
void C2_HOOK_FASTCALL GetThreeFloats(FILE * pF, float* pF1, float* pF2, float* pF3) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF3);
}

// FUNCTION: CARMA2_HW 0x0048fd30
void C2_HOOK_FASTCALL GetAVector3(FILE* pF, br_vector3* pV) {

    GetThreeFloats(pF, &pV->v[0], &pV->v[1], &pV->v[2]);
}

// FUNCTION: CARMA2_HW 0x0048fdc0
void C2_HOOK_FASTCALL GetPairOfInts(FILE* pF, int* pF1, int* pF2) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF2);
}

// FUNCTION: CARMA2_HW 0x0048fed0
void C2_HOOK_FASTCALL GetThreeIntsAndString(FILE* pF, int* pInt1, int* pInt2, int* pInt3, char* pStr) {
    char s[256];
    char* str;

    PossibleService();
    GetALineWithNoPossibleService(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pInt1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pInt2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pInt3);
    str = strtok(NULL, "\t ,/");
    strcpy(pStr, str);
}

// FUNCTION: CARMA2_HW 0x0048fe30
void C2_HOOK_FASTCALL GetThreeInts(FILE* pF, int* pF1, int* pF2, int* pF3) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF3);
}

// FUNCTION: CARMA2_HW 0x00490020
void C2_HOOK_FASTCALL GetFourInts(FILE* pF, int* pF1, int* pF2, int* pF3, int* pF4) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF3);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF4);
}

// FUNCTION: CARMA2_HW 0x0048fb80
br_scalar C2_HOOK_FASTCALL GetAScalar(FILE* pF) {

    return GetAFloat(pF);
}

// FUNCTION: CARMA2_HW 0x00490130
void GetPairOfScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2) {
    float f1;
    float f2;

    GetPairOfFloats(pF, &f1, &f2);
    *pS1 = f1;
    *pS2 = f2;
}

// FUNCTION: CARMA2_HW 0x004901c0
void C2_HOOK_FASTCALL GetThreeScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2, br_scalar* pS3) {
    float f1;
    float f2;
    float f3;

    GetThreeFloats(pF, &f1, &f2, &f3);
    *pS1 = f1;
    *pS2 = f2;
    *pS3 = f3;
}

// FUNCTION: CARMA2_HW 0x00490270
void C2_HOOK_FASTCALL GetFourScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2, br_scalar* pS3, br_scalar* pS4) {
    char s[256];
    char* str;
    float f1;
    float f2;
    float f3;
    float f4;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &f1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f3);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f4);
    *pS1 = f1;
    *pS2 = f2;
    *pS3 = f3;
    *pS4 = f4;
}

// FUNCTION: CARMA2_HW 0x00490460
void C2_HOOK_FASTCALL GetNScalars(FILE* pF, int n, br_scalar* pS) {
    char s[256];
    char* str;
    float f;
    int i;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < n; i++) {
        sscanf(str, "%f", &f);
        pS[i] = f;
        str = strtok(NULL, "\t ,/");
    }
}

// FUNCTION: CARMA2_HW 0x004904e0
void C2_HOOK_FASTCALL GetPairOfFloatPercents(FILE* pF, float* pF1, float* pF2) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
    *pF1 = *pF1 / 100.0f;
    *pF2 = *pF2 / 100.0f;
}

// FUNCTION: CARMA2_HW 0x00490570
void C2_HOOK_FASTCALL GetThreeFloatPercents(FILE* pF, float* pF1, float* pF2, float* pF3) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF3);
    *pF1 = *pF1 / 100.0f;
    *pF2 = *pF2 / 100.0f;
    *pF3 = *pF3 / 100.0f;
}

// FUNCTION: CARMA2_HW 0x00490630
void C2_HOOK_FASTCALL GetAString(FILE* pF, char* pString) {
    char s[256];
    char* str;

    PossibleService();
    GetALineWithNoPossibleService(pF, s);
    str = strtok(s, "\t ,/");
    strcpy(pString, str);
}

// FUNCTION: CARMA2_HW 0x00490690
void C2_HOOK_FASTCALL StripCRNL(char* line) {
    char* loc;

    loc = strchr(line, '\n');
    if (loc != NULL) {
        *loc = '\0';
    }

    loc = strchr(line, '\r');
    if (loc != NULL) {
        *loc = '\0';
    }
}

// FUNCTION: CARMA2_HW 0x004906c0
void C2_HOOK_CDECL SubsStringJob(char *pFormat, ...) {
    char *str;
    char temp[256];
    va_list ap;

    va_start(ap, pFormat);
    while ((str = strchr(pFormat, '%')) != NULL) {
        char *arg = va_arg(ap, char*);
        StripCRNL(arg);
        strcpy(temp, str + 1);
        strcpy(str, arg);
        strcat(pFormat, temp);
    }
    va_end(ap);
}

C2_MATCHING_INLINE void StripCRNLPrefix(char *line) {

    while (line[0] == ' ' || line[0] == '\t') {
        memmove(line, &line[1], strlen(line) - 1);
    }
}

C2_MATCHING_INLINE void C2_HOOK_FASTCALL DecodeLine2(char* pS) {
    int len;
    int seed;
    int i;
    unsigned char c;
    const tU8* key;

    len = strlen(pS);
    key = gLong_key;
    while (len > 0 && (pS[len - 1] == '\r' || pS[len - 1] == '\n')) {
        len--;
        pS[len] = '\0';
    }
    seed = len % 16;
    for (i = 0; i < len; i++) {
        c = pS[i];
        if (i >= 2) {
            if (pS[i - 1] == '/' && pS[i - 2] == '/') {
                key = gOther_long_key;
            }
        }
        if (c == '\t') {
            c = 0x9f;
        }

        c -= 0x20;
        c ^= key[seed];
        c &= 0x7f;
        c += 0x20;
        pS[i] = c;

        seed += 7;
        seed %= 16;

        if (c == 0x9f) {
            pS[i] = '\t';
        }
    }
}

C2_MATCHING_INLINE void C2_HOOK_FASTCALL EncodeLine2(char* pS) {
    int len;
    int seed;
    int i;
    int comment_count;
    unsigned char c;
    const tU8* key;

    len = strlen(pS);
    comment_count = 0;
    key = gLong_key;
    while (len > 0 && (pS[len - 1] == '\r' || pS[len - 1] == '\n')) {
        len--;
        pS[len] = '\0';
    }

    seed = len % 16;

    for (i = 0; i < len; i++) {
        if (comment_count == 2) {
            key = gOther_long_key;
        }
        if (pS[i] == '/') {
            comment_count += 1;
        } else {
            comment_count = 0;
        }
        if (pS[i] == '\t') {
            pS[i] = (char)0x9f;
        }

        c = pS[i] - 0x20;
        c ^= key[seed];
        c &= 0x7f;
        c += 0x20;
        pS[i] = c;

        seed += 7;
        seed %= 16;

        if (c == 0x9f) {
            pS[i] = '\t';
        }
    }
}

// FUNCTION: CARMA2_HW 0x00490840
void C2_NAKED C2_HOOK_FASTCALL EncodeFile(char* pThe_path) {
#ifndef CARPOCALYPSE2_MATCHING
    FILE* f;
    FILE* d;
    char line[257];
    char new_file[256];
    char* result;
    int ch;
    int decode;
    int len;
    int count;

    len = strlen(pThe_path);
    strcpy(new_file, pThe_path);
    memcpy(&new_file[len - 3], "ENC", 4);

    f = PFfopen(pThe_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CantOpen_S, pThe_path);
    }

    ch = PFfgetc(f);
    PFungetc(ch, f);

    if (gDecode_thing == '@' && ch == '@') {
        PFfclose(f);
        return;
    }

    d = PFfopen(new_file, "wb");
    if (d == NULL) {
        FatalError(kFatalError_CantOpen_S, new_file);
    }

    result = &line[1];

    for (;;) {
        if (PFfgets(result, 256, f) != NULL) {
            if (result[0] == '@') {
                decode = 1;
            } else {
                decode = 0;
                StripCRNLPrefix(result);
            }

            if (decode) {
                DecodeLine2(&result[decode]);
            } else {
                EncodeLine2(&result[decode]);
            }

            line[0] = '@';
            fputs(&line[decode * 2], d);
            count = -1;
            while (1) {
                count++;
                ch = PFfgetc(f);
                if (ch != '\r' && ch != '\n') {
                    break;
                }
            }
            if (count > 2) {
                fputc('\r', d);
                fputc('\n', d);
            }
            fputc('\r', d);
            fputc('\n', d);

            if (ch != EOF) {
                PFungetc(ch, f);
            }
        }
        if (PFfeof(f)) {
            break;
        }
    }
    PFfclose(f);
    PFfclose(d);

    PDFileUnlock(pThe_path);
    remove(pThe_path);
    rename(new_file, pThe_path);
#else
    __asm {
            sub esp, 0x214
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov edi, ebx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea ebp, [esp + 0x124]
            mov eax, ecx
            mov esi, edi
            mov edi, ebp
            mov dword ptr [esp + 0x1c], ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gMatchString_00658618]
            mov dword ptr [esp + edx + 0x121], ecx
            mov edx, 0x58f9e0
            mov ecx, ebx
            call PFfopen
            mov edi, eax
            test edi, edi
            mov dword ptr [esp + 0x10], edi
            jne L004908b0
            push ebx
            push 0x6b
            call FatalError
            add esp, 8
    L004908b0:
            mov ecx, edi
            call PFfgetc
            mov esi, eax
            mov edx, edi
            mov ecx, esi
            call PFungetc
            cmp dword ptr [gDecode_thing], 0x40
            jne L004908e2
            cmp esi, 0x40
            jne L004908e2
            mov ecx, edi
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret
    L004908e2:
            mov edx, 0x655ab4
            lea ecx, [esp + 0x124]
            call PFfopen
            test eax, eax
            mov dword ptr [esp + 0x18], eax
            jne L0049090d
            lea edx, [esp + 0x124]
            push edx
            push 0x6b
            call FatalError
            add esp, 8
    L0049090d:
            push edi
            mov edx, 0x100
            lea ecx, [esp + 0x25]
            call PFfgets
            test eax, eax
            je L00490afa
            mov al, byte ptr [esp + 0x21]
            cmp al, 0x40
            jne L00490b49
            mov ebx, 1
            mov dword ptr [esp + 0x14], ebx
    L00490939:
            test ebx, ebx
            je L004909e0
            lea esi, [esp + ebx + 0x21]
            or ecx, 0xffffffff
            mov edi, esi
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov edi, ecx
            mov ecx, offset gLong_key
            je L00490974
            lea eax, [esi + edi]
    L0049095d:
            mov dl, byte ptr [eax - 1]
            cmp dl, 0xd
            je L0049096a
            cmp dl, 0xa
            jne L00490974
    L0049096a:
            mov byte ptr [eax - 1], 0
            dec edi
            dec eax
            test edi, edi
            jne L0049095d
    L00490974:
            mov eax, edi
            xor ebp, ebp
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 0xf
            xor eax, edx
            sub eax, edx
            test edi, edi
            jle L00490a85
    L0049098c:
            cmp ebp, 2
            jle L004909a2
            cmp byte ptr [esi - 1], 0x2f
            jne L004909a2
            cmp byte ptr [esi - 2], 0x2f
            jne L004909a2
            mov ecx, offset gOther_long_key
    L004909a2:
            cmp byte ptr [esi], 9
            jne L004909aa
            mov byte ptr [esi], 0x9f
    L004909aa:
            mov dl, byte ptr [esi]
            mov bl, byte ptr [ecx + eax]
            sub dl, 0x20
            add eax, 7
            xor bl, dl
            cdq
            xor eax, edx
            and bl, 0x7f
            sub eax, edx
            add bl, 0x20
            and eax, 0xf
            mov byte ptr [esi], bl
            xor eax, edx
            sub eax, edx
            mov dl, bl
            cmp dl, 0x9f
            jne L004909d5
            mov byte ptr [esi], 9
    L004909d5:
            inc ebp
            inc esi
            cmp ebp, edi
            jl L0049098c
            jmp L00490a81
    L004909e0:
            lea edi, [esp + 0x21]
            or ecx, 0xffffffff
            xor eax, eax
            mov ebp, offset gLong_key
            repne scasb
            not ecx
            dec ecx
            mov esi, ecx
            mov ecx, eax
            je L00490a14
            lea eax, [esp + esi + 0x21]
    L004909fd:
            mov dl, byte ptr [eax - 1]
            cmp dl, 0xd
            je L00490a0a
            cmp dl, 0xa
            jne L00490a14
    L00490a0a:
            mov byte ptr [eax - 1], 0
            dec esi
            dec eax
            test esi, esi
            jne L004909fd
    L00490a14:
            mov eax, esi
            xor edi, edi
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 0xf
            xor eax, edx
            sub eax, edx
            test esi, esi
            jle L00490a85
    L00490a28:
            cmp ecx, 2
            jne L00490a32
            mov ebp, offset gOther_long_key
    L00490a32:
            mov dl, byte ptr [esp + edi + 0x21]
            cmp dl, 0x2f
            jne L00490a3e
            inc ecx
            jmp L00490a40
    L00490a3e:
            xor ecx, ecx
    L00490a40:
            cmp dl, 9
            jne L00490a4a
            mov byte ptr [esp + edi + 0x21], 0x9f
    L00490a4a:
            mov dl, byte ptr [esp + edi + 0x21]
            mov bl, byte ptr [ebp + eax]
            sub dl, 0x20
            add eax, 7
            xor bl, dl
            cdq
            xor eax, edx
            and bl, 0x7f
            sub eax, edx
            add bl, 0x20
            and eax, 0xf
            mov byte ptr [esp + edi + 0x21], bl
            xor eax, edx
            sub eax, edx
            mov dl, bl
            cmp dl, 0x9f
            jne L00490a7c
            mov byte ptr [esp + edi + 0x21], 9
    L00490a7c:
            inc edi
            cmp edi, esi
            jl L00490a28
    L00490a81:
            mov ebx, dword ptr [esp + 0x14]
    L00490a85:
            mov ebp, dword ptr [esp + 0x18]
            lea eax, [esp + ebx*2 + 0x20]
            push ebp
            push eax
            mov byte ptr [esp + 0x28], 0x40
            call fputs
            add esp, 8
            or edi, 0xffffffff
    L00490a9f:
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            call PFfgetc
            mov esi, eax
            cmp esi, 0xd
            je L00490a9f
            cmp esi, 0xa
            je L00490a9f
            cmp edi, 2
            jle L00490ad0
            push ebp
            push 0xd
            call fputc
            add esp, 8
            push ebp
            push 0xa
            call fputc
            add esp, 8
    L00490ad0:
            push ebp
            push 0xd
            call fputc
            add esp, 8
            push ebp
            push 0xa
            call fputc
            add esp, 8
            cmp esi, -1
            je L00490af6
            mov edx, dword ptr [esp + 0x10]
            mov ecx, esi
            call PFungetc
    L00490af6:
            mov edi, dword ptr [esp + 0x10]
    L00490afa:
            mov ecx, edi
            call PFfeof
            test eax, eax
            je L0049090d
            mov ecx, edi
            call PFfclose
            mov ecx, dword ptr [esp + 0x18]
            call PFfclose
            mov esi, dword ptr [esp + 0x1c]
            mov ecx, esi
            call PDFileUnlock
            push esi
            call remove
            add esp, 4
            lea ecx, [esp + 0x124]
            push esi
            push ecx
            call rename
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret
    L00490b49:
            xor ebx, ebx
            mov dword ptr [esp + 0x14], ebx
    L00490b4f:
            cmp al, 0x20
            je L00490b5b
            cmp al, 9
            jne L00490939
    L00490b5b:
            lea edi, [esp + 0x21]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            lea eax, [esp + 0x22]
            push ecx
            lea ecx, [esp + 0x25]
            push eax
            push ecx
            call memmove
            mov al, byte ptr [esp + 0x2d]
            add esp, 0xc
            jmp L00490b4f
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00490ec0
void C2_HOOK_FASTCALL SkipLines(FILE* pF) {
    char* str;
    int count;
    register int lines_to_skip;
    char line[256];
    char skipped_line[256];

    PossibleService();
    GetALineWithNoPossibleService(pF, line);
    str = strtok(line, "	 ,/");
    sscanf(str, "%d", &count);
    lines_to_skip = count;
    if (lines_to_skip > 0) {
        do {
            PossibleService();
            GetALineWithNoPossibleService(pF, skipped_line);
            lines_to_skip = lines_to_skip - 1;
        } while (lines_to_skip != 0);
    }
}

// FUNCTION: CARMA2_HW 0x00490f30
C2_NAKED char * C2_HOOK_FASTCALL GetALineWithNoPossibleService(FILE* pF, char* pS) {
#ifndef CARPOCALYPSE2_MATCHING
    char* result;
    size_t len;
    char s[256];
    int ch;

    do {
        result = PFfgets(s, sizeof(s), pF);
        if (result == NULL) {
            break;
        }
        while (*result == ' ' || *result == '\t') {
            result++;
        }

        while (1) {
            ch = PFfgetc(pF);
            if (ch != '\r' && ch != '\n') {
                break;
            }
        }
        if (ch != -1) {
            PFungetc(ch, pF);
        }
    } while (!isalnum((unsigned char)*result)
             && *result != '*'
             && *result != '-'
             && *result != '+'
             && *result != '.'
             && *result != '!'
             && *result != '&'
             && *result != '}'
             && *result != '{'
             && *result != '~'
             && *result != '('
             && *result != '\''
             && *result != '\"'
#ifndef CARPOCALYPSE2_MATCHING
             && *result != '@'
#endif
             && (unsigned char)*result < 0x80);

    if (result != NULL) {
        len = strlen(result);
        /* The original's && binds first, so it tests result[len - 1] even when len is 0. */
        if ((len != 0 && result[len - 1] == '\n') || result[len - 1] == '\r') {
            result[len - 1] = '\0';
            len--;
        }
        /* The original's && binds first, so it tests result[len - 1] even when len is 0. */
        if ((len != 0 && result[len - 1] == '\n') || result[len - 1] == '\r') {
            result[len - 1] = '\0';
            len--;
        }
#ifndef CARPOCALYPSE2_MATCHING
        if (gDecode_thing == '@' && result[0] == '@') {
            memmove(result, result + 1, len);
            DecodeLine2(result);
            len = strlen(result);
        }
#endif
        memcpy(pS, result, len + 1);
#ifdef CARPOCALYPSE2_FIX_BUGS
        result = pS;
#endif
    } else {
        pS[0] = '\0';
    }
    return result;
#else
    __asm {
            sub esp, 0x104
            push ebp
            push esi
            mov dword ptr [esp + 8], edx
            mov esi, ecx
            push edi
            push esi
            mov edx, 0x100
            lea ecx, [esp + 0x14]
            call PFfgets
            mov ebp, eax
            test ebp, ebp
            je L0049106e
            mov edi, 1
    L00490f5d:
            mov al, byte ptr [ebp]
            cmp al, 0x20
            je L00490f68
            cmp al, 9
            jne L00490f6b
    L00490f68:
            inc ebp
            jmp L00490f5d
    L00490f6b:
            mov ecx, esi
            call PFfgetc
            cmp eax, 0xd
            je L00490f6b
            cmp eax, 0xa
            je L00490f6b
            cmp eax, -1
            je L00490f8a
            mov edx, esi
            mov ecx, eax
            call PFungetc
    L00490f8a:
            _emit 0x39
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
            jle L00490fa7
            xor eax, eax
            push 0x107
            mov al, byte ptr [ebp]
            push eax
            call _isctype
            add esp, 8
            jmp L00490fbb
    L00490fa7:
            _emit 0x8b
        _emit 0x15
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            xor ecx, ecx
            mov cl, byte ptr [ebp]
            mov ax, word ptr [edx + ecx*2]
            and eax, 0x107
    L00490fbb:
            test eax, eax
            jne L0049100f
            mov al, byte ptr [ebp]
            cmp al, 0x2a
            je L0049100f
            cmp al, 0x2d
            je L0049100f
            cmp al, 0x2b
            je L0049100f
            cmp al, 0x2e
            je L0049100f
            cmp al, 0x21
            je L0049100f
            cmp al, 0x26
            je L0049100f
            cmp al, 0x7d
            je L0049100f
            cmp al, 0x7b
            je L0049100f
            cmp al, 0x7e
            je L0049100f
            cmp al, 0x28
            je L0049100f
            cmp al, 0x27
            je L0049100f
            cmp al, 0x22
            je L0049100f
            cmp al, 0x80
            jae L0049100f
            push esi
            mov edx, 0x100
            lea ecx, [esp + 0x14]
            call PFfgets
            mov ebp, eax
            test ebp, ebp
            jne L00490f5d
    L0049100f:
            test ebp, ebp
            je L0049106e
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            je L00491028
            cmp byte ptr [ecx + ebp - 1], 0xa
            je L0049102f
    L00491028:
            cmp byte ptr [ecx + ebp - 1], 0xd
            jne L00491035
    L0049102f:
            mov byte ptr [ecx + ebp - 1], 0
            dec ecx
    L00491035:
            test ecx, ecx
            je L00491040
            cmp byte ptr [ecx + ebp - 1], 0xa
            je L00491047
    L00491040:
            cmp byte ptr [ecx + ebp - 1], 0xd
            jne L0049104d
    L00491047:
            mov byte ptr [ecx + ebp - 1], 0
            dec ecx
    L0049104d:
            mov edi, dword ptr [esp + 0xc]
            inc ecx
            mov eax, ecx
            mov esi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, ebp
            and ecx, 3
            rep movsb
            pop edi
            pop esi
            pop ebp
            add esp, 0x104
            ret
    L0049106e:
            mov ecx, dword ptr [esp + 0xc]
            pop edi
            mov eax, ebp
            pop esi
            mov byte ptr [ecx], 0
            pop ebp
            add esp, 0x104
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00491090
char * C2_HOOK_FASTCALL GetALineAndDontArgue(FILE* pF, char* pS) {
    PossibleService();
    return GetALineWithNoPossibleService(pF, pS);
}

C2_MATCHING_INLINE FILE* OldDRfopen(const char* pFilename, const char* pMode) {
    FILE* fp;

    fp = PFfopen(pFilename, pMode);
    if (fp == NULL) {
        const char* data_pos;
        char source_check[256];

        if (gCD_fully_installed) {
            return NULL;
        }
        if (g_source_exists == 1) {
            char general_file[256];
            char paths_file[256];

            strcpy(general_file, "DATA");
            strcat(general_file, gDir_separator);
            strcat(general_file, "GENERAL.TXT");
            strcpy(paths_file, gApplication_path);
            strcat(paths_file, gDir_separator);
            strcat(paths_file, "PATHS.TXT");
            if (!PDCheckDriveExists(paths_file)) {
                g_source_exists = 0;
                return NULL;
            }
            fp = PFfopen(paths_file, "rt");
            if (fp == NULL) {
                g_source_exists = 0;
                return NULL;
            }
            source_check[0] = '\0';
            PossibleService();
            GetALineWithNoPossibleService(fp, source_check);
            if (strchr(gDir_separator, source_check[strlen(source_check) - 1]) == NULL) {
                strcat(source_check, gDir_separator);
            }
            strcat(source_check, general_file);
            PFfclose(fp);
            if (!PDCheckDriveExists(source_check)) {
                PDFatalError("Carmageddon CD not in drive.");
                if (gCD_fully_installed) {
                    g_source_exists = 0;
                }
            } else {
                g_source_exists += 1;
            }
        }
        if (g_source_exists == 0) {
            return NULL;
        }
        data_pos = strstr(pFilename, "DATA");
        if (data_pos == NULL) {
            return NULL;
        }

        if (!GetRegisterSourceLocation(source_check)) {
            return NULL;
        }
        if (strchr(gDir_separator, source_check[strlen(source_check) - 1]) == NULL) {
            strcat(source_check, gDir_separator);
        }
        strcat(source_check, data_pos);
        if (!PDCheckDriveExists(source_check)) {
            return NULL;
        }
        return PFfopen(source_check, pMode);
    } else {
        int len;
        char ch;

        if (!gDecode_thing) {
            return fp;
        }
        len = strlen(pFilename);
        if (strcmp(&pFilename[len - 4], ".TXT") != 0
                || strcmp(&pFilename[len - 12], "DKEYMAP0.TXT") == 0
                || strcmp(&pFilename[len - 12], "DKEYMAP1.TXT") == 0
                || strcmp(&pFilename[len - 12], "DKEYMAP2.TXT") == 0
                || strcmp(&pFilename[len - 12], "DKEYMAP3.TXT") == 0
                || strcmp(&pFilename[len - 12], "KEYMAP_0.TXT") == 0
                || strcmp(&pFilename[len - 12], "KEYMAP_1.TXT") == 0
                || strcmp(&pFilename[len - 12], "KEYMAP_2.TXT") == 0
                || strcmp(&pFilename[len - 12], "KEYMAP_3.TXT") == 0
                || strcmp(&pFilename[len - 11], "OPTIONS.TXT") == 0
                || strcmp(&pFilename[len - 12], "KEYNAMES.TXT") == 0
                || strcmp(&pFilename[len - 10], "KEYMAP.TXT") == 0
                || strcmp(&pFilename[len - 9], "PATHS.TXT") == 0
                || strcmp(&pFilename[len - 11], "PRATCAM.TXT") == 0) {
            return fp;
        }
        ch = PFfgetc(fp);
        if (ch == gDecode_thing) {
            PFungetc(ch, fp);
            return fp;
        }
        PFfclose(fp);
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004910b0
void C2_HOOK_FASTCALL AllowOpenToFail(void) {
    gAllow_open_to_fail = 1;
}

// FUNCTION: CARMA2_HW 0x004910c0
void C2_HOOK_FASTCALL DoNotAllowOpenToFail(void) {
}

// GetCDPathFromPathsTxtFile

// FUNCTION: CARMA2_HW 0x00491170
C2_NAKED FILE* C2_HOOK_FASTCALL DRfopen(const char* pFilename, const char* pMode) {
#ifndef CARPOCALYPSE2_MATCHING
    FILE *result;

    result = OldDRfopen(pFilename, pMode);

    if (result == NULL && !gAllow_open_to_fail) {
        char buffer[256];

        if (GetRegisterSourceLocation(buffer)) {
            if (!PDCheckDriveExists(buffer)) {
                if (gMisc_strings[0] != NULL) {
                    PDFatalError(GetMiscString(243));
                } else {
                    PDFatalError("Could not find the Carmageddon CD");
                }
            }
        }
        sprintf(buffer, "DRfopen( \"%s\", \"%s\" ) failed", pFilename, pMode);
        PDFatalError(buffer);
    }
    return result;
#else
    __asm {
            sub esp, 0x560
            push ebx
            push ebp
            push esi
            mov ebp, ecx
            push edi
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x18], ebp
            call PFfopen
            xor ebx, ebx
            mov dword ptr [esp + 0x10], eax
            cmp eax, ebx
            jne L004914f5
            cmp dword ptr [gCD_fully_installed], ebx
            je L004911a6
            xor esi, esi
            jmp L0049186a
    L004911a6:
            cmp dword ptr [g_source_exists], 1
            jne L004913c7
            _emit 0xa1
        _emit 0x0c
        _emit 0xff
        _emit 0x58
        _emit 0x00
            mov cl, byte ptr [gMatchData_0058ff10]
            mov edx, dword ptr [gDir_separator]
            mov byte ptr [esp + 0x124], cl
            mov dword ptr [esp + 0x120], eax
            or ecx, 0xffffffff
            mov edi, edx
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea ebp, [esp + 0x120]
            mov esi, edi
            mov edi, ebp
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebp, [esp + 0x120]
            and ecx, 3
            rep movsb
            or ecx, 0xffffffff
            mov edi, 0x657a40
            repne scasb
            not ecx
            sub edi, ecx
            mov byte ptr [esp + 0x220], bl
            mov esi, edi
            mov edi, ebp
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebp, [esp + 0x220]
            and ecx, 3
            rep movsb
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebp
            lea ebp, [esp + 0x220]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, ebp
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x220]
            and ecx, 3
            rep movsb
            mov edi, 0x595cfc
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x220]
            call PDCheckDriveExists
            test eax, eax
            jne L004912d7
            mov dword ptr [g_source_exists], ebx
            xor esi, esi
            jmp L0049186a
    L004912d7:
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x220]
            call PFfopen
            mov ebp, eax
            cmp ebp, ebx
            jne L004912fb
            mov dword ptr [g_source_exists], ebx
            xor esi, esi
            jmp L0049186a
    L004912fb:
            mov byte ptr [esp + 0x20], bl
            call PossibleService
            lea edx, [esp + 0x20]
            mov ecx, ebp
            call GetALineWithNoPossibleService
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            movsx eax, byte ptr [esp + ecx + 0x1f]
            mov ecx, dword ptr [gDir_separator]
            push eax
            push ecx
            call strchr
            add esp, 8
            test eax, eax
            jne L00491363
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x20]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L00491363:
            lea edi, [esp + 0x120]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x20]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, ebp
            call PFfclose
            lea ecx, [esp + 0x20]
            call PDCheckDriveExists
            test eax, eax
            jne L004913c1
            mov ecx, offset gMatchFloat_00658724
            call PDFatalError
            cmp dword ptr [gCD_fully_installed], ebx
            je L004913c7
            mov dword ptr [g_source_exists], ebx
            jmp L004913c7
    L004913c1:
            inc dword ptr [g_source_exists]
    L004913c7:
            cmp dword ptr [g_source_exists], ebx
            je L00491866
            mov eax, dword ptr [esp + 0x18]
            push 0x58ff0c
            push eax
            call strstr
            mov ebp, eax
            add esp, 8
            cmp ebp, ebx
            jne L004913f2
            xor esi, esi
            jmp L0049186a
    L004913f2:
            lea ecx, [esp + 0x10]
            mov dword ptr [esp + 0x14], 0xff
            push ecx
            push 0xf003f
            push ebx
            push 0x6586b8
            push 0x80000002
            _emit 0xff
        _emit 0x15
        _emit 0x08
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            jne L0049185b
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x20]
            push edx
            push eax
            push ebx
            push ebx
            push 0x6586a8
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0x04
        _emit 0x90
        _emit 0x58
        _emit 0x00
            cmp eax, ebx
            jne L0049196a
            mov edx, dword ptr [esp + 0x10]
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0x00
        _emit 0x90
        _emit 0x58
        _emit 0x00
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, dword ptr [gDir_separator]
            repne scasb
            not ecx
            dec ecx
            movsx ecx, byte ptr [esp + ecx + 0x1f]
            push ecx
            push edx
            call strchr
            add esp, 8
            test eax, eax
            jne L004914a0
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x20]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L004914a0:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x20]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x20]
            call PDCheckDriveExists
            test eax, eax
            jne L004914df
            xor esi, esi
            jmp L0049186a
    L004914df:
            mov edx, dword ptr [esp + 0x1c]
            lea ecx, [esp + 0x20]
            call PFfopen
            mov dword ptr [esp + 0x10], eax
            jmp L00491866
    L004914f5:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            mov eax, dword ptr [gDecode_thing]
            not ecx
            dec ecx
            cmp eax, ebx
            mov edi, ecx
            mov dword ptr [esp + 0x14], edi
            je L00491866
            mov esi, 0x594db8
            lea eax, [edi + ebp - 4]
    L0049151d:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491541
            cmp dl, bl
            je L0049153d
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491541
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L0049151d
    L0049153d:
            xor eax, eax
            jmp L00491546
    L00491541:
            sbb eax, eax
            sbb eax, -1
    L00491546:
            cmp eax, ebx
            jne L00491866
            mov edx, dword ptr [esp + 0x18]
            mov esi, 0x658698
            lea ebp, [edi + edx - 0xc]
            mov eax, ebp
    L0049155d:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491581
            cmp dl, bl
            je L0049157d
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491581
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L0049155d
    L0049157d:
            xor eax, eax
            jmp L00491586
    L00491581:
            sbb eax, eax
            sbb eax, -1
    L00491586:
            cmp eax, ebx
            je L00491866
            mov esi, 0x658688
            mov eax, ebp
    L00491595:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L004915b9
            cmp dl, bl
            je L004915b5
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L004915b9
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L00491595
    L004915b5:
            xor eax, eax
            jmp L004915be
    L004915b9:
            sbb eax, eax
            sbb eax, -1
    L004915be:
            cmp eax, ebx
            je L00491866
            mov esi, 0x658678
            mov eax, ebp
    L004915cd:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L004915f1
            cmp dl, bl
            je L004915ed
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L004915f1
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L004915cd
    L004915ed:
            xor eax, eax
            jmp L004915f6
    L004915f1:
            sbb eax, eax
            sbb eax, -1
    L004915f6:
            cmp eax, ebx
            je L00491866
            mov esi, 0x658668
            mov eax, ebp
    L00491605:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491629
            cmp dl, bl
            je L00491625
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491629
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L00491605
    L00491625:
            xor eax, eax
            jmp L0049162e
    L00491629:
            sbb eax, eax
            sbb eax, -1
    L0049162e:
            cmp eax, ebx
            je L00491866
            mov esi, 0x658658
            mov eax, ebp
    L0049163d:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491661
            cmp dl, bl
            je L0049165d
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491661
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L0049163d
    L0049165d:
            xor eax, eax
            jmp L00491666
    L00491661:
            sbb eax, eax
            sbb eax, -1
    L00491666:
            cmp eax, ebx
            je L00491866
            mov esi, 0x658648
            mov eax, ebp
    L00491675:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491699
            cmp dl, bl
            je L00491695
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491699
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L00491675
    L00491695:
            xor eax, eax
            jmp L0049169e
    L00491699:
            sbb eax, eax
            sbb eax, -1
    L0049169e:
            cmp eax, ebx
            je L00491866
            mov esi, 0x658638
            mov eax, ebp
    L004916ad:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L004916d1
            cmp dl, bl
            je L004916cd
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L004916d1
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L004916ad
    L004916cd:
            xor eax, eax
            jmp L004916d6
    L004916d1:
            sbb eax, eax
            sbb eax, -1
    L004916d6:
            cmp eax, ebx
            je L00491866
            mov esi, 0x658628
            mov eax, ebp
    L004916e5:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491709
            cmp dl, bl
            je L00491705
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491709
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L004916e5
    L00491705:
            xor eax, eax
            jmp L0049170e
    L00491709:
            sbb eax, eax
            sbb eax, -1
    L0049170e:
            cmp eax, ebx
            je L00491866
            mov edx, dword ptr [esp + 0x18]
            mov esi, 0x658108
            lea edi, [edi + edx - 0xb]
            mov eax, edi
    L00491725:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491749
            cmp dl, bl
            je L00491745
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491749
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L00491725
    L00491745:
            xor eax, eax
            jmp L0049174e
    L00491749:
            sbb eax, eax
            sbb eax, -1
    L0049174e:
            cmp eax, ebx
            je L00491866
            mov esi, 0x655ac8
            mov eax, ebp
    L0049175d:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L00491781
            cmp dl, bl
            je L0049177d
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L00491781
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L0049175d
    L0049177d:
            xor eax, eax
            jmp L00491786
    L00491781:
            sbb eax, eax
            sbb eax, -1
    L00491786:
            cmp eax, ebx
            je L00491866
            mov edx, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x14]
            mov esi, 0x65861c
            lea eax, [ebp + edx - 0xa]
    L0049179f:
            mov cl, byte ptr [eax]
            mov dl, cl
            cmp cl, byte ptr [esi]
            jne L004917c3
            cmp dl, bl
            je L004917bf
            mov cl, byte ptr [eax + 1]
            mov dl, cl
            cmp cl, byte ptr [esi + 1]
            jne L004917c3
            add eax, 2
            add esi, 2
            cmp dl, bl
            jne L0049179f
    L004917bf:
            xor eax, eax
            jmp L004917c8
    L004917c3:
            sbb eax, eax
            sbb eax, -1
    L004917c8:
            cmp eax, ebx
            je L00491866
            mov edx, dword ptr [esp + 0x18]
            mov esi, 0x595cfc
            lea eax, [ebp + edx - 9]
    L004917dd:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00491801
            cmp cl, bl
            je L004917fd
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00491801
            add eax, 2
            add esi, 2
            cmp cl, bl
            jne L004917dd
    L004917fd:
            xor eax, eax
            jmp L00491806
    L00491801:
            sbb eax, eax
            sbb eax, -1
    L00491806:
            cmp eax, ebx
            je L00491866
            mov esi, offset gMatchString_00658718
            mov eax, edi
    L00491811:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00491835
            cmp cl, bl
            je L00491831
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00491835
            add eax, 2
            add esi, 2
            cmp cl, bl
            jne L00491811
    L00491831:
            xor eax, eax
            jmp L0049183a
    L00491835:
            sbb eax, eax
            sbb eax, -1
    L0049183a:
            cmp eax, ebx
            je L00491866
            mov esi, dword ptr [esp + 0x10]
            mov ecx, esi
            call DRfgetc2
            movsx ecx, al
            cmp ecx, dword ptr [gDecode_thing]
            je L0049185f
            mov ecx, esi
            call PFfclose
    L0049185b:
            xor esi, esi
            jmp L0049186a
    L0049185f:
            mov edx, esi
            call PFungetc
    L00491866:
            mov esi, dword ptr [esp + 0x10]
    L0049186a:
            cmp esi, ebx
            jne L0049195d
            cmp dword ptr [gAllow_open_to_fail], ebx
            jne L0049195d
            lea eax, [esp + 0x10]
            mov dword ptr [esp + 0x14], 0xff
            push eax
            push 0xf003f
            push ebx
            push 0x6586b8
            push 0x80000002
            _emit 0xff
        _emit 0x15
        _emit 0x08
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            jne L00491932
            mov eax, dword ptr [esp + 0x10]
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x320]
            push ecx
            push edx
            push ebx
            push ebx
            push 0x6586a8
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x04
        _emit 0x90
        _emit 0x58
        _emit 0x00
            cmp eax, ebx
            jne L004918d9
            mov ecx, dword ptr [esp + 0x10]
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0x00
        _emit 0x90
        _emit 0x58
        _emit 0x00
            jmp L00491902
    L004918d9:
            mov edx, dword ptr [esp + 0x14]
            push ebx
            lea ecx, [esp + 0x124]
            push edx
            push ecx
            push ebx
            push eax
            push ebx
            push 0x1000
            _emit 0xff
        _emit 0x15
        _emit 0x7c
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov edx, dword ptr [esp + 0x10]
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0x00
        _emit 0x90
        _emit 0x58
        _emit 0x00
            jmp L00491932
    L00491902:
            lea ecx, [esp + 0x320]
            call PDCheckDriveExists
            test eax, eax
            jne L00491932
            cmp dword ptr [gMisc_strings], ebx
            je L00491928
            mov ecx, 0xf3
            call GetMiscString
            mov ecx, eax
            jmp L0049192d
    L00491928:
            mov ecx, offset gMatchFloat_006586f4
    L0049192d:
            call PDFatalError
    L00491932:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x18]
            push eax
            push ecx
            lea edx, [esp + 0x428]
            push offset gMatchFloat_006586d4
            push edx
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x420]
            call PDFatalError
    L0049195d:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x560
            ret
    L0049196a:
            mov ecx, dword ptr [esp + 0x14]
            push ebx
            lea edx, [esp + 0x124]
            push ecx
            push edx
            push ebx
            push eax
            push ebx
            push 0x1000
            _emit 0xff
        _emit 0x15
        _emit 0x7c
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [esp + 0x10]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x00
        _emit 0x90
        _emit 0x58
        _emit 0x00
            xor esi, esi
            jmp L0049186a
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0044bb80
void C2_HOOK_FASTCALL UnlockInterfaceStuff(void) {
}

// FUNCTION: CARMA2_HW 0x0044bb90
void C2_HOOK_FASTCALL DisposePhysicsObject(tPhysics_object* pObject) {
    if (pObject != NULL) {
        PHILRemoveObject(pObject);
        if (pObject->shape != (tPhysics_shape *)0x0) {
            FreeShapeList(pObject->shape);
        }
        if (pObject->physics_joint1 != (tPhysics_joint *)0x0) {
            FreePhysicsJoint(pObject->physics_joint1);
        }
        if (pObject->physics_joint2 != (tPhysics_joint *)0x0) {
            FreePhysicsJoint(pObject->physics_joint2);
        }
    }
    BrMemFree(pObject);
}

// FUNCTION: CARMA2_HW 0x0044be80
intptr_t C2_HOOK_CDECL DisposeCarActModDataCB(br_actor* pActor, void* pContext) {
    tUser_crush_data* crush_data = pActor->user;
    tCar_spec* car = pContext;
    int i;

    if (crush_data == NULL) {
        return 0;
    }
    for (i = 0; i < car->count_detail_levels; i++) {
        br_model* model = crush_data->models[i];

        if (model != NULL && model->user != NULL) {
            tUser_detail_level_model* model_data = model->user;

            if (model_data->field_0x4 != NULL) {
                DisposeVertexData(model_data->field_0x4);
                model_data->field_0x4 = NULL;
            }
            BrMemFree(model_data);
            model->user = NULL;
        }
    }
    if (crush_data->crush_data != NULL) {
        DisposeCrushData(crush_data->crush_data);
        crush_data->crush_data = NULL;
    }
    BrMemFree(crush_data);
    pActor->user = NULL;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0044bbe0
void C2_HOOK_FASTCALL DisposeCar(tCar_spec* pCar_spec, int pOwner) {
    int i;
    tCar_crush_spec* car_crush_spec;

    if (pCar_spec != NULL && pCar_spec->driver_name[0] != '\0') {
        gFunk_groove_flags[pCar_spec->fg_index] = 0;
        pCar_spec->driver_name[0] = '\0';
        if (pCar_spec->driver == eDriver_local_human) {
            for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(pCar_spec->cockpit_images); i++) {
                if (pCar_spec->cockpit_images[i] != NULL) {
                    BrMemFree(pCar_spec->cockpit_images[i]);
                }
            }
            if (pCar_spec->speedo_image[0] != NULL) {
                BrPixelmapFree(pCar_spec->speedo_image[0]);
            }
            if (pCar_spec->speedo_image[1] != NULL) {
                BrPixelmapFree(pCar_spec->speedo_image[1]);
            }
            if (pCar_spec->tacho_image[0] != NULL) {
                BrPixelmapFree(pCar_spec->tacho_image[0]);
            }
            if (pCar_spec->tacho_image[1] != NULL) {
                BrPixelmapFree(pCar_spec->tacho_image[1]);
            }
            if (pCar_spec->gears_image != NULL) {
                BrPixelmapFree(pCar_spec->gears_image);
            }
            for (i = 0; i < pCar_spec->number_of_hands_images; i++) {
            if (pCar_spec->lhands_images[i] != NULL) {
                BrPixelmapFree(pCar_spec->lhands_images[i]);
            }
            if (pCar_spec->rhands_images[i] != NULL) {
                BrPixelmapFree(pCar_spec->rhands_images[i]);
            }
            }
            if (pCar_spec->prat_cam_left != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_left);
            }
            if (pCar_spec->prat_cam_top != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_top);
            }
            if (pCar_spec->prat_cam_right != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_right);
            }
            if (pCar_spec->prat_cam_bottom != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_bottom);
            }
            for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(pCar_spec->damage_units); i++) {
                if (pCar_spec->damage_units[i].images != NULL) {
                    BrPixelmapFree(pCar_spec->damage_units[i].images);
                }
            }
            if (pCar_spec->damage_background != NULL) {
                BrPixelmapFree(pCar_spec->damage_background);
            }
            gProgram_state.car_name[0] = '\0';
        }
        for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(pCar_spec->damage_programs); i++) {
            BrMemFree(pCar_spec->damage_programs[i].clauses);
        }
        car_crush_spec = pCar_spec->car_crush_spec;
        if (car_crush_spec != NULL) {
            TotallyRepairACar(pCar_spec);
            DisposeMasterCrushData(car_crush_spec, pCar_spec);
            pCar_spec->car_crush_spec = NULL;
        }
        DRActorEnumRecurse(pCar_spec->car_model_actor, DisposeCarActModDataCB, &pCar_spec->index);
        BrActorFree(pCar_spec->car_actor);
        pCar_spec->car_actor = NULL;
        if (pCar_spec->car_master_actor->parent != NULL) {
            BrActorRemove(pCar_spec->car_master_actor);
        }
        BrActorFree(pCar_spec->car_master_actor);
        pCar_spec->car_master_actor = NULL;
        pCar_spec->car_model_actor = NULL;
        DisposeFunkotronics(pOwner);
        DisposeGroovidelics(pOwner);
        DisposePhysicsObject(pCar_spec->collision_info);
        if (gNet_mode != eNet_mode_none) {
            ClearMatertrialSetFromStorageSpace(&gNet_cars_storage_space,
                pCar_spec->old_material_count, pCar_spec->new_material_count);
        }
        if (gProgram_state.racing && gNet_mode == eNet_mode_none) {
            ForceRebuildActiveCarList();
        }
    }
}

// FUNCTION: CARMA2_HW 0x0044bf70
void C2_HOOK_FASTCALL DisposeRaceInfo(tRace_info* pRace_info) {
    // empty
}

#ifndef CARPOCALYPSE2_MATCHING
/* A car part still lying loose in the world would keep pointing at a model the
 * storage space is about to free, and crash the first frame of the next race. */
static void UnlinkActorsUsingModels(br_actor* pParent, const tBrender_storage* pStorage) {
    br_actor* child;
    br_actor* next;
    int i;

    for (child = pParent->children; child != NULL; child = next) {
        next = child->next;
        for (i = 0; i < pStorage->models_count; i++) {
            if (child->model != NULL && child->model == pStorage->models[i]) {
                break;
            }
        }
        if (i < pStorage->models_count) {
            BrActorRemove(child);
        } else {
            UnlinkActorsUsingModels(child, pStorage);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x0044bfa0
void C2_HOOK_FASTCALL DisposeOpponentsCars(tRace_info* pRace_info) {
    int i;

    gCurrent_APO_potential_levels[0] = gProgram_state.current_car.power_up_slots[0];
    gCurrent_APO_potential_levels[1] = gProgram_state.current_car.power_up_slots[1];
    gCurrent_APO_potential_levels[2] = gProgram_state.current_car.power_up_slots[2];
    gCurrent_APO_levels[0] = gProgram_state.current_car.power_up_levels[0];
    gCurrent_APO_levels[1] = gProgram_state.current_car.power_up_levels[1];
    gCurrent_APO_levels[2] = gProgram_state.current_car.power_up_levels[2];
    DisposeCar(&gProgram_state.current_car, gProgram_state.current_car.index);
    for (i = 0; i < pRace_info->number_of_racers; i++) {
        PossibleService();
        if (pRace_info->opponent_list[i].index >= 0) {
            if (pRace_info->opponent_list[i].car_spec != NULL) {
                DisposeCar(pRace_info->opponent_list[i].car_spec, pRace_info->opponent_list[i].index);
                BrMemFree(pRace_info->opponent_list[i].car_spec);
            }
        }
    }
#ifndef CARPOCALYPSE2_MATCHING
    if (gNon_track_actor != NULL) {
        UnlinkActorsUsingModels(gNon_track_actor, &gOur_car_storage_space);
        UnlinkActorsUsingModels(gNon_track_actor, &gTheir_cars_storage_space);
    }
#endif
    ClearOutStorageSpace(&gOur_car_storage_space);
    ClearOutStorageSpace(&gTheir_cars_storage_space);
    gCurrent_race.number_of_racers = 0;
    gProgram_state.AI_vehicles.number_of_opponents = 0;
}

// FUNCTION: CARMA2_HW 0x0044c070
void C2_HOOK_FASTCALL DisposeRace(void) {
    RemoveTail();
    PossibleService();
    CleanUpSmashStuff();
    DisposeActionReplay();
    PossibleService();
    CloseDownPowerUps();
    PossibleService();
    if (!TranslationMode()) {
        DisposeFont(1);
        DisposeFont(2);
    }
    PossibleService();
    DisposeFont(6);
    DisposeFont(7);
    DisposeFont(8);
    DisposeFont(3);
    DisposeFont(4);
    DisposeFont(5);
    PossibleService();
    DisposeSavedShadeTables();
    PossibleService();
    DisposeSoundSources();
    PossibleService();
    KillLightingEffects();
    DisposeAIWorldRaceStuff();
    PossibleService();
    DisposePedStuff();
    PossibleService();
    DisposePratcam();
    PossibleService();
}

// DisposeGameIfNecessary

// DisposeTrack

// FUNCTION: CARMA2_HW 0x004910d0
int GetRegisterSourceLocation(char* pSource_location) {
#ifdef CARPOCALYPSE2_MATCHING
    HKEY hKey;
    LONG status;
    char message[256];

    DWORD size = 255;
    status = RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\SCI\\CARMAGEDDON2", 0, KEY_ALL_ACCESS, &hKey);
    if (status == ERROR_SUCCESS) {
        status = RegQueryValueExA(hKey, "SourceLocation", NULL, NULL, (LPBYTE)pSource_location, &size);
        if (status == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return 1;
        } else {
            FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, status, 0, message, size, NULL);
            RegCloseKey(hKey);
        }
    }
    return 0;
#else
    strcpy(pSource_location, "DATA");
    return 1;
#endif
}

// FUNCTION: CARMA2_HW 0x0048e9e0
void C2_HOOK_FASTCALL InitFunkGrooveFlags(void) {
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gFunk_groove_flags) != 30);

    // Starting from 1
    for (i = 1; i < CARPOCALYPSE2_ASIZE(gFunk_groove_flags); i++) {
        gFunk_groove_flags[i] = 0;
    }
}

// FUNCTION: CARMA2_HW 0x0044bf20
void C2_HOOK_FASTCALL FUN_0044bf20(void* pOwner) {
    br_actor** actor;

    actor = (br_actor**)((char*)pOwner + 0x10);
    BrActorRemove(*actor);
    BrActorFree(*actor);
}

// FUNCTION: CARMA2_HW 0x0044bf40
void C2_HOOK_FASTCALL FUN_0044bf40(void) {
}

// FUNCTION: CARMA2_HW 0x0044bf80
void C2_HOOK_FASTCALL LoadingNoOp(void) {
}

// FUNCTION: CARMA2_HW 0x0044bf90
void C2_HOOK_FASTCALL LoadingFreePixelmap(br_pixelmap* pMap) {
    BrPixelmapFree(pMap);
}

// FUNCTION: CARMA2_HW 0x0048fb50
tU32 C2_HOOK_FASTCALL DecimalDigitsToBitmask(tU32 pValue) {
    unsigned int result;
    unsigned int v;

    result = 0;
    for (v = pValue; v != 0; v /= 10) {
        result = (v % 10) | (result + result);
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x004907b0
void C2_HOOK_FASTCALL DecodeLine(char* pS) {
    int len;
    int seed;
    int i;

    len = strlen(pS);
    if (len != 0) {
        do {
            if (pS[len - 1] != '\r' && pS[len - 1] != '\n') {
                break;
            }
            pS[len - 1] = '\0';
            len--;
        } while (len != 0);
    }
    i = 0;
    seed = len % 16;
    if (len > 0) {
        do {
            if (pS[i] == '\t') {
                pS[i] = (char)0x9f;
            }
            pS[i] = ((gLong_key[seed] ^ (pS[i] - 0x20)) & 0x7f) + 0x20;
            seed += 7;
            seed %= 16;
            if (pS[i] == (char)0x9f) {
                pS[i] = '\t';
            }
            i++;
        } while (i < len);
    }
}

void C2_HOOK_FASTCALL EncodeFileWrapper(char* pThe_path);

// FUNCTION: CARMA2_HW 0x00490b90
void C2_HOOK_FASTCALL EncodeAllFilesInDirectory(char* pThe_path) {
    char path[256];

    PathCat(path, gApplication_path, pThe_path);
    PFForEveryFile(path, (tPDForEveryFileRecurse_cbfn)EncodeFileWrapper);
}

// FUNCTION: CARMA2_HW 0x00490bc0
void C2_HOOK_FASTCALL EncodeFileWrapper(char* pThe_path) {
    int len;

    len = strlen(pThe_path);
    if (strcmp(&pThe_path[len - 4], ".TXT") != 0) {
        return;
    }
    if (strcmp(&pThe_path[len - 12], "DKEYMAP0.TXT") == 0
            || strcmp(&pThe_path[len - 12], "DKEYMAP1.TXT") == 0
            || strcmp(&pThe_path[len - 12], "DKEYMAP2.TXT") == 0
            || strcmp(&pThe_path[len - 12], "DKEYMAP3.TXT") == 0
            || strcmp(&pThe_path[len - 12], "KEYMAP_0.TXT") == 0
            || strcmp(&pThe_path[len - 12], "KEYMAP_1.TXT") == 0
            || strcmp(&pThe_path[len - 12], "KEYMAP_2.TXT") == 0
            || strcmp(&pThe_path[len - 12], "KEYMAP_3.TXT") == 0
            || strcmp(&pThe_path[len - 11], "OPTIONS.TXT") == 0
            || strcmp(&pThe_path[len - 12], "KEYNAMES.TXT") == 0
            || strcmp(&pThe_path[len - 10], "KEYMAP.TXT") == 0
            || strcmp(&pThe_path[len - 9], "PATHS.TXT") == 0) {
        return;
    }
    EncodeFile(pThe_path);
}
