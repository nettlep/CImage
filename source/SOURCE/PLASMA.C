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
  ±   [PLASMA.C    ] - Routines for generating plasma screens                ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <time.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

static   long  iparm1;
static   IMAGE *Buffer;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

static   void adjust(long xa,long ya,long x,long y,long xb,long yb);
static   void subDivide(long x1,long y1,long x2,long y2);

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Plasma( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
double   Grain;
int      i;

   if (ParmCount < 3)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "PLASMA" );
      return;
   }

   if (ParmCount > 4)
      printf( "[ingnoring extra parameters]\n" );

   Grain  = atof( Parms[3] );

   if (Grain < 0.01 || Grain > 100.0)
   {
      printf( "Graininess factor out of range (0.01 and 100.0)\n" );
      return;
   }

// GET THE BUFFER

   if (ParmCount < 4)
   {
      if ((i = FindFirstBuffer( )) == -1)
         return;

      printf( "[Buffer %d]\n", i );
      Buffer = &BufferList[i];
   }
   else
   {
      i = atoi( Parms[4] );

      if( !ValidBuffer( i ) )
         return;

      if( BufferList[i].Used )
      {
         printf( "Buffer already in use\n" );
         return;
      }

      Buffer = &BufferList[i];
   }

/* ALLOCATE BUFFER */

   Buffer->ResX = atoi( Parms[1] );

   if (Buffer->ResX < 1 || Buffer->ResX > 100000)
   {
      printf( "Resolution X out of range (0 - 100000)\n" );
      return;
   }

   Buffer->ResY = atoi( Parms[2] );

   if (Buffer->ResY < 1 || Buffer->ResY > 100000)
   {
      printf( "Resolution Y out of range (0 - 100000)\n" );
      return;
   }

   Buffer->Buffer = malloc( Buffer->ResX * Buffer->ResY * 3 );

   if (!Buffer->Buffer)
   {
      printf( "Unable to allocate buffer space\n" );
      return;
   }

   memset( Buffer->Buffer, 0, Buffer->ResX * Buffer->ResY * 3 );

   iparm1 = (Grain * 8);

   if (Grain <= 0.0) iparm1 = 16;
   if (Grain >= 100) iparm1 = 800;

   srand((int)time(NULL));

   printf( "Please be patient, this may take a while...\n" );

   SetPixel(0, 0, 1+(((rand()/PLASMA_COLORS)*(PLASMA_COLORS-1))>>(SHIFT_VALUE-11)));
   SetPixel(Buffer->ResX-1, 0,
            1+(((rand()/PLASMA_COLORS)*(PLASMA_COLORS-1))>>(SHIFT_VALUE-11)));
   SetPixel(Buffer->ResX-1,Buffer->ResY-1,
            1+(((rand()/PLASMA_COLORS)*(PLASMA_COLORS-1))>>(SHIFT_VALUE-11)));
   SetPixel(0, Buffer->ResY-1, 1+(((rand()/PLASMA_COLORS)*(PLASMA_COLORS-1))>>(SHIFT_VALUE-11)));

   subDivide(0, 0, Buffer->ResX - 1, Buffer->ResY - 1);

   Buffer->Used = 1;
   printf( "Plasma buffer created\n" );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void adjust(long xa,long ya,long x,long y,long xb,long yb)
{
long pseudorandom;

   if(GetPixel(x,y) != 0)
      return;

   pseudorandom = (iparm1)*((rand()-16383));
   pseudorandom = pseudorandom*(abs(xa-xb)+abs(ya-yb));
   pseudorandom = pseudorandom >> SHIFT_VALUE;
   pseudorandom = ((GetPixel(xa,ya)+GetPixel(xb,yb)+1)>>1)+pseudorandom;

   if (pseudorandom <  1)
      pseudorandom = 1;
   else if (pseudorandom >= PLASMA_COLORS)
      pseudorandom = PLASMA_COLORS-1;

   SetPixel( x, y, pseudorandom);
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void subDivide(long x1,long y1,long x2,long y2)
{
long  x, y, v;

   if(x2-x1 < 2 && y2-y1 < 2)
      return;

   x = (x1 + x2) >> 1;
   y = (y1 + y2) >> 1;

   adjust(x1, y1,  x, y1, x2, y1);
   adjust(x2, y1, x2,  y, x2, y2);
   adjust(x1, y2,  x, y2, x2, y2);
   adjust(x1, y1, x1,  y, x1, y2);

   if(GetPixel(x,y) == 0)
   {
      v = (GetPixel(x1,y1)+
           GetPixel(x2,y1)+
           GetPixel(x2,y2)+
           GetPixel(x1,y2)+2)>>2;

      SetPixel(x,y,v);
   }

   subDivide( x1, y1,  x,  y );
   subDivide(  x, y1, x2,  y );
   subDivide(  x,  y, x2, y2 );
   subDivide( x1,  y,  x, y2 );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [PLASMA.C    ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
