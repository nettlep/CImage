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
  ±   [FILTER.C    ] - FILTERING ROUTINES                                    ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <math.h>
#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <dos.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Noise( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
float temp;
int   NoiseValue;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "NOISE" );
      return;
   }

   if (!atoi(Parms[1]) || atoi(Parms[1]) > 255 )
   {
      printf( "Noisy amount (%s) out of range\n", Parms[1] );
      return;
   }
   else
      NoiseValue = atoi( Parms[1] );

   if (!ValidBuffer(atoi(Parms[2])))
      return;

   if (!BufferList[atoi(Parms[2])].Used)
   {
      printf( "Input buffer is not in use\n" );
      return;
   }

   InBuffer = &BufferList[atoi(Parms[2])];

   if (ParmCount > 2)
   {
      if (!ValidBuffer(atoi(Parms[3])))
         return;

      if (BufferList[atoi(Parms[3])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      {
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[3])];

         OutBuffer->ResX = InBuffer->ResX;
         OutBuffer->ResY = InBuffer->ResY;

         OutBuffer->Buffer = malloc( OutBuffer->ResX * OutBuffer->ResY * 3 );

         if (!OutBuffer->Buffer)
         {
            printf( "Unable to allocate output buffer space\n" );
            return;
         }

         memset( OutBuffer->Buffer, 0, OutBuffer->ResX * OutBuffer->ResY * 3 );
      }
   }
   else
   {
      OutBuffer = InBuffer;
      printf( "[Input buffer used as output buffer]\n" );
   }

   InVideoBuffer = InBuffer->Buffer;
   OutVideoBuffer = OutBuffer->Buffer;

   for( j = 0; j < InBuffer->ResY * InBuffer->ResX * 3; j += InBuffer->ResX * 3)
   {
      for( i = 0; i < InBuffer->ResX * 3; i++ )
      {
         temp = (int) ((double) (rand() * NoiseValue / RAND_MAX) - 
               (double) (rand() * NoiseValue / RAND_MAX));

         if ((int) (InVideoBuffer[j+i] + temp) > 255)
            OutVideoBuffer[j+i] = 255;
         else if ((int) (InVideoBuffer[j+i] + temp) < 0)
            OutVideoBuffer[j+i] = 0;
         else
            OutVideoBuffer[j+i] = InVideoBuffer[j+i] + temp;
      }

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nNoise addition done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Pixelize( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j, k, tempr, tempg, tempb;
int   NewXRes, NewYRes;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 4)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "PIX" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[3])))
      return;

   NewXRes = atoi(Parms[1]);
   NewYRes = atoi(Parms[2]);

   if (!BufferList[atoi(Parms[3])].Used)
   {
      printf( "Input buffer is not in use\n" );
      return;
   }

   InBuffer = &BufferList[atoi(Parms[3])];

   if (NewXRes > InBuffer->ResX || NewXRes <= 0)
   {
      printf( "xres must be less than or equal to buffer's X resolution\n" );
      return;
   }

   if (NewYRes > InBuffer->ResY || NewYRes <= 0)
   {
      printf( "yres must be less than or equal to buffer's Y resolution\n" );
      return;
   }

   if (ParmCount > 3)
   {
      if (!ValidBuffer(atoi(Parms[4])))
         return;

      if (BufferList[atoi(Parms[4])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      { 
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[4])];

         OutBuffer->ResX = InBuffer->ResX;
         OutBuffer->ResY = InBuffer->ResY;

         OutBuffer->Buffer = malloc( OutBuffer->ResX * OutBuffer->ResY * 3 );

         if (!OutBuffer->Buffer)
         {
            printf( "Unable to allocate output buffer space\n" );
            return;
         }

         memset( OutBuffer->Buffer, 0, OutBuffer->ResX * OutBuffer->ResY * 3 );
      }
   }
   else
   {
      OutBuffer = InBuffer;
      printf( "[Input buffer used as output buffer]\n" );
   }

   InVideoBuffer = InBuffer->Buffer;
   OutVideoBuffer = OutBuffer->Buffer;

   // Pass 1:  x direction

   for( j = 0; j < InBuffer->ResY * InBuffer->ResX * 3; j += InBuffer->ResX * 3)
   {
      for( i = 0; i < InBuffer->ResX * 3; i+=k )
      {
         tempr = tempg = tempb = 0;

         for( k = 0; k < NewXRes * 3 && i+k < InBuffer->ResX * 3; k+=3 )
         {
            tempr += InVideoBuffer[j+i+k];
            tempg += InVideoBuffer[j+i+k+1];
            tempb += InVideoBuffer[j+i+k+2];
         }

         for( k = 0; k < NewXRes * 3 && i+k < InBuffer->ResX * 3; k+=3 )
         {
            OutVideoBuffer[j+i+k] = tempr / NewXRes;
            OutVideoBuffer[j+i+k+1] = tempg / NewXRes;
            OutVideoBuffer[j+i+k+2] = tempb / NewXRes;
         }
      }

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3 * 2, j );
   }

   // Pass 2:  y direction

   for( j = 0; j < InBuffer->ResY * InBuffer->ResX * 3;
        j += InBuffer->ResX * 3 * NewYRes)
   {
      for( i = 0; i < InBuffer->ResX * 3; i+=3 )
      {
         tempr = tempg = tempb = 0;

         for( k = 0; k < NewYRes && j+i+k*InBuffer->ResX * 3 < InBuffer->ResY * InBuffer->ResX * 3;
              k++ )
         {
            tempr += OutVideoBuffer[j+i+k*InBuffer->ResX * 3];
            tempg += OutVideoBuffer[j+i+k*InBuffer->ResX * 3+1];
            tempb += OutVideoBuffer[j+i+k*InBuffer->ResX * 3+2];
         }

         for( k = 0; k < NewYRes && j+i+k*InBuffer->ResX * 3 < InBuffer->ResY * InBuffer->ResX * 3;
              k++ )
         {
            OutVideoBuffer[j+i+k*InBuffer->ResX * 3] = tempr / NewYRes;
            OutVideoBuffer[j+i+k*InBuffer->ResX * 3+1] = tempg / NewYRes;
            OutVideoBuffer[j+i+k*InBuffer->ResX * 3+2] = tempb / NewYRes;
         }

         ShowPercent( InBuffer->ResY * InBuffer->ResX * 3 * 2, j + InBuffer->ResY * InBuffer->ResX * 3);
      }
   }

   OutBuffer->Used = 1;
   printf( "\nPixelization done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [FILTER.C    ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
