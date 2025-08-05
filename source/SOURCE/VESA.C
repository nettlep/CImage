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
  ±   [VESA.C      ] - VESA Mode routines...                                 ±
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

static   short AllVESAModes[] =
{
0x6A,                                           //  640 x  400 256 colors
0x100,                                          //  640 x  400 256 colors
0x101,                                          //  640 x  480 256 colors
0x102,                                          //  800 x  600  16 colors
0x103,                                          //  800 x  600 256 colors
0x104,                                          //  1024 x  768  16 colors
0x105,                                          //  1024 x  768 256 colors
0x106,                                          //  1280 x 1024  16 colors
0x107,                                          //  1280 x 1024 256 colors
0x108,                                          //  TEXT MODE...unusable
0x109,                                          //  TEXT MODE...unusable
0x10A,                                          //  TEXT MODE...unusable
0x10B,                                          //  TEXT MODE...unusable
0x10C,                                          //  TEXT MODE...unusable
0x10D,                                          //  320 x  200 32K colors
0x10E,                                          //  320 x  200 64K colors
0x10F,                                          //  320 x  200 16M colors
0x110,                                          //  640 x  480 32K colors
0x111,                                          //  640 x  480 64K colors
0x112,                                          //  640 x  480 16M colors
0x113,                                          //  800 x  600 32K colors
0x114,                                          //  800 x  600 64K colors
0x115,                                          //  800 x  600 16M colors
0x116,                                          //  1024 x  768 32K colors
0x117,                                          //  1024 x  768 64K colors
0x118,                                          //  1024 x  768 16M colors
0x119,                                          //  1280 x 1024 32K colors
0x11A,                                          //  1280 x 1024 64K colors
0x11B,                                          //  1280 x 1024 16M colors
-1                                              //  End of list
};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   GetVESAInformation(int Mode, VESAINFO *VESAInfo, VESAMODEINFO *VESAModeInfo )
{
union REGS     InRegs, OutRegs;
struct SREGS   SegRegs;

   InRegs.w.ax = 0x4F00;
   InRegs.w.di = PROT_OFF(VESAInfo);
   SegRegs.es = PROT_SEG(VESAInfo);
   SegRegs.ds = 0;
   SegRegs.gs = 0;
   SegRegs.fs = 0;
   LATXint86x( 0x10, &InRegs, &OutRegs, &SegRegs );

   if ((VESAReturns && OutRegs.w.ax != 0x4F) || OutRegs.h.al != 0x4F)
      return 0;
   else
      if (VESAInfo->Signature[0] != 'V' ||
          VESAInfo->Signature[1] != 'E' ||
          VESAInfo->Signature[2] != 'S' ||
          VESAInfo->Signature[3] != 'A' )
         return 0;

   InRegs.w.ax = 0x4F01;
   InRegs.w.cx = Mode;
   InRegs.w.di = PROT_OFF( VESAModeInfo );
   SegRegs.es = PROT_SEG( VESAModeInfo );
   SegRegs.ds = 0;
   SegRegs.fs = 0;
   SegRegs.gs = 0;
   LATXint86x( 0x10, &InRegs, &OutRegs, &SegRegs );

   if ((VESAReturns && OutRegs.w.ax != 0x4F) || OutRegs.h.al != 0x4F)
      return 0;

   return 1;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   TestVESAMode(int Mode)
{
union  REGS    InRegs, OutRegs;
struct SREGS   SegRegs;

   InRegs.w.ax = 0x4F01;
   InRegs.w.cx = Mode;
   InRegs.w.di = PROT_OFF( TempVESAModeInfo );
   SegRegs.es = PROT_SEG( TempVESAModeInfo );
   SegRegs.ds = 0;
   SegRegs.fs = 0;
   SegRegs.gs = 0;
   LATXint86x( 0x10, &InRegs, &OutRegs, &SegRegs );

   if ((VESAReturns && OutRegs.w.ax != 0x4F) || OutRegs.h.al != 0x4F)
   {
      printf( "Unable to get information on mode %Xh.\n", Mode );
      return 0;
   }

   if ((1 << (TempVESAModeInfo->BitsPerPixel)) < 256)
   {
      printf( "The selected video mode MUST have at least 256 colors.\n" );
      return 0;
   }

   return 1;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ListVESAModes( )
{
int   i, j;
short *Modes;

   Modes = RTOP( VESAInfo->ModeList );

   printf( "Available modes are marked with an asterisk (*):\n" );

   for( i = 0; AllVESAModes[i] != -1; i++ )
   {
      if (i && !(i%20))
         {printf( "- MORE -\r" ); if (!getch()) getch();}

      for( j = 0; Modes[j] != -1; j++ )
      {
         if (Modes[j] == AllVESAModes[i])
         {
            break;
         }
      }

      if (Modes[j] != -1)
         printf( "   * " );
      else
         printf( "     " );

      switch( AllVESAModes[i] )
      {
         case 0x6A:
            printf( " 6Ah -  800 x  600  16 colors\n" );
            break;

         case 0x100:
            printf( "100h -  640 x  400 256 colors\n" );
            break;

         case 0x101:
            printf( "101h -  640 x  480 256 colors\n" );
            break;

         case 0x102:
            printf( "102h -  800 x  600  16 colors\n" );
            break;

         case 0x103:
            printf( "103h -  800 x  600 256 colors\n" );
            break;

         case 0x104:
            printf( "104h - 1024 x  768  16 colors\n" );
            break;

         case 0x105:
            printf( "105h - 1024 x  768 256 colors\n" );
            break;

         case 0x106:
            printf( "106h - 1280 x 1024  16 colors\n" );
            break;

         case 0x107:
            printf( "107h - 1280 x 1024 256 colors\n" );
            break;

         case 0x108:
            printf( "108h - TEXT MODE...unusable\n" );
            break;

         case 0x109:
            printf( "109h - TEXT MODE...unusable\n" );
            break;

         case 0x10A:
            printf( "10Ah - TEXT MODE...unusable\n" );
            break;

         case 0x10B:
            printf( "10Bh - TEXT MODE...unusable\n" );
            break;

         case 0x10C:
            printf( "10Ch - TEXT MODE...unusable\n" );
            break;

         case 0x10D:
            printf( "10Dh -  320 x  200 32K colors\n" );
            break;

         case 0x10E:
            printf( "10Eh -  320 x  200 64K colors\n" );
            break;

         case 0x10F:
            printf( "10Fh -  320 x  200 16M colors\n" );
            break;

         case 0x110:
            printf( "110h -  640 x  480 32K colors\n" );
            break;

         case 0x111:
            printf( "111h -  640 x  480 64K colors\n" );
            break;

         case 0x112:
            printf( "112h -  640 x  480 16M colors\n" );
            break;

         case 0x113:
            printf( "113h -  800 x  600 32K colors\n" );
            break;

         case 0x114:
            printf( "114h -  800 x  600 64K colors\n" );
            break;

         case 0x115:
            printf( "115h -  800 x  600 16M colors\n" );
            break;

         case 0x116:
            printf( "116h - 1024 x  768 32K colors\n" );
            break;

         case 0x117:
            printf( "117h - 1024 x  768 64K colors\n" );
            break;

         case 0x118:
            printf( "118h - 1024 x  768 16M colors\n" );
            break;

         case 0x119:
            printf( "119h - 1280 x 1024 32K colors\n" );
            break;

         case 0x11A:
            printf( "11Ah - 1280 x 1024 64K colors\n" );
            break;

         case 0x11B:
            printf( "11Bh - 1280 x 1024 16M colors\n" );
            break;

         default:
            printf( "%3Xh - Unknown mode\n", Modes[i] );
            break;
      }
   }

   printf( "\n" );
   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ListVESAModeInfo( )
{
   printf( "Current Settings:\n\n" );
   printf( "         VESA version:  %d.%d\n", VESAInfo->Version >> 8, VESAInfo->Version & 0xff );
   printf( "             OEM name:  %s\n", MK_PROT(REAL_SEG(VESAInfo->OEMName), REAL_OFF(VESAInfo->OEMName)) );

   printf( "      VESA video mode:  %Xh (%d)\n", VESAMode, VESAMode );
   printf( "           Resolution:  %dx%d\n", VESAModeInfo->ResX, VESAModeInfo->ResY );
   printf( "   Displayable colors:  %ld (%d Bits per pixel)\n",(long) (1 << VESAModeInfo->BitsPerPixel), VESAModeInfo->BitsPerPixel);
   printf( "      Mode attributes:  ");

   if (VESAModeInfo->ModeAttr & 1) printf( "[Supported]" );
      else printf( "[Not Supported]" );

   if (VESAModeInfo->ModeAttr & 4) printf( " [BIOS Output]" );
      else printf( " [No BIOS Output]" );
 
   if (VESAModeInfo->ModeAttr & 8) printf( " [Color]" );
      else printf( " [Monochrome]" );

   if (VESAModeInfo->ModeAttr & 16) printf( " [Graphics]\n" );
      else printf( " [Text]\n" );

   printf( "  Window A attributes:  " );

   if (VESAModeInfo->WindowAAttr & 1) printf( "[Supported]" );
      else printf( "[Not Supported]" );

   if (VESAModeInfo->WindowAAttr & 2) printf( " [Readable]" );

   if (VESAModeInfo->WindowAAttr & 4) printf( " [Writable]" );

   printf( "\n" );

   printf( "  Window B attributes:  " );

   if (VESAModeInfo->WindowBAttr & 1) printf( "[Supported]" );
      else printf( "[Not Supported]" );

   if (VESAModeInfo->WindowBAttr & 2) printf( " [Readable]" );

   if (VESAModeInfo->WindowBAttr & 4) printf( " [Writable]\n" );

   printf( "\n" );

   if ((VESAModeInfo->WindowAAttr & 1) || (VESAModeInfo->WindowBAttr & 1))
   {
      printf( " Granularity/Win size:  %dK/%dK\n", VESAModeInfo->GranularityK, VESAModeInfo->WindowSizeK);
      printf( "  Window segments A/B:  %04Xh/%04Xh\n", VESAModeInfo->WindowAStartSeg, VESAModeInfo->WindowBStartSeg);
      printf( " Window pos. function:  %04X:%04Xh\n", REAL_SEG(VESAModeInfo->WindowPosFunc), REAL_OFF(VESAModeInfo->WindowPosFunc));
   }

   printf( "   Bytes per scanline:  %d\n", VESAModeInfo->BytesPerScanline);

   printf( "       Character size:  %dx%d\n", VESAModeInfo->CharWidth, VESAModeInfo->CharHeight);

   printf( "   # of memory planes:  %d\n", VESAModeInfo->MemoryPlanes);

   printf( "      Number of banks:  %d\n", VESAModeInfo->NumberOfBanks);

   printf( "    Memory model type:  ");

   if (VESAModeInfo->MemoryModelType == 0) printf( "Text\n" );
   else if (VESAModeInfo->MemoryModelType == CGA) printf( "CGA\n" );
   else if (VESAModeInfo->MemoryModelType == HERC) printf( "Hercules\n" );
   else if (VESAModeInfo->MemoryModelType == PLANE4) printf( "4-plane planar\n" );
   else if (VESAModeInfo->MemoryModelType == PACKED) printf( "Packed pixel\n" );
   else if (VESAModeInfo->MemoryModelType == NONCHAIN) printf( "Non-chain 4, 256 color\n" );
   else if (VESAModeInfo->MemoryModelType == YUV) printf( "YUV\n" );
   else if (VESAModeInfo->MemoryModelType == DIRECT) printf( "Direct color\n" );
   else printf( "Unknown (%Xh)\n", VESAModeInfo->MemoryModelType );

   printf( "            Bank size:  %dK\n", VESAModeInfo->BankSizeK);
   printf( "          Image pages:  %d\n", VESAModeInfo->ImagePages);

   printf( "   Red size/field pos:  %d/%d\n", VESAModeInfo->RedMaskSize, VESAModeInfo->RedFieldSize);
   printf( " Green size/field pos:  %d/%d\n", VESAModeInfo->GreenMaskSize, VESAModeInfo->GreenFieldSize);
   printf( "  Blue size/field pos:  %d/%d\n", VESAModeInfo->BlueMaskSize, VESAModeInfo->BlueFieldSize);

   printf( "    Direct color mode:  " );

   if (VESAModeInfo->DirectColorModeInfo & 1) printf( "[Color ramp programmable]" );
   else printf( "[Color ramp fixed]" );

   if (VESAModeInfo->DirectColorModeInfo & 2) printf( " [Bits are RESERVED]\n" );
   else printf( " [Bits are usable]\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  PlotVESAScreen( IMAGE *Buffer )
{
int            x, y, rx, ry;
short          *Video, CurrentWindow, LastWindow = 999;
char           *Video3;
long           VideoIndex, BufferIndex;
union REGS     InRegs, OutRegs;
struct SREGS   SegRegs;

   rx = MIN(Buffer->ResX, VESAModeInfo->ResX);
   ry = MIN(Buffer->ResY, VESAModeInfo->ResY);

   switch (VESAModeInfo->MemoryModelType)
   {
      case YUV:
         Video = MK_PROT( VESAModeInfo->WindowAStartSeg, 0);
         Video3 = MK_PROT( VESAModeInfo->WindowAStartSeg, 0);

         for( y = 0; y < ry; y++ )
         {
            VideoIndex = y * VESAModeInfo->BytesPerScanline;
            BufferIndex = y * Buffer->ResX * 3;

            for( x = 0; x < rx; x++ )
            {

               if (VideoColors == 16777216)
                  CurrentWindow = (VideoIndex+x*3) / (VESAModeInfo->WindowSizeK * 1024);
               else
                  CurrentWindow = (VideoIndex+x*2) / (VESAModeInfo->WindowSizeK * 1024);

               if (CurrentWindow != LastWindow)
               {
                  LastWindow = CurrentWindow;

                  InRegs.w.ax = 0x4F05;
                  InRegs.w.bx = 0;
                  InRegs.w.dx = VESAModeInfo->WindowSizeK / VESAModeInfo->GranularityK * LastWindow;
                  SegRegs.es = 0;
                  SegRegs.ds = 0;
                  SegRegs.fs = 0;
                  SegRegs.gs = 0;
                  LATXint86x( 0x10, &InRegs, &OutRegs, &SegRegs );

                  if ((VESAReturns && OutRegs.w.ax != 0x4F) || OutRegs.h.al != 0x4F)
                     return;
               }

               if (VideoColors == 32768)
               {
                  if (LastWindow)
                     Video[VideoIndex/2 + x - LastWindow * VESAModeInfo->WindowSizeK * 1024 / 2] =
                        (Buffer->Buffer[BufferIndex+x*3+2]>>3) +
                        ((Buffer->Buffer[BufferIndex+x*3+1]>>3)<<5) +
                        ((Buffer->Buffer[BufferIndex+x*3+0]>>3)<<10);
                  else
                     Video[(VideoIndex/2)+x] =
                        (Buffer->Buffer[BufferIndex+x*3+2]>>3) +
                        ((Buffer->Buffer[BufferIndex+x*3+1]>>3)<<5) +
                        ((Buffer->Buffer[BufferIndex+x*3+0]>>3)<<10);
               }
               else if (VideoColors == 65536)
               {
                  if (LastWindow)
                     Video[VideoIndex/2 + x - LastWindow * VESAModeInfo->WindowSizeK * 1024 / 2] =
                        (Buffer->Buffer[BufferIndex+x*3+2]>>3) +
                        ((Buffer->Buffer[BufferIndex+x*3+1]>>2)<<5) +
                        ((Buffer->Buffer[BufferIndex+x*3+0]>>3)<<11);
                  else
                     Video[(VideoIndex/2)+x] =
                        (Buffer->Buffer[BufferIndex+x*3+2]>>3) +
                        ((Buffer->Buffer[BufferIndex+x*3+1]>>2)<<5) +
                        ((Buffer->Buffer[BufferIndex+x*3+0]>>3)<<11);
               }
               else if (VideoColors == 16777216)
               {
                  if (LastWindow)
                  {
                     Video3[VideoIndex + x*3 - LastWindow * VESAModeInfo->WindowSizeK * 1024 + 0] =
                        (Buffer->Buffer[BufferIndex+x*3+2]);
                     Video3[VideoIndex + x*3 - LastWindow * VESAModeInfo->WindowSizeK * 1024 + 1] =
                        (Buffer->Buffer[BufferIndex+x*3+1]);
                     Video3[VideoIndex + x*3 - LastWindow * VESAModeInfo->WindowSizeK * 1024 + 2] =
                        (Buffer->Buffer[BufferIndex+x*3+0]);
                  }
                  else
                  {
                     Video3[VideoIndex+x*3+0] = (Buffer->Buffer[BufferIndex+x*3+2]);
                     Video3[VideoIndex+x*3+1] = (Buffer->Buffer[BufferIndex+x*3+1]);
                     Video3[VideoIndex+x*3+2] = (Buffer->Buffer[BufferIndex+x*3+0]);
                  }
               }
               else
               {
                  return;
               }
            }
         }

         break;

      default:
         break;
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [VESA.C      ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
