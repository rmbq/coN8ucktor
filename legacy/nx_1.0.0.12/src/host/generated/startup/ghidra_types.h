/*
 * ghidra_types.h - type aliases used by Ghidra decompiler output.
 *
 * The files under src/<image>/generated/ are decompiler output, kept for
 * reference and navigation. They are not expected to compile as-is: Ghidra
 * emits pseudo-intrinsics (setBasePriority, DataSynchronizationBarrier, ...)
 * and unaff_/in_ register pseudo-variables. The hand-reconstructed modules
 * under src/host/core, src/host/comm and src/common are plain C.
 */
#ifndef GHIDRA_TYPES_H
#define GHIDRA_TYPES_H

#include <stdint.h>
#include <stdbool.h>

typedef uint8_t  undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef uint8_t  undefined;
typedef uint8_t  byte;
typedef uint16_t ushort;
typedef uint32_t uint;
typedef int64_t  longlong;
typedef uint64_t ulonglong;
typedef void (*code)(void);

#define CONCAT44(hi, lo) (((uint64_t)(uint32_t)(hi) << 32) | (uint32_t)(lo))
#define CONCAT13(a, b)   (((uint32_t)(uint8_t)(a) << 24) | ((uint32_t)(b) & 0xFFFFFFu))
#define CONCAT12(a, b)   (((uint32_t)(uint8_t)(a) << 16) | (uint16_t)(b))
#define LZCOUNT(x)       __builtin_clz(x)

#endif
