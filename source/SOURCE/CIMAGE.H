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
  ±   [CIMAGE.H    ] - Image Processor header file                           ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <graph.h>
#include <i86.h>

#include "latex.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct MEMORY_INFORMATION
{
   int   LargestAvailBlock;
   int   unused0;
   int   unused1;
   int   unused2;
   int   unused3;
   int   unused4;
   int   unused5;
   int   unused6;
   int   PagingFileSize;
   char  reserved[12];
} MEMINFO;

typedef struct VESA_STRUCT
{
   char     Signature[4];
   short    Version;
   char     *OEMName;
   char     Capabilities[4];
   short    *ModeList;
   char     Reserved[238];
} VESAINFO;

typedef struct VESA_MODE_STRUCT
{
   unsigned short ModeAttr;
   unsigned char  WindowAAttr;
   unsigned char  WindowBAttr;
   unsigned short GranularityK;
   unsigned short WindowSizeK;
   unsigned short WindowAStartSeg;
   unsigned short WindowBStartSeg;
   unsigned long  WindowPosFunc;
   unsigned short BytesPerScanline;

// Formerly Optional Informaion

   unsigned short ResX;
   unsigned short ResY;
   unsigned char  CharWidth;
   unsigned char  CharHeight;
   unsigned char  MemoryPlanes;
   unsigned char  BitsPerPixel;
   unsigned char  NumberOfBanks;
   unsigned char  MemoryModelType;
   unsigned char  BankSizeK;
   unsigned char  ImagePages;
   unsigned char  reserved01;

// New Direct Color Fields

   unsigned char  RedMaskSize;
   unsigned char  RedFieldSize;
   unsigned char  GreenMaskSize;
   unsigned char  GreenFieldSize;
   unsigned char  BlueMaskSize;
   unsigned char  BlueFieldSize;
   unsigned char  ReservedMaskSize;
   unsigned char  ReservedMaskPosition;
   unsigned char  DirectColorModeInfo;
   unsigned char  reserved02[216];
} VESAMODEINFO;

typedef struct VAR_LIST
{
   char  *Name;
   char  *Value;
   struct VAR_LIST *Next;
} VARL;

typedef struct MAC_LIST
{
   char  *Macro;
   char  *Value;
   struct MAC_LIST *Next;
} MACL;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define  VERSIONMAJOR   3
#define  VERSIONMINOR   14

#define  OUT_OF_MEMORY   (-10)
#define  BAD_CODE_SIZE   (-20)
#define  READ_ERROR      (-1)
#define  WRITE_ERROR     (-2)
#define  OPEN_ERROR      (-3)
#define  CREATE_ERROR    (-4)

#define  MAX_BUFFERS 1000

#define  MONO  0
#define  COLOR 1

#define  MAX_PARMS         100
#define  MAX_PARM_LENGTH   80

#define  PARM_SIZE 255

#define  RED   1
#define  GREEN 2
#define  BLUE  3

#define  DEFAULT_FILTER_FILE  "CIMAGE.FLT"
#define  DEFAULT_HELP_FILE    "CIMAGE.HLP"

#define  DEFAULT_PROMPT_MODIFIER "_"

#define  SHIFT_VALUE    18
#define  PLASMA_COLORS 256

#define  BIOS 0xFFFF
#define  VESA 0xFFFE

#define  CGA      1
#define  HERC     2
#define  PLANE4   3
#define  PACKED   4
#define  NONCHAIN 5
#define  YUV      6
#define  DIRECT   7

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define SetPixel( x, y, c )                                     \
{                                                               \
   if (x < Buffer->ResX && y < Buffer->ResY)      \
   {                                                            \
      Buffer->Buffer[y*Buffer->ResX*3+x*3+0] = c & 0xff; \
      Buffer->Buffer[y*Buffer->ResX*3+x*3+1] = c & 0xff; \
      Buffer->Buffer[y*Buffer->ResX*3+x*3+2] = c & 0xff; \
   }                                                            \
}

#define GetPixel( x, y )         (Buffer->Buffer[y*Buffer->ResX*3+x*3+0])

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

extern   IMAGE          *BufferList;
extern   VESAINFO       *VESAInfo;
extern   VESAMODEINFO   *VESAModeInfo;
extern   MEMINFO        MemInfoStruct;
extern   int            VideoMode;
extern   int            VESAEnable;
extern   int            VESAMode;
extern   long           VESAResX;
extern   long           VESAResY;
extern   long           VESACols;
extern   int            BIOSMode;
extern   long           BIOSResX;
extern   long           BIOSResY;
extern   int            BIOSCols;
extern   int            ColorResolution;
extern   long           VideoColors;
extern   long           Exceptions;
extern   VARL           VarList;
extern   int            DebugMode;
extern   double         GammaCorrectionValue;
extern   char           ProgramPath[80];
extern   int            BatchEcho;
extern   int            PercentSwitch;
extern   int            VESAReturns;
extern   int            BreakHit;
extern   char           FilterFileName[180];
extern   char           PromptModifier[180];
extern   VESAMODEINFO   *TempVESAModeInfo;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// ARITH.C

void  Add( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Subtract( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Multiply( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Divide( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// BUFF.C

int   FindFirstBuffer( void );
int   FindFirstUsedBuffer( void );
void  FreeBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
int   ValidBuffer( int Buffer );
void  FlipBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  CopyBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// COLORS.C

void  ColorOverlays( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Binarize( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  FillColor( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  GammaCorrection( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Normalize( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Grayscale( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Negate( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Brighten( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Darken( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// CONV.C

void  Convolution( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  ListConvolutions( void );
int   ReadLine( char *Line, void *FilePointer );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// FILTER.C

void  Noise( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Pixelize( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// HELP.C

void  ShowHelp(char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount);
void  InternalHelp( char *Topic );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// INPUT.C

int   InputCommandLine( void );
void  UnBuildParameters( char *String, char Parms[MAX_PARMS][MAX_PARM_LENGTH] );
int   CountParms( char Parms[MAX_PARMS][MAX_PARM_LENGTH] );
void  BuildParameters( char *String, char Parms[MAX_PARMS][MAX_PARM_LENGTH] );
int   RunBatchFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH] );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// LOADSAVE.C

void  LoadGraphicFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SaveGraphicFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  MakeFadeImage( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// MACROS.C

void  MacroSet( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
char *GetMacro( char *VariableName );
void  BreakOutMacros( char Parms[MAX_PARMS][MAX_PARM_LENGTH] );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// MERGE.C

void  ColorMerge( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// MISC.C

void  ShowPercent( long Range, long Current );
void  ListBuffers( void );
void  DosCommand( char Parms[MAX_PARMS][MAX_PARM_LENGTH] );
void  DosCommand2( char Parms[MAX_PARMS][MAX_PARM_LENGTH] );
void  AvailableMemory( void );
void  GoodBeep( void );
void  BadBeep( void );
int   BatchAsk( char Parms[MAX_PARMS][MAX_PARM_LENGTH] );
void  Pause( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  Echo( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// PLASMA.C

void  Plasma( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// RESAMPLE.C

void	Resample( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void	resampleSpan( unsigned short dWidth, unsigned char *dst, unsigned short sWidth, unsigned char *src );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// SHOW.C

void  ShowBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// TERRAIN.C

void  SaveTerrain( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// VALS.C

void  SetModeVal( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetGammaCorrection( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetColorCount( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetColorMode( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetColorDiff( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetColorRes( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetBIOSInfo( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetVESAInfo( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetPercent( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetVesaReturns( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetFilterFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
void  SetPromptModifier( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// VAR.C

void  VariableSet( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );
char *GetVariable( char *VariableName );
void  BreakOutVars( char *String );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// VESA.C

void  PlotVESAScreen( IMAGE *Buffer );
int   GetVESAInformation(int Mode, VESAINFO *VESAInfo, VESAMODEINFO *VESAModeInfo );
int   TestVESAMode(int Mode);
void  ListVESAModes( void );
void  ListVESAModeInfo( void );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// VIDEO.C

int   SetMode( CHR *Palette, long ColorCount, int Mode );
void  PlotPixel( int x, int y, int RGBIndex );
void  ResetVideoMode( void );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [CIMAGE.H    ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
