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
  ±   [CIMAGE.C    ] - Image processor startup and misc routines             ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <signal.h>
#include <dos.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

static   void  BreakHandler( int signo );
static   void  NullHandler( int signo );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

IMAGE          *BufferList;

VESAINFO       *VESAInfo;
VESAMODEINFO   *VESAModeInfo;
MEMINFO        MemInfoStruct;
int            VideoMode = _VRES256COLOR;
int            VESAEnable = 0;
int            VESAMode = 0x100;
long           VESAResX = 640;
long           VESAResY = 480;
long           VESACols = 256;
int            BIOSMode = 0x5F;
long           BIOSResX = 640;
long           BIOSResY = 480;
int            BIOSCols = 256;
long           VideoColors = 256;
int            ColorResolution = 64;
long           Exceptions = 0;
int            DebugMode = 0;
double         GammaCorrectionValue = 0.6;
char           ProgramPath[80];
int            BatchEcho = 1;
int            PercentSwitch = 1;
int            VESAReturns = 1;
int            BreakHit = 0;
char           FilterFileName[180] = {DEFAULT_FILTER_FILE};
char           PromptModifier[180] = {DEFAULT_PROMPT_MODIFIER};
VESAMODEINFO   *TempVESAModeInfo;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  main( int argc, char *argv[] )
{
int      Done = 0;
long     i;
char     *ptr, parms[MAX_PARMS][MAX_PARM_LENGTH];
union    REGS  inregs, outregs;
struct   SREGS sregs;

   LATXInitMem();

   strcat(parms[0], "AUTOEXEC");

   for (i = 1; i <= 9 && i < argc + 1; i++ )    // Create the batch file parms
       strcpy( parms[i], argv[i] );

   strcpy( ProgramPath, argv[0] );
   ptr = strrchr( ProgramPath, '\\' );
   *ptr = '\0';

   signal( SIGBREAK, BreakHandler );
   signal( SIGINT, BreakHandler );
   signal( SIGILL, NullHandler );
   signal( SIGSEGV, NullHandler );
   signal( SIGFPE, NullHandler );
   signal( SIGTERM, NullHandler );

   setbuf(stdout,NULL);

#ifndef REGISTERED
   {
      printf( "CImage v%d.%du -- Image Processor by Paul Nettle.\n", VERSIONMAJOR, VERSIONMINOR );
      printf( "Copyright 1993, 1994 Paul D. Nettle.  All Rights Reserved.\n\n\n" );

      printf( "If you use this program, please register it.\n\n\n" );
   }
#else
   {
      static char serialnum[] = {"Serial #:  xxxx-xxxx-xxxxxx\n"};
      printf( "CImage v%d.%dr -- Image Processor by Paul Nettle.\n", VERSIONMAJOR, VERSIONMINOR );
      printf( "Copyright 1993, 1994 Paul D. Nettle.  All Rights Reserved.\n\n" );
      printf( serialnum );
   }
#endif

   TempVESAModeInfo = LATXDMalloc(256);

   if (!TempVESAModeInfo)
   {
      printf( "Unable to allocate temporary 256 byte VESA mode information structure\n" );
      return;
   }

   VESAInfo = (VESAINFO *) LATXDMalloc(256);

   if (!VESAInfo)
   {
      printf( "Unable to allocate 256 byte VESA information structure\n" );
      return;
   }

   VESAModeInfo = (VESAMODEINFO *) LATXDMalloc(256);

   if (!VESAModeInfo)
   {
      printf( "Unable to allocate 256 byte VESA mode information structure\n" );
      return;
   }

   VESAEnable = GetVESAInformation( VESAMode, VESAInfo, VESAModeInfo );

   if (VESAEnable)
      printf( "VESA Extensions found - Enabling VESA capabilities\n" );

   inregs.w.ax = 0x0500;
   inregs.x.edi = FP_OFF(&MemInfoStruct);
   sregs.es = FP_SEG(&MemInfoStruct);
   sregs.ds = 0;
   sregs.fs = 0;
   sregs.gs = 0;

   int386x( DPMI_INT, &inregs, &outregs, &sregs );

   BufferList = malloc( MAX_BUFFERS * sizeof( IMAGE) );
  
   if (BufferList)
   {
      memset( BufferList, 0, MAX_BUFFERS * sizeof(IMAGE) );

      if (RunBatchFile( parms ) != 2)
      {
         while( !Done )
            Done = InputCommandLine( );
      }

      free( BufferList );
   }
   else
      printf( "Unable to allocate buffer space\n" );

   printf( "\n\nThank you for using CImage!\n\n" );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  NullHandler( int signo )
{
   signo = signo;

   signal( SIGILL, NullHandler );
   signal( SIGSEGV, NullHandler );
   signal( SIGFPE, NullHandler );
   signal( SIGTERM, NullHandler );
   Exceptions++;
   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  BreakHandler( int signo )
{
   signo = signo;

   signal( SIGBREAK, BreakHandler );
   signal( SIGINT, BreakHandler );
   BreakHit = 1;
   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [CIMAGE.C    ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
