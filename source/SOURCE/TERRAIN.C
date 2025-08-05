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
  ±   [TERRAIN.C   ] - Graphic terrain generation routines                   ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <ctype.h>
#include <dos.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SaveTerrain( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int      Range, ColorSet, x, y, Lowest;
double   p1, p2, p3, p4;
IMAGE    *Buffer;
FILE     *FilePointer;

   if (ParmCount < 4)
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "TERRAIN" );
      return;
   }

// TEST THE PARMS

   if (ParmCount > 5)
      printf( "[ingnoring extra parameters]\n" );

   Lowest = atoi(Parms[4]);

   if (Lowest < 0 || Lowest > 255)
   {
      printf( "Lowest is out of range (0 - 255)\n" );
      return;
   }

   Range = atoi(Parms[2]);

   if (Range <= 0)
      printf( "Range parameter is out of range (must be > 0)");

   switch (toupper(Parms[5][0]))
   {
      case 'R':
         ColorSet = RED;
         break;

      case 'G':
         ColorSet = GREEN;
         break;

      case 'B':
         ColorSet = BLUE;
         break;

      default:
         ColorSet = MONO;
         printf( "[Using MONO color set]\n" );
         break;

   }

// GET THE BUFFER

   if (!ValidBuffer(atoi(Parms[1])))
      return;

   Buffer = &BufferList[atoi( Parms[1] )];

   if( !Buffer->Used )
   {
      printf( "Buffer doesn't exist\n" );
      return;
   }

   FilePointer = fopen( Parms[3], "wb" );

   if (!FilePointer)
   {
      printf( "Unable to create file \"%s\"", Parms[3] );
      return;
   }

   for(y = 0; y < Buffer->ResY-1; y++)
   {   
      for(x = 0; x < Buffer->ResX-1; x++)
      {
         switch(ColorSet)
         {
            case RED:
               p1 = Buffer->Buffer[y*Buffer->ResX*3+x*3];
               p2 = Buffer->Buffer[y*Buffer->ResX*3+(x+1)*3];
               p3 = Buffer->Buffer[(y+1)*Buffer->ResX*3+(x+1)*3];
               p4 = Buffer->Buffer[(y+1)*Buffer->ResX*3+x*3];
               break;

            case GREEN:
               p1 = Buffer->Buffer[y*Buffer->ResX*3+x*3+1];
               p2 = Buffer->Buffer[y*Buffer->ResX*3+(x+1)*3+1];
               p3 = Buffer->Buffer[(y+1)*Buffer->ResX*3+(x+1)*3+1];
               p4 = Buffer->Buffer[(y+1)*Buffer->ResX*3+x*3+1];
               break;

            case BLUE:
               p1 = Buffer->Buffer[y*Buffer->ResX*3+x*3+2];
               p2 = Buffer->Buffer[y*Buffer->ResX*3+(x+1)*3+2];
               p3 = Buffer->Buffer[(y+1)*Buffer->ResX*3+(x+1)*3+2];
               p4 = Buffer->Buffer[(y+1)*Buffer->ResX*3+x*3+2];
               break;

            case MONO:
               p1 = MAX(Buffer->Buffer[y*Buffer->ResX*3+x*3],
                        MAX(Buffer->Buffer[y*Buffer->ResX*3+x*3+1],
                            Buffer->Buffer[y*Buffer->ResX*3+x*3+2]));

               p2 = MAX(Buffer->Buffer[y*Buffer->ResX*3+(x+1)*3],
                        MAX(Buffer->Buffer[y*Buffer->ResX*3+(x+1)*3],
                            Buffer->Buffer[y*Buffer->ResX*3+(x+1)*3]));

               p3 = MAX(Buffer->Buffer[(y+1)*Buffer->ResX*3+(x+1)*3],
                        MAX(Buffer->Buffer[(y+1)*Buffer->ResX*3+(x+1)*3],
                            Buffer->Buffer[(y+1)*Buffer->ResX*3+(x+1)*3]));

               p4 = MAX(Buffer->Buffer[(y+1)*Buffer->ResX*3+x*3],
                        MAX(Buffer->Buffer[(y+1)*Buffer->ResX*3+x*3],
                            Buffer->Buffer[(y+1)*Buffer->ResX*3+x*3]));

               break;
         }

         if (p1 < Lowest) p1 = Lowest;
         if (p2 < Lowest) p2 = Lowest;
         if (p3 < Lowest) p3 = Lowest;
         if (p4 < Lowest) p4 = Lowest;

         p1 = (double)Range/255.0*p1;
         p2 = (double)Range/255.0*p2;
         p3 = (double)Range/255.0*p3;
         p4 = (double)Range/255.0*p4;

         fprintf( FilePointer, "polygon\n{\n   points 3\n");
         fprintf( FilePointer, "   vertex %d %lf %d\n",   x, p1,   y);
         fprintf( FilePointer, "   vertex %d %lf %d\n", x+1, p2,   y);
         fprintf( FilePointer, "   vertex %d %lf %d\n", x+1, p3, y+1);
         fprintf( FilePointer, "}\n");                   

         fprintf( FilePointer, "polygon\n{\n   points 3\n");
         fprintf( FilePointer, "   vertex %d %lf %d\n", x+1, p3, y+1);
         fprintf( FilePointer, "   vertex %d %lf %d\n",   x, p4, y+1);
         fprintf( FilePointer, "   vertex %d %lf %d\n",   x, p1,   y);
         fprintf( FilePointer, "}\n");
      }

      ShowPercent(Buffer->ResY, y);
   }

   fclose( FilePointer );

   printf( "\nTerrain generation done\n" );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [TERRAIN.C   ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/


