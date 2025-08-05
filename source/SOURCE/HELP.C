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
  ±   [HELP.C      ] - Help functions                                        ±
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

int   ReadHelpLine( char *Line, FILE *FilePointer );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ShowHelp(char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount)
{
int   CurrentLine = 0, Found = 0;
char  Topic[280], HelpFileName[180], LineIn[280], Temp[280];
FILE  *FilePointer;

   if (ParmCount > 1)
      printf( "Ignoring extra parameters\n" );

   if (ParmCount < 1)
      strcpy( Topic, "GENERAL" );
   else
      strcpy( Topic, Parms[1] );

   strupr( Topic );

   strcpy( HelpFileName, DEFAULT_HELP_FILE );

// READ FILTER FILE

   FilePointer = fopen(HelpFileName, "rb");

   if(!FilePointer)
   {
      sprintf( LineIn, "%s\\%s", ProgramPath, HelpFileName );

      strcpy( HelpFileName, LineIn );

      FilePointer = fopen(HelpFileName, "rb");

      if(!FilePointer)
      {
         printf( "Unable to open help file %s\n", HelpFileName );
         return;
      }
   }

   while( !Found )
   {
      if (!ReadLine( LineIn, FilePointer))
         break;

      if (LineIn[0] != ':')
         continue;

      sscanf( &LineIn[1], "%s", Temp );

      if (!strcmp( Topic, Temp )) 
         Found = 1;
   }

   if (!Found)
   {
      printf( "Unable to find help topic %s in file %s\n", Topic, HelpFileName );
      fclose( FilePointer );
      return;
   }

   while( 1 )
   {
      if (!ReadHelpLine( LineIn, FilePointer))
         break;

      if (LineIn[0] == ';')
         continue;

      if (LineIn[0] == ':')
         break;

      printf( "%s\n", LineIn );

      if (CurrentLine++ > 22)
      {
         CurrentLine = 0;
         printf( "- MORE -\r" );
         if (!getch()) getch();
         printf( "        \r" );
      }
   }

   fclose( FilePointer );

   printf( "\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   ReadHelpLine( char *Line, FILE *FilePointer )
{
int   count = 0;
char  inchar;

   while(1)
   {
      inchar = fgetc( FilePointer );

      if (inchar == '\n')
      {
         Line[count] = '\0';
         return 1;
      }

      if (feof( FilePointer ))
      {
         Line[count] = '\0';
         return 0;
      }
      else
      {
         Line[count++] = inchar;
      }
   }
}
 
/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  InternalHelp( char *Topic )
{
static   char  Parameters[MAX_PARMS][MAX_PARM_LENGTH];

   strcpy( Parameters[1], Topic );   
   ShowHelp( Parameters, 1 );
}
 
/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [HELP.C      ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
