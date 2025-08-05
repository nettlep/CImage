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
  ±   [LOADSAVE.C  ] - Routines for loading/saving images                    ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  LoadGraphicFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   Buffer, RetCode;
IMAGE *TempImage;

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "LOAD" );
      return;
   }

// GET THE BUFFER

   if (ParmCount > 2)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      if ((Buffer = FindFirstBuffer( )) == -1)
         return;

      printf( "[Buffer %d]\n", Buffer );
   }
   else
   {
      Buffer = atoi( Parms[2] );

      if( !ValidBuffer( Buffer ) )
         return;

      if( BufferList[Buffer].Used )
      {
         printf( "Buffer already in use\n" );
         return;
      }
   }

// LOAD THE FILE

   TempImage = LATXCreateImage( 1, 1 );

   RetCode = LATXReadImage( Parms[1], &TempImage );

   if (RetCode != LE_NONE)
   {
      printf( "Unable to load image:  %s\n", LATXGetErrorString( RetCode ) );
      LATXDestroyImage( &TempImage );
   }
   else
   {
      TempImage->Used = 1;
      memcpy( &BufferList[Buffer], TempImage, sizeof(IMAGE) );
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SaveGraphicFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   Buffer, RetCode;

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "SAVE" );
      return;
   }

// GET THE BUFFER

   if (ParmCount > 2)
      printf( "[ingnoring extra parameters]\n" );

   Buffer = atoi( Parms[1] );

   if( !ValidBuffer( Buffer ) )
      return;

   if( !BufferList[Buffer].Used )
   {
      printf( "Buffer doesn't exist\n" );
      return;
   }

   RetCode = LATXWriteImage( Parms[2], &BufferList[Buffer], TOP_DOWN );

   if (RetCode != LE_NONE)
      printf( "Unable to save image:  %s\n", LATXGetErrorString( RetCode ) );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  MakeFadeImage( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   x, y, Red, Green, Blue, Direction = 100000, Buffer = 100000, resx, resy;
float val;
IMAGE *Buff;

   if (ParmCount < 3)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "FADE" );
      return;
   }

   if (ParmCount > 7)
      printf( "[ingnoring extra parameters]\n" );

   resx = atoi( Parms[1] );
   if (resx < 0)
   {
      printf( "Invalid X resolution (%s)\n", Parms[1] );
      InternalHelp( "FADE" );
      return;
   }

   resy = atoi( Parms[2] );
   if (resy < 0)
   {
      printf( "Invalid Y resolution (%s)\n", Parms[2] );
      InternalHelp( "FADE" );
      return;
   }

   if (!strcmp( Parms[3], "1") || !strcmp( Parms[3], "0"))
      Red = atoi( Parms[3] );
   else
   {
      printf( "Invalid red inclusion flag (%s)\n", Parms[3] );
      InternalHelp( "FADE" );
      return;
   }

   if (!strcmp( Parms[4], "1") || !strcmp( Parms[4], "0"))
      Green = atoi( Parms[4] );
   else
   {
      printf( "Invalid green inclusion flag (%s)\n", Parms[4] );
      InternalHelp( "FADE" );
      return;
   }

   if (!strcmp( Parms[5], "1") || !strcmp( Parms[5], "0"))
      Blue = atoi( Parms[5] );
   else
   {
      printf( "Invalid blue inclusion flag (%s)\n", Parms[5] );
      InternalHelp( "FADE" );
      return;
   }

// GET THE BUFFER AND DIRECTION

   if (ParmCount >= 6)
   {
      if (!strcmp( Parms[6], "U" ))
         Direction = 0;
      else if (!strcmp( Parms[6], "D" ))
         Direction = 1;
      else if (!strcmp( Parms[6], "L" ))
         Direction = 2;
      else if (!strcmp( Parms[6], "R" ))
         Direction = 3;
      else if (!ValidBuffer( atoi(Parms[6]) ))
      {
         InternalHelp( "FADE" );
         return;

      }
      else if (BufferList[atoi(Parms[6])].Used)
      {
         printf( "Buffer (%s) already in use\n", Parms[6] );
         InternalHelp( "FADE" );
         return;
      }
      else
         Buffer = atoi( Parms[6] );
   }

   if (ParmCount >= 7)
   {
      if (!ValidBuffer( atoi(Parms[7]) ))
      {
         InternalHelp( "FADE" );
         return;
      }
      else if (BufferList[atoi(Parms[7])].Used)
      {
         printf( "Buffer (%s) already in use\n", Parms[7] );
         InternalHelp( "FADE" );
         return;
      }
      else
         Buffer = atoi( Parms[7] );
   }

   if (Buffer == 100000)
   {
      if ((Buffer = FindFirstBuffer( )) == -1)
         return;

      printf( "[Buffer %d]\n", Buffer );
   }

   if (Direction == 100000)
   {
      printf( "[Direction UP]\n" );
      Direction = 1;
   }

   Buff = &BufferList[Buffer];

   Buff->ResX = resx;
   Buff->ResY = resy;

/* ALLOCATE BUFFER */

   Buff->Buffer = (CHR *) malloc( Buff->ResX * Buff->ResY * 3 );

   if (!Buff->Buffer)
   {
      printf( "Unable to allocate buffer space\n" );
      return;
   }

   memset( Buff->Buffer, 0, Buff->ResX * Buff->ResY * 3 );

   if( Direction == 0 )
   {
      val = (float) 255.0 / resy;
      for( y = 0; y < Buff->ResY; y++ )
      {
         for( x = 0; x < Buff->ResX; x++ )
         {
            Buff->Buffer[y*Buff->ResX*3+x*3+0] = (int) ((float)y*val) * Red;
            Buff->Buffer[y*Buff->ResX*3+x*3+1] = (int) ((float)y*val) * Green;
            Buff->Buffer[y*Buff->ResX*3+x*3+2] = (int) ((float)y*val) * Blue;
         }

         ShowPercent( Buff->ResY-1, y );
      }
   }
   else if( Direction == 1 )
   {
      val = (float) 255.0 / resy;
      for( y = 0; y < Buff->ResY; y++ )
      {
         for( x = 0; x < Buff->ResX; x++ )
         {
            Buff->Buffer[y*Buff->ResX*3+x*3+0] = (256 - (int) ((float)y*val)) * Red;
            Buff->Buffer[y*Buff->ResX*3+x*3+1] = (256 - (int) ((float)y*val)) * Green;
            Buff->Buffer[y*Buff->ResX*3+x*3+2] = (256 - (int) ((float)y*val)) * Blue;
         }

         ShowPercent( Buff->ResY-1, y );
      }
   }
   else if( Direction == 2 )
   {
      val = (float) 255.0 / resx;
      for( y = 0; y < Buff->ResY; y++ )
      {
         for( x = 0; x < Buff->ResX; x++ )
         {
            Buff->Buffer[y*Buff->ResX*3+x*3+0] = (int) ((float)x*val) * Red;
            Buff->Buffer[y*Buff->ResX*3+x*3+1] = (int) ((float)x*val) * Green;
            Buff->Buffer[y*Buff->ResX*3+x*3+2] = (int) ((float)x*val) * Blue;
         }

         ShowPercent( Buff->ResY-1, y );
      }
   }
   else if( Direction == 3 )
   {
      val = (float) 255.0 / resx;
      for( y = 0; y < Buff->ResY; y++ )
      {
         for( x = 0; x < Buff->ResX; x++ )
         {
            Buff->Buffer[y*Buff->ResX*3+x*3+0] = (256 - (int) ((float)x*val)) * Red;
            Buff->Buffer[y*Buff->ResX*3+x*3+1] = (256 - (int) ((float)x*val)) * Green;
            Buff->Buffer[y*Buff->ResX*3+x*3+2] = (256 - (int) ((float)x*val)) * Blue;
         }

         ShowPercent( Buff->ResY-1, y );
      }
   }

   Buff->Used = 1;
   printf( "Fade buffer created\n" );
   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [LOADSAVE.C  ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
