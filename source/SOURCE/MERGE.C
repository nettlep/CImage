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
  ±   [MERGE.C     ] - Graphic merging procedures                            ±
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

void  ColorMerge( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   Buffer, Resx, Resy, x, y;
IMAGE *Image1, *Image2, *Image3, *Merged;

   if (ParmCount < 3)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "MERGE" );
      return;
   }

// GET THE BUFFER

   if (ParmCount > 4)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 4)
   {
      if ((Buffer = FindFirstBuffer( )) == -1)
         return;

      printf( "[Buffer %d]\n", Buffer );
   }
   else
   {
      Buffer = atoi( Parms[4] );

      if( !ValidBuffer( Buffer ) )
         return;

      if( BufferList[Buffer].Used )
      {
         printf( "Buffer already in use\n" );
         return;
      }
   }

   free( BufferList[Buffer].Buffer );
   BufferList[Buffer].Used = 0;

// MERGE THE FILES

   Image1 = LATXCreateImage(2, 2);

   if (!Image1)
   {
      printf( "Unable to create temporary buffer space\n" );
      return;
   }

   Image2 = LATXCreateImage(2, 2);

   if (!Image2)
   {
      LATXDestroyImage( &Image1 );
      printf( "Unable to create temporary buffer space\n" );
      return;
   }

   Image3 = LATXCreateImage(2, 2);

   if (!Image3)
   {
      LATXDestroyImage( &Image1 );
      LATXDestroyImage( &Image2 );
      printf( "Unable to create temporary buffer space\n" );
      return;
   }

   if (LATXReadImage( Parms[1], &Image1 ) != LE_NONE)
   {
      printf( "Unable to read image file: %s\n", Parms[1] );
      LATXDestroyImage( &Image1 );
      LATXDestroyImage( &Image2 );
      LATXDestroyImage( &Image3 );
      return;
   }

   if (LATXReadImage( Parms[2], &Image2 ) != LE_NONE)
   {
      printf( "Unable to read image file: %s\n", Parms[2] );
      LATXDestroyImage( &Image1 );
      LATXDestroyImage( &Image2 );
      LATXDestroyImage( &Image3 );
      return;
   }

   if (LATXReadImage( Parms[3], &Image3 ) != LE_NONE)
   {
      printf( "Unable to read image file: %s\n", Parms[3] );
      LATXDestroyImage( &Image1 );
      LATXDestroyImage( &Image2 );
      LATXDestroyImage( &Image3 );
      return;
   }

   Resx = MIN (Image1->ResX, MIN( Image2->ResX, Image3->ResX ) );
   Resy = MIN (Image1->ResY, MIN( Image2->ResY, Image3->ResY ) );

   Merged = LATXCreateImage( Resx, Resy );

   if (!Merged)
   {
      printf( "Unable to allocate new buffer space\n" );
      LATXDestroyImage( &Image1 );
      LATXDestroyImage( &Image2 );
      LATXDestroyImage( &Image3 );
      return;
   }

   for( y = 0; y < Resy; y++ )
      for( x = 0; x < Resx; x++ )
      {
         Merged->Buffer[y*Merged->ResX*3+x*3+0] = Image1->Buffer[y*Image1->ResX*3+x*3+0];
         Merged->Buffer[y*Merged->ResX*3+x*3+1] = Image2->Buffer[y*Image2->ResX*3+x*3+1];
         Merged->Buffer[y*Merged->ResX*3+x*3+2] = Image3->Buffer[y*Image3->ResX*3+x*3+2];
         ShowPercent( Resy, y );
      }

   printf( "\n" );

   LATXDestroyImage( &Image1 );
   LATXDestroyImage( &Image2 );
   LATXDestroyImage( &Image3 );

   Merged->Used = 1;
   memcpy( &BufferList[Buffer], Merged, sizeof(IMAGE) );

   LATXDestroyImage( &Merged );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [MERGE.C     ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

