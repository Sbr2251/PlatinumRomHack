#ifndef POKEPLATINUM_GLOBAL_H
#define POKEPLATINUM_GLOBAL_H

#ifdef EXPLICIT_WCHAR_TYPEDEF
typedef unsigned short wchar_t;
#endif

#pragma ipa file
#define SDK_ARM9
#define SDK_TS
#define SDK_FINALROM
#define NNS_FINALROM
#define POKEPLATINUM_GENERATED_ENUM
#define POKEPLATINUM_REVISION 1
#define GAME_VERSION          VERSION_PLATINUM
#define GAME_LANGUAGE         ENGLISH
#include <nitro.h>
#pragma thumb on
#include <nnsys.h>
#include <stddef.h>
#include <string.h>

#include "global/assert.h"
#include "global/config.h" // MUST COME BEFORE ANY OTHER GAMEFREAK HEADERS
#include "global/pm_version.h"

#define NELEMS(a)                     (sizeof(a) / sizeof(*(a)))
#define XtOffset(pointer_type, field) ((unsigned int)&(((pointer_type)NULL)->field))
#define HI_HALF(i)                    (((i) >> 16) & 0xFFFF)
#define LO_HALF(i)                    ((i) & 0xFFFF)
#define HI_AND_LO(h, l)               (((h) << 16) | l)
#define max(x, y)                     ((x) > (y) ? (x) : (y))
#define min(x, y)                     ((x) < (y) ? (x) : (y))

#define ALIGN_4 __attribute__((aligned(4)))

typedef struct {
    int x;
    int y;
    int z;
} Vec32;

#endif // POKEPLATINUM_GLOBAL_H
