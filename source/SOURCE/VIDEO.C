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
  ±   [VIDEO.C     ] - Video mode routines...                                ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <dos.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   SetMode( CHR *Palette, long ColorCount, int Mode )
{
int   i;
union REGS InRegs, OutRegs;
   
   if (Mode == BIOS)
   {
      InRegs.w.ax = BIOSMode;
      LATXint86( 0x10, &InRegs, &OutRegs );
   }
   else if (Mode == VESA)
   {
      InRegs.w.ax = 0x4F02;
      InRegs.w.bx = VESAMode;
      LATXint86( 0x10, &InRegs, &OutRegs );

      if ((VESAReturns && OutRegs.w.ax != 0x4F) || OutRegs.h.al != 0x4F)
      {
         printf( "Unable to set VESA mode\n" );
         return 1;
      }

   }
   else
   {
      _setvideomode( Mode );
   }

   if (VideoColors == 256)
   {
      for( i = 0; i < ColorCount; i++ )
      {
         InRegs.h.ah = 0x10;
         InRegs.h.al = 0x10;
         InRegs.w.bx = i;
         InRegs.h.ch = Palette[i*3+1];
         InRegs.h.cl = Palette[i*3+2];
         InRegs.h.dh = Palette[i*3+0];
         LATXint86( 0x10, &InRegs, &OutRegs );
      }
   }

   return 0;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  PlotPixel( int x, int y, int RGBIndex )
{
short          CurrentWindow;
char           *ByteVideo;
static short   LastWindow = 999;
long           i;
union REGS     InRegs, OutRegs;

   if (VideoMode == BIOS)
   {
      if (x > BIOSResX || y > BIOSResY)
         return;

      InRegs.h.ah = 0x0c;
      InRegs.h.al = RGBIndex;
      InRegs.h.bh = 0;
      InRegs.w.cx = x;
      InRegs.w.dx = y;

      LATXint86( 0x10, &InRegs, &OutRegs );
   }
   else if (VideoMode == VESA)
   {
      if (x > VESAResX || y > VESAResY)
         return;

      switch (VESAModeInfo->MemoryModelType)
      {
         case PACKED:
            ByteVideo = MK_PROT( VESAModeInfo->WindowAStartSeg, 0);

            i = y * VESAModeInfo->BytesPerScanline + x * VESAModeInfo->BytesPerScanline / VESAModeInfo->ResX;

            CurrentWindow = i / (VESAModeInfo->WindowSizeK * 1024);

            if (CurrentWindow != LastWindow)
            {
               LastWindow = CurrentWindow;

               InRegs.h.ah = 0x4f;
               InRegs.h.al = 05;
               InRegs.h.bh = 0;
               InRegs.h.bl = 0;
               InRegs.w.dx = VESAModeInfo->WindowSizeK / VESAModeInfo->GranularityK * LastWindow;

               LATXint86( 0x10, &InRegs, &OutRegs );
            }

            if (LastWindow)
               i -= LastWindow * VESAModeInfo->WindowSizeK * 1024;

            if (i > 65535)
               return;

            ByteVideo[i] = RGBIndex;
            break;

         default:
            break;
      }
   }
   else
   {
      _setcolor( RGBIndex );
      _setpixel( x, y );
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ResetVideoMode( )
{
union REGS InRegs, OutRegs;

   if (VideoMode == BIOS)
   {
      InRegs.w.ax = 0x0003;
      LATXint86( 0x10, &InRegs, &OutRegs );
   }
   else if (VideoMode == VESA)
   {
      InRegs.w.ax = 0x0003;
      LATXint86( 0x10, &InRegs, &OutRegs );
   }
   else
   {
      _setvideomode( _DEFAULTMODE );
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [VIDEO.C     ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
