// Originally released under a custom license.
// This historical re-release is provided under the MIT License.
// See the LICENSE file in the repo root for details.
//
// https://github.com/nettlep
//
/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±                                                                          ±
  ±   Copyright (c) 1994 Paul D. Nettle.  All Rights Reserved.               ±
  ±                                                                          ±
  ±   [LATMACRO.H  ] - Macros for the LATEX library                          ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

// Min/Max stuff

#define  MAX(A,B)             ((A) > (B) ? (A) : (B))
#define  MIN(A,B)             ((A) < (B) ? (A) : (B))

// Absolute

#define  ABS(val)             ((val) >= 0 ? (val):(-val))

// Quick in-line swaps

#define  SWAP_INTS(A,B,C)     {C=A;A=B;B=C;}
#define  SWAP_FLTS(A,B,C)     {C=A;A=B;B=C;}
#define  SWAP_FXDS(A,B,C)     {C=A;A=B;B=C;}

// Video stuff

#define  WAIT_FOR_VB          while ((inp(LATXGlobals.Port3x4+6) & 0x08))

// Simple random

#define  RANDOM(r)            (rand() / (RAND_MAX / (r)))

// Clipping

#define  CEILING(Val,Hi)      ((Val) > (Hi) ? (Hi):(Val))
#define  FLOOR(Val,Lo)        ((Val) < (Lo) ? (Lo):(Val))

// if this changes so do the asm files...
// Fixed point conversion -- high precision (16.16)

#define  FIXED_ONE            (0x10000)

#define  FLT_TO_FXD(Val)      ((FXD)((Val) * 65536.0))
#define  INT_TO_FXD(Val)      ((FXD)((Val) << 16))
#define  FXD_TO_FLT(Val)      ((FLT)((Val) / 65536.0))
#define  FXD_TO_INT(Val)      ((INT)((Val) >> 16))
#define  ROUND_FXD_TO_INT(x)  (((x) + 0x8000) >> 16)

// if this changes so do the asm files...
// Fixed point conversion -- low precision (24.8)

#define  LFIXED_ONE           (0x100)

#define  FXD_TO_LFX(Val)      ((Val) >> 8)
#define  LFX_TO_FXD(Val)      ((Val) << 8)

#define  FLT_TO_LFX(Val)      ((FXD)((Val) * 256.0))
#define  INT_TO_LFX(Val)      ((FXD)((Val) << 8))
#define  LFX_TO_FLT(Val)      ((FLT)((Val) / 256.0))
#define  LFX_TO_INT(Val)      ((INT)((Val) >> 8))
#define  ROUND_LFX_TO_INT(x)  (((x) + 0x80) >> 8)

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define  LATXVectorFromPoints( Point1, Point2, Vector ) \
   Vector.dx = Point2.x - Point1.x;\
   Vector.dy = Point2.y - Point1.y;\
   Vector.dz = Point2.z - Point1.z;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define  LATXMalloc( Size )            _LATXMalloc( Size, __FILE__, __LINE__ )
#define  LATXRealloc( Address, Size )  _LATXRealloc( Address, Size, __FILE__, __LINE__ )

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define  LATXLogError( code, notes )   _LATXLogError( __FILE__, __LINE__, code, notes )
#define  LATXFatalError( code, notes ) _LATXFatalError( __FILE__, __LINE__, code, notes )
#define  CHECK_INIT                    (LATXGlobals.InitFlag == INIT_VAL)

#ifdef RELEASE
#define  Verify(x)                     if (x)  {}
#else
#define  Verify(x)                     if (!x) {LATXFatalError( LE_VFAIL, "An internal `Verify' has failed" );}
#endif

#ifdef RELEASE
#define  Assert(x)
#else
#define  Assert(x)                     if (!x) {LATXFatalError( LE_AFAIL, "An internal `Assert' has failed" );}
#endif

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

// ----------------------------------------------------------------------
// Many thanks to an unknown author for the following routines (#pragmas)
// ----------------------------------------------------------------------

FXD LFixedMul(FXD num1, FXD num2);
FXD LFixedDiv(FXD numer, FXD denom);            // No rounding!
FXD FixedMul(FXD num1, FXD num2);
FXD FixedDiv(FXD numer, FXD denom);             // No rounding!
FXD FixedSquare(FXD n);
FXD OneOver(FXD n);
FXD FixedSqrtLP(FXD n);                         // Low  Precision (8.8)
FXD FixedSqrtHP(FXD n);                         // High Precision (8.16)
INT FastSqrt( INT Value );                      // Non-fixed point integer sqrt

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

//CALCULATE A VECTOR LENGTH

#define  LATXVectorLength(V)  FixedSqrtHP(LATXDotProductOfVector(V))

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#pragma aux FixedMul =     \
   "imul edx"              \
   "add eax, 8000h"        \
   "adc edx, 0"            \
   "shrd eax, edx, 16"     \
   parm caller [eax] [edx] \
   value [eax]             \
   modify [eax edx];

#pragma aux FixedDiv =     \
   "xor eax, eax"          \
   "shrd eax, edx, 16"     \
   "sar edx, 16"           \
   "idiv ebx"              \
   parm caller [edx] [ebx] \
   value [eax]             \
   modify [eax ebx edx];

#pragma aux LFixedMul =    \
   "imul edx"              \
   "add eax, 80h"          \
   "adc edx, 0"            \
   "shrd eax, edx, 8"      \
   parm caller [eax] [edx] \
   value [eax]             \
   modify [eax edx];

#pragma aux LFixedDiv =    \
   "xor eax, eax"          \
   "shrd eax, edx, 24"     \
   "sar edx, 24"           \
   "idiv ebx"              \
   parm caller [edx] [ebx] \
   value [eax]             \
   modify [eax ebx edx];

// This is faster than using FixedMul for squares
#pragma aux FixedSquare =  \
   "imul eax"              \
   "add eax, 8000h"        \
   "adc edx, 0"            \
   "shrd eax, edx, 16"     \
   parm caller [eax]       \
   value [eax]             \
   modify [eax edx];

// This is faster than using FixedDiv
#pragma aux OneOver =      \
   "xor eax, eax"          \
   "mov edx, 1"            \
   "idiv ebx"              \
   parm caller [ebx]       \
   value [eax]             \
   modify [eax ebx edx];

#pragma aux FixedSqrtLP =           \
   "         xor eax, eax"          \
   "         mov ebx, 40000000h"    \
   "sqrtLP1: mov edx, ecx"          \
   "         sub edx, ebx"          \
   "         jl  sqrtLP2"           \
   "         sub edx, eax"          \
   "         jl  sqrtLP2"           \
   "         mov ecx,edx"           \
   "         shr eax, 1"            \
   "         or  eax, ebx"          \
   "         shr ebx, 2"            \
   "         jnz sqrtLP1"           \
   "         shl eax, 8"            \
   "         jmp sqrtLP3"           \
   "sqrtLP2: shr eax, 1"            \
   "         shr ebx, 2"            \
   "         jnz sqrtLP1"           \
   "         shl eax, 8"            \
   "sqrtLP3: nop"                   \
   parm caller [ecx]                \
   value [eax]                      \
   modify [eax ebx ecx edx];

#pragma aux FixedSqrtHP =           \
   "         xor eax, eax"          \
   "         mov ebx, 40000000h"    \
   "sqrtHP1: mov edx, ecx"          \
   "         sub edx, ebx"          \
   "         jb  sqrtHP2"           \
   "         sub edx, eax"          \
   "         jb  sqrtHP2"           \
   "         mov ecx,edx"           \
   "         shr eax, 1"            \
   "         or  eax, ebx"          \
   "         shr ebx, 2"            \
   "         jnz sqrtHP1"           \
   "         jz  sqrtHP5"           \
   "sqrtHP2: shr eax, 1"            \
   "         shr ebx, 2"            \
   "         jnz sqrtHP1"           \
   "sqrtHP5: mov ebx, 00004000h"    \
   "         shl eax, 16"           \
   "         shl ecx, 16"           \
   "sqrtHP3: mov edx, ecx"          \
   "         sub edx, ebx"          \
   "         jb  sqrtHP4"           \
   "         sub edx, eax"          \
   "         jb  sqrtHP4"           \
   "         mov ecx, edx"          \
   "         shr eax, 1"            \
   "         or  eax, ebx"          \
   "         shr ebx, 2"            \
   "         jnz sqrtHP3"           \
   "         jmp sqrtHP6"           \
   "sqrtHP4: shr eax, 1"            \
   "         shr ebx, 2"            \
   "         jnz sqrtHP3"           \
   "sqrtHP6: nop"                   \
   parm caller [ecx]                \
   value [eax]                      \
   modify [eax ebx ecx edx];

#pragma aux FastSqrt =              \
   "         mov ecx,16"            \
   "         xor ebx,ebx"           \
   "         xor edx,edx"           \
   "SqrtLoop:"                      \
   "	       adc eax,eax"           \
   "	       adc ebx,ebx"           \
   "	       adc eax,eax"           \
   "	       adc ebx,ebx"           \
   "         shl edx,2"             \
   "         inc edx"               \
   "         cmp edx,ebx"           \
   "         jg  short Sqrt_00"     \
   "         sub ebx,edx"           \
   "         inc edx"               \
   "Sqrt_00:"                       \
   "         shr edx,1"             \
   "         dec ecx"               \
   "         jne short SqrtLoop"    \
   "         mov eax,edx"           \
   "         and eax,0ffffh"        \
    parm caller [eax]               \
    value [eax]                     \
    modify [eax ebx ecx edx];

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [LATMACRO.H  ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
