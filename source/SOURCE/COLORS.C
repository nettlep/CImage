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
  ±   [COLORS.C    ] - Functions/filters that affect image colors            ±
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

static   long           RedHist[256], GreenHist[256], BlueHist[256];
static   long           Hist[256];
static   unsigned char  NewRed[256], NewGreen[256], NewBlue[256];
static   int            GammaTable[256];

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ColorOverlays( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   low, high, Buffer, Mono;
long  i, j;
IMAGE *InBuffer1, *InBuffer2, *OutBuffer;

   if (ParmCount > 5)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 4)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "OVERLAY" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer 1 is not in use\n" );
      return;
   }

   InBuffer1 = &BufferList[atoi(Parms[1])];

   if (!ValidBuffer(atoi(Parms[2])))
      return;

   if (!BufferList[atoi(Parms[2])].Used)
   {
      printf( "Input buffer 2 is not in use\n" );
      return;
   }

   InBuffer2 = &BufferList[atoi(Parms[2])];

   if (InBuffer1->ResX != InBuffer2->ResX ||
       InBuffer1->ResY != InBuffer2->ResY )
   {
      printf( "Buffer resolutions not compatible\n" );
      return;
   }

   low = atoi( Parms[3] );
   high = atoi( Parms[4] );

   if (ParmCount > 4)
   {
      if (!ValidBuffer(atoi(Parms[5])))
         return;

      if (BufferList[atoi(Parms[5])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      {
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[5])];

         OutBuffer->ResX = InBuffer1->ResX;
         OutBuffer->ResY = InBuffer1->ResY;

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
      if ((Buffer = FindFirstBuffer( )) == -1)
         return;

      OutBuffer = &BufferList[Buffer];
      printf( "[Buffer %d]\n", Buffer );

      /* ALLOCATE OUTPUT BUFFER */

      OutBuffer->ResX = InBuffer1->ResX;
      OutBuffer->ResY = InBuffer1->ResY;

      OutBuffer->Buffer = malloc( OutBuffer->ResX * OutBuffer->ResY * 3 );

      if (!OutBuffer->Buffer)
      {
         printf( "Unable to allocate output buffer space\n" );
         return;
      }

      memset( OutBuffer->Buffer, 0, OutBuffer->ResX * OutBuffer->ResY * 3 );
   }

   for( j = 0; j < InBuffer1->ResY * InBuffer1->ResX * 3; j += InBuffer1->ResX * 3)
   {
      for( i = 0; i < InBuffer1->ResX * 3; i+=3 )
      {
         Mono = MAX(MAX(InBuffer1->Buffer[j+i], InBuffer1->Buffer[j+i+1]), InBuffer1->Buffer[j+i+2]);

         if (Mono >= low && Mono <= high)
         {
            OutBuffer->Buffer[j+i+0] = InBuffer1->Buffer[j+i+0];
            OutBuffer->Buffer[j+i+1] = InBuffer1->Buffer[j+i+1];
            OutBuffer->Buffer[j+i+2] = InBuffer1->Buffer[j+i+2];
         }
         else
         {
            OutBuffer->Buffer[j+i+0] = InBuffer2->Buffer[j+i+0];
            OutBuffer->Buffer[j+i+1] = InBuffer2->Buffer[j+i+1];
            OutBuffer->Buffer[j+i+2] = InBuffer2->Buffer[j+i+2];
         }
      }

      ShowPercent( InBuffer1->ResY * InBuffer1->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nOverlay done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  FillColor( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   r, g, b, resx, resy, Buffer;
long  i;
IMAGE *OutBuffer;

   if (ParmCount > 6)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 5)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "FILL" );
      return;
   }

   resx = atoi( Parms[1] );
   resy = atoi( Parms[2] );
   r = atoi( Parms[3] );
   g = atoi( Parms[4] );
   b = atoi( Parms[5] );

   if (ParmCount > 5)
   {
      if (!ValidBuffer(atoi(Parms[6])))
         return;

      if (BufferList[atoi(Parms[6])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      {
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[6])];

         OutBuffer->ResX = resx;
         OutBuffer->ResY = resy;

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
      if ((Buffer = FindFirstBuffer( )) == -1)
         return;

      OutBuffer = &BufferList[Buffer];
      printf( "[Buffer %d]\n", Buffer );

      /* ALLOCATE OUTPUT BUFFER */

      OutBuffer->ResX = resx;
      OutBuffer->ResY = resy;

      OutBuffer->Buffer = malloc( OutBuffer->ResX * OutBuffer->ResY * 3 );

      if (!OutBuffer->Buffer)
      {
         printf( "Unable to allocate output buffer space\n" );
         return;
      }

      memset( OutBuffer->Buffer, 0, OutBuffer->ResX * OutBuffer->ResY * 3 );
   }

   for( i = 0; i < OutBuffer->ResY * OutBuffer->ResX * 3; i+=3)
   {
      OutBuffer->Buffer[i+0] = r;
      OutBuffer->Buffer[i+1] = g;
      OutBuffer->Buffer[i+2] = b;
   }

   OutBuffer->Used = 1;
   printf( "Fill done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Binarize( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
long  i, j, Val;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "BIN" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer is not in use\n" );
      return;
   }

   Val = atoi( Parms[2] );

   InBuffer = &BufferList[atoi(Parms[1])];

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
         if (InVideoBuffer[j+i] >= Val)
            OutVideoBuffer[j+i] = 255;
         else
            OutVideoBuffer[j+i] = 0;
      }

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nBinarize done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  GammaCorrection( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 2)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "GAMMA" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer is not in use\n" );
      return;
   }

   InBuffer = &BufferList[atoi(Parms[1])];

   if (ParmCount > 1)
   {
      if (!ValidBuffer(atoi(Parms[2])))
         return;

      if (BufferList[atoi(Parms[2])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      {
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[2])];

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

// CREATE GAMMA TABLE

   for( i = 0; i < 256; i++ )
      GammaTable[i] = (int) floor(255 * pow((double) i / 255, (double) 1.0/GammaCorrectionValue));

   for( j = 0; j < InBuffer->ResY * InBuffer->ResX * 3; j += InBuffer->ResX * 3)
   {
      for( i = 0; i < InBuffer->ResX * 3; i++ )
         OutVideoBuffer[j+i] = GammaTable[InVideoBuffer[j+i]];

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nGamma correction done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Normalize( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j, Val, TotalCount, Count;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 2)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "NORMALIZE" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer is not in use\n" );
      return;
   }

   InBuffer = &BufferList[atoi(Parms[1])];

   if (ParmCount > 1)
   {
      if (!ValidBuffer(atoi(Parms[2])))
         return;

      if (BufferList[atoi(Parms[2])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      {
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[2])];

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

   memset( RedHist, 0, 256 * sizeof(long) );
   memset( GreenHist, 0, 256 * sizeof(long) );
   memset( BlueHist, 0, 256 * sizeof(long) );

// GET A HISTOGRAM

   for( i = 0; i < InBuffer->ResY * InBuffer->ResX * 3; i+=3 )
   {
      RedHist  [InVideoBuffer[i+0]]++;
      GreenHist[InVideoBuffer[i+1]]++;
      BlueHist [InVideoBuffer[i+2]]++;
   }

   for( i = 0; i < 256; i++ )
      Hist[i] = MAX(MAX(RedHist[i], GreenHist[i]), BlueHist[i]);

// NORMALIZE RED

   TotalCount = 0;
   Count = 0;

   for( i = 0; i < 256; i++ )
	   TotalCount += Hist[i];

   if (!TotalCount)
   {
	   for( i = 0; i < 256;	i++ )
	      NewRed[i] = i;
   }
   else
   {
      for( i = 0; i < 256; i++ )
      {
	      Val = (256 * Count / TotalCount);

	      if (Val > 255)
	         Val = 255;

	      NewRed[i] = (unsigned char) Val;

	      Count += Hist[i];
      }
   }
   
// NORMALIZE GREEN

   TotalCount = 0;
   Count = 0;

   for( i = 0; i < 256; i++ )
	   TotalCount += Hist[i];

   if (!TotalCount)
   {
	   for( i = 0; i < 256;	i++ )
	      NewGreen[i] = i;
   }
   else
   {
      for( i = 0; i < 256; i++ )
      {
	      Val = (256 * Count / TotalCount);

	      if (Val > 255)
	         Val = 255;

	      NewGreen[i] = (unsigned char) Val;

	      Count += Hist[i];
      }
   }
   
// NORMALIZE BLUE

   TotalCount = 0;
   Count = 0;

   for( i = 0; i < 256; i++ )
	   TotalCount += Hist[i];

   if (!TotalCount)
   {
	   for( i = 0; i < 256;	i++ )
	      NewBlue[i] = i;
   }
   else
   {
      for( i = 0; i < 256; i++ )
      {
	      Val = (256 * Count / TotalCount);

	      if (Val > 255)
	         Val = 255;

	      NewBlue[i] = (unsigned char) Val;

	      Count += Hist[i];
      }
   }
   
// OUTPUT NORMALIZED BUFFER

   for( j = 0; j < InBuffer->ResY * InBuffer->ResX * 3; j += InBuffer->ResX * 3)
   {
      for( i = 0; i < InBuffer->ResX * 3; i+=3 )
      {
         OutVideoBuffer[j+i+0] = NewRed[InVideoBuffer[j+i+0]];
         OutVideoBuffer[j+i+1] = NewGreen[InVideoBuffer[j+i+1]];
         OutVideoBuffer[j+i+2] = NewBlue[InVideoBuffer[j+i+2]];
      }

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nNormalization done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Grayscale( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j, Max;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 2)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "GREYSCALE" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer is not in use\n" );
      return;
   }

   InBuffer = &BufferList[atoi(Parms[1])];

   if (ParmCount > 1)
   {
      if (!ValidBuffer(atoi(Parms[2])))
         return;

      if (BufferList[atoi(Parms[2])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      {
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[2])];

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
      for( i = 0; i < InBuffer->ResX * 3; i+=3 )
      {
         Max = MAX(MAX(InVideoBuffer[j+i+0], InVideoBuffer[j+i+1]), InVideoBuffer[j+i+2]);

         OutVideoBuffer[j+i+0] = Max;
         OutVideoBuffer[j+i+1] = Max;
         OutVideoBuffer[j+i+2] = Max;
      }

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nGrayscale done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Negate( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 2)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "NEGATE" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer is not in use\n" );
      return;
   }

   InBuffer = &BufferList[atoi(Parms[1])];

   if (ParmCount > 1)
   {
      if (!ValidBuffer(atoi(Parms[2])))
         return;

      if (BufferList[atoi(Parms[2])].Used)
      {
         printf( "Output buffer is in use\n" );
         return;
      }
      else
      {
         /* ALLOCATE OUTPUT BUFFER */
         OutBuffer = &BufferList[atoi(Parms[2])];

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
         OutVideoBuffer[j+i] = 255 - InVideoBuffer[j+i];

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nNegative done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Brighten( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
int   BrightenValue;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "BRIGHTEN" );
      return;
   }

   if (!atoi(Parms[1]) || atoi(Parms[1]) > 255 )
   {
      printf( "Brighten amount (%s) out of range\n", Parms[1] );
      return;
   }
   else
      BrightenValue = atoi( Parms[1] );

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

   for( j = 0; j < InBuffer->ResY * InBuffer->ResX * 3; j += InBuffer->ResX * 3 )
   {
      for( i = 0; i < InBuffer->ResX * 3; i++ )
      {
         if ((int) (InVideoBuffer[j+i] + BrightenValue) > 255)
            OutVideoBuffer[j+i] = 255;
         else
            OutVideoBuffer[j+i] = InVideoBuffer[j+i] + BrightenValue;
      }

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nBrighten done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Darken( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
int   DarkenValue;
char  *InVideoBuffer, *OutVideoBuffer;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "DARKEN" );
      return;
   }

   if (!atoi(Parms[1]) || atoi(Parms[1]) > 255 )
   {
      printf( "Darken amount (%s) out of range\n", Parms[1] );
      return;
   }
   else
      DarkenValue = atoi( Parms[1] );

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
         if ((int) (InVideoBuffer[j+i] - DarkenValue) < 0)
            OutVideoBuffer[j+i] = 0;
         else
            OutVideoBuffer[j+i] = InVideoBuffer[j+i] - DarkenValue;
      }

      ShowPercent( InBuffer->ResY * InBuffer->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nDarken done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [COLORS.C    ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
