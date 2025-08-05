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
  ±   [ARITH.C     ] - Buffer arithmetic functions                           ±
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

void  Add( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
char  *VideoBufferA, *VideoBufferB, *OutVideoBuffer;
IMAGE *BufferA, *BufferB, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "ADD" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer A is not in use\n" );
      return;
   }

   BufferA = &BufferList[atoi(Parms[1])];

   if (!ValidBuffer(atoi(Parms[2])))
      return;

   if (!BufferList[atoi(Parms[2])].Used)
   {
      printf( "Input buffer B is not in use\n" );
      return;
   }

   BufferB = &BufferList[atoi(Parms[2])];

   if (BufferA->ResX != BufferB->ResX ||
       BufferA->ResY != BufferB->ResY )
   {
      printf( "Incompatible buffer resolutions\n" );
      return;
   }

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

         OutBuffer->ResX = BufferA->ResX;
         OutBuffer->ResY = BufferA->ResY;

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
      OutBuffer = BufferA;
      printf( "[Input buffer A used as output buffer]\n" );
   }

   VideoBufferA = BufferA->Buffer;
   VideoBufferB = BufferB->Buffer;
   OutVideoBuffer = OutBuffer->Buffer;

   for( j = 0; j < BufferA->ResY * BufferA->ResX * 3; j += BufferA->ResX * 3)
   {
      for( i = 0; i < BufferA->ResX * 3; i++ )
      {
         if ((int) (VideoBufferA[j+i] + VideoBufferB[j+i]) > 255)
            OutVideoBuffer[j+i] = 255;
         else
            OutVideoBuffer[j+i] = VideoBufferA[j+i] + VideoBufferB[j+i];
      }

      ShowPercent( BufferA->ResY * BufferA->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nAddition done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Subtract( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
char  *VideoBufferA, *VideoBufferB, *OutVideoBuffer;
IMAGE *BufferA, *BufferB, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "SUBTRACT" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer A is not in use\n" );
      return;
   }

   BufferA = &BufferList[atoi(Parms[1])];

   if (!ValidBuffer(atoi(Parms[2])))
      return;

   if (!BufferList[atoi(Parms[2])].Used)
   {
      printf( "Input buffer B is not in use\n" );
      return;
   }

   BufferB = &BufferList[atoi(Parms[2])];

   if (BufferA->ResX != BufferB->ResX ||
       BufferA->ResY != BufferB->ResY )
   {
      printf( "Incompatible buffer resolutions\n" );
      return;
   }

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

         OutBuffer->ResX = BufferA->ResX;
         OutBuffer->ResY = BufferA->ResY;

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
      OutBuffer = BufferA;
      printf( "[Input buffer A used as output buffer]\n" );
   }

   VideoBufferA = BufferA->Buffer;
   VideoBufferB = BufferB->Buffer;
   OutVideoBuffer = OutBuffer->Buffer;

   for( j = 0; j < BufferA->ResY * BufferA->ResX * 3; j += BufferA->ResX * 3)
   {
      for( i = 0; i < BufferA->ResX * 3; i++ )
      {
         if ((int) (VideoBufferA[j+i] - VideoBufferB[j+i]) < 0)
            OutVideoBuffer[j+i] = 0;
         else
            OutVideoBuffer[j+i] = VideoBufferA[j+i] - VideoBufferB[j+i];
      }

      ShowPercent( BufferA->ResY * BufferA->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nSubtraction done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Multiply( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
char  *VideoBufferA, *VideoBufferB, *OutVideoBuffer;
IMAGE *BufferA, *BufferB, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "MULTIPLY" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer A is not in use\n" );
      return;
   }

   BufferA = &BufferList[atoi(Parms[1])];

   if (!ValidBuffer(atoi(Parms[2])))
      return;

   if (!BufferList[atoi(Parms[2])].Used)
   {
      printf( "Input buffer B is not in use\n" );
      return;
   }

   BufferB = &BufferList[atoi(Parms[2])];

   if (BufferA->ResX != BufferB->ResX ||
       BufferA->ResY != BufferB->ResY )
   {
      printf( "Incompatible buffer resolutions\n" );
      return;
   }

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

         OutBuffer->ResX = BufferA->ResX;
         OutBuffer->ResY = BufferA->ResY;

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
      OutBuffer = BufferA;
      printf( "[Input buffer A used as output buffer]\n" );
   }

   VideoBufferA = BufferA->Buffer;
   VideoBufferB = BufferB->Buffer;
   OutVideoBuffer = OutBuffer->Buffer;

   for( j = 0; j < BufferA->ResY * BufferA->ResX * 3; j += BufferA->ResX * 3)
   {
      for( i = 0; i < BufferA->ResX * 3; i++ )
      {
         if ((long) (VideoBufferA[j+i] * VideoBufferB[j+i]) > 255)
            OutVideoBuffer[j+i] = 255;
         else
            OutVideoBuffer[j+i] = VideoBufferA[j+i] * VideoBufferB[j+i];
      }

      ShowPercent( BufferA->ResY * BufferA->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nMultiplication done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Divide( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
long  i, j;
char  *VideoBufferA, *VideoBufferB, *OutVideoBuffer;
IMAGE *BufferA, *BufferB, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "DIVIDE" );
      return;
   }

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Input buffer A is not in use\n" );
      return;
   }

   BufferA = &BufferList[atoi(Parms[1])];

   if (!ValidBuffer(atoi(Parms[2])))
      return;

   if (!BufferList[atoi(Parms[2])].Used)
   {
      printf( "Input buffer B is not in use\n" );
      return;
   }

   BufferB = &BufferList[atoi(Parms[2])];

   if (BufferA->ResX != BufferB->ResX ||
       BufferA->ResY != BufferB->ResY )
   {
      printf( "Incompatible buffer resolutions\n" );
      return;
   }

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

         OutBuffer->ResX = BufferA->ResX;
         OutBuffer->ResY = BufferA->ResY;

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
      OutBuffer = BufferA;
      printf( "[Input buffer A used as output buffer]\n" );
   }

   VideoBufferA = BufferA->Buffer;
   VideoBufferB = BufferB->Buffer;
   OutVideoBuffer = OutBuffer->Buffer;

   for( j = 0; j < BufferA->ResY * BufferA->ResX * 3; j += BufferA->ResX * 3)
   {
      for( i = 0; i < BufferA->ResX * 3; i++ )
      {
         if (VideoBufferB[j+i])
         {   
            if ((long) (VideoBufferA[j+i] / VideoBufferB[j+i]) < 0)
               OutVideoBuffer[j+i] = 0;
            else
               OutVideoBuffer[j+i] = VideoBufferA[j+i] / VideoBufferB[j+i];
         }
         else
            OutVideoBuffer[j+i] = 0;
      }

      ShowPercent( BufferA->ResY * BufferA->ResX * 3, j );
   }

   OutBuffer->Used = 1;
   printf( "\nDivision done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [ARITH.C     ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
