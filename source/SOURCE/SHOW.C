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
  ±   [SHOW.C      ] - Routines to show buffers                              ±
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

static   CHR   ShowPalette[256*3];

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ShowBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
INT   x, y, i, RetCode;
IMAGE *Buffer;

   if (VideoColors < 256)
   {
      printf( "Your video mode MUST have at least 256 colors.\n" );
      return;
   }

   if (ParmCount > 1)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      if ((i = FindFirstUsedBuffer( )) == -1)
         return;

      printf( "[Buffer %d]\n", i );
      Buffer = &BufferList[i];
   }
   else
   {
      if (!ValidBuffer(atoi(Parms[1])))
         return;

      if (!BufferList[atoi(Parms[1])].Used)
      {
         printf( "Buffer not in use\n" );
         return;
      }

      Buffer = &BufferList[atoi(Parms[1])];
   }

   /* If it's got more than 256 colors, then we can just bang it up */

   if (VideoColors > 256)
   {
      if (SetMode( ShowPalette, VideoColors, VideoMode ))
         return;
          
      PlotVESAScreen( Buffer );

      GoodBeep( );
      if (!getch()) getch();

      ResetVideoMode( );

      return;
   }

   printf( "Reducing..." );
   LATXKillTree( &GlobOctTree );

   memset(GlobPalette,'\0',sizeof(GlobPalette));

   GlobSize = 0;                                    /* initialize variables */
   GlobReduceLevel = MAXDEPTH;
   GlobLeafLevel = GlobReduceLevel + 1;
   GlobOctTree = NULL;

   RetCode = LATXGenOctree(Buffer);

   printf( "Reducing...Done\n" );

   if (RetCode != LE_NONE)
   {
      printf( "Unable to calc colors\n" );
      return;
   }

   RetCode = 1;
   LATXInitPalette( GlobOctTree, &RetCode );

   for( i = 0; i < VideoColors; i++ )
   {
      ShowPalette[i*3+0] = GlobPalette[i].Red>>2;
      ShowPalette[i*3+1] = GlobPalette[i].Green>>2;
      ShowPalette[i*3+2] = GlobPalette[i].Blue>>2;
   }

   if (SetMode( ShowPalette, VideoColors, VideoMode ))
   {
      printf( "Unable to set the video mode\n" );
      return;
   }

   for( y = 0; y < Buffer->ResY; y++ )
   {
      if (kbhit())
      {
         if(!getch()) getch();
         break;
      }

      for( x = 0; x < Buffer->ResX; x++ )
         PlotPixel( x, y, LATXGetClosestColor(Buffer->Buffer[y * Buffer->ResX*3 + (x * 3) + 0],
                                              Buffer->Buffer[y * Buffer->ResX*3 + (x * 3) + 1],
                                              Buffer->Buffer[y * Buffer->ResX*3 + (x * 3) + 2]));
   }

   GoodBeep( );
   if (!getch()) getch();

   ResetVideoMode( );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [SHOW.C      ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
