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
  ±   [BUFF.C      ] - Miscellaneous buffer routines                         ±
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

int   FindFirstBuffer( )
{
int   Buffer;

   for( Buffer = 0; Buffer < MAX_BUFFERS; Buffer++ )
      if (!BufferList[Buffer].Used)
         break;

   if ( Buffer == MAX_BUFFERS )
   {
      printf( "No Buffers remaining, you must FREE one first\n" );
      return(-1);
   }

   return(Buffer);
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   FindFirstUsedBuffer( )
{
int   Buffer;

   for( Buffer = 0; Buffer < MAX_BUFFERS; Buffer++ )
      if (BufferList[Buffer].Used)
         break;

   if ( Buffer == MAX_BUFFERS )
   {
      printf( "No used buffers\n" );
      return(-1);
   }

   return(Buffer);
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   ValidBuffer( int Buffer )
{
   if (Buffer < 0 || Buffer > MAX_BUFFERS - 1)
   {
      printf( "Invalid Buffer (%d).  Buffer range is 0 - %d\n", Buffer, MAX_BUFFERS-1 );
      return 0;
   }

   return 1;

}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  FreeBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   i;

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "FREE" );
      return;
   }

   if (ParmCount > 1)
      printf( "[ingnoring extra parameters]\n" );

   strupr( Parms[1] );

   if (!strcmp( Parms[1], "ALL" ))
   {
      for( i = 0; i < MAX_BUFFERS; i++ )
      {
         if (BufferList[i].Used)
         {
            free( BufferList[i].Buffer );
            BufferList[i].Used = 0;
         }
      }

      printf( "All buffers free'd\n" );

      return;
   }

   if (!ValidBuffer( atoi( Parms[1] ) ) )
      return;

   if (!BufferList[atoi(Parms[1])].Used)
   {
      printf( "Buffer not in use\n" );
      return;
   }

   free( BufferList[atoi(Parms[1])].Buffer );

   BufferList[atoi(Parms[1])].Used = 0;

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ListBuffers( )
{
int   i, BufferCount = 0;

   printf( "\n" );

   for( i = 0; i < MAX_BUFFERS; i++ )
   {
      if( BufferList[i].Used)
      {
         printf( "Buffer [%d] -- Resolution: %dx%d\n", i, BufferList[i].ResX, BufferList[i].ResY );
         BufferCount++;
      }
   }

   printf( "\nTotal buffers listed:  %d\n", BufferCount );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  FlipBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
long  i, j;
char  *InVideoBuffer, *OutVideoBuffer, *TempLine;
char  RTempChar, GTempChar, BTempChar;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 3)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 2)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "FLIP" );
      return;
   }

   strupr( Parms[1] );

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
      }
   }
   else
   {
      OutBuffer = InBuffer;
      printf( "[Input buffer used as output buffer]\n" );
   }

   InVideoBuffer = InBuffer->Buffer;
   OutVideoBuffer = OutBuffer->Buffer;

   TempLine = malloc( InBuffer->ResX * 3 );
   if (!TempLine)
   {
      printf( "Unable to allocate temporary work space\n" );
      free( OutBuffer->Buffer );
      return;
   }

   if (Parms[1][0] == 'U' || Parms[1][0] == 'D')
   {
      for( i = 0;
           i < (InBuffer->ResY * InBuffer->ResX * 3) >> 1;
           i += InBuffer->ResX * 3)
      {
         memcpy( TempLine, &InVideoBuffer[i], InBuffer->ResX*3 );

         memcpy( &OutVideoBuffer[i], 
                 &InVideoBuffer[((InBuffer->ResY-1) * InBuffer->ResX * 3) - i],
                 InBuffer->ResX*3 );

         memcpy( &OutVideoBuffer[((InBuffer->ResY-1) * InBuffer->ResX * 3) - i],
                 TempLine,
                 InBuffer->ResX*3 );

      }            
   }
   else if (Parms[1][0] == 'L' || Parms[1][0] == 'R')
   {
      for( i = 0;
           i < InBuffer->ResY * InBuffer->ResX * 3;
           i += InBuffer->ResX * 3)
      {
         for( j = 0; j < (InBuffer->ResX >> 1) * 3; j += 3)
         {
            RTempChar = InVideoBuffer[i+j+0];
            GTempChar = InVideoBuffer[i+j+1];
            BTempChar = InVideoBuffer[i+j+2];

            OutVideoBuffer[i+j+0] = InVideoBuffer[i+((InBuffer->ResX-1)*3-j)+0];
            OutVideoBuffer[i+j+1] = InVideoBuffer[i+((InBuffer->ResX-1)*3-j)+1];
            OutVideoBuffer[i+j+2] = InVideoBuffer[i+((InBuffer->ResX-1)*3-j)+2];

            OutVideoBuffer[i+((InBuffer->ResX-1)*3-j)+0] = RTempChar;
            OutVideoBuffer[i+((InBuffer->ResX-1)*3-j)+1] = GTempChar;
            OutVideoBuffer[i+((InBuffer->ResX-1)*3-j)+2] = BTempChar;
         }
      }            
   }

   free( TempLine );
   OutBuffer->Used = 1;
   printf( "Flip done\n" );

}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  CopyBuffer( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
long  i;
IMAGE *InBuffer, *OutBuffer;

   if (ParmCount > 2)
      printf( "[ingnoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "CPY" );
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
      }
   }
   else
   {
      if ((i = (int) FindFirstBuffer( )) == -1)
         return;

      printf( "[Buffer %d]\n", i );

      OutBuffer = &BufferList[i];

      /* ALLOCATE OUTPUT BUFFER */
      OutBuffer->ResX = InBuffer->ResX;
      OutBuffer->ResY = InBuffer->ResY;

      OutBuffer->Buffer = malloc( OutBuffer->ResX * OutBuffer->ResY * 3 );

      if (!OutBuffer->Buffer)
      {
         printf( "Unable to allocate output buffer space\n" );
         return;
      }
   }

   memcpy( OutBuffer->Buffer, InBuffer->Buffer, InBuffer->ResY * InBuffer->ResX * 3);

   OutBuffer->Used = 1;
   printf( "Copy done\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [BUFF.C      ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
