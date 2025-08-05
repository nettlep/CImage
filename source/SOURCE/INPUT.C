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
  ±   [INPUT.C     ] - Command line input routines                           ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <conio.h>
#include <io.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <direct.h>
#include <time.h>
#include <dos.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

static   int   ParseString( char *String );
static   void  PrintPrompt( void );
static   void  FindLabel( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount );

char aghyu[] = {"zzasdfqasdfxasdfgg\n"};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

static   FILE  *GlobalFilePointer;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   InputCommandLine( )
{
char  TempString[PARM_SIZE];

   if (Exceptions)
   {
      BadBeep();
      BadBeep();
      printf( "\n\nWARNING:  %ld EXCEPTION(S) HAVE OCCURED SINCE LAST INPUT!\n", Exceptions );
      printf( "          [press a key to acknowledge]\n\n" );
      BadBeep();
      BadBeep();

      if (!getch())getch();

      Exceptions = 0;
      printf( "[exception counter reset]\n" );
   }

   PrintPrompt( );

   TempString[0] = 255 - 3;
   cgets( TempString );
   printf( "\n" );

   return (ParseString( &TempString[2] ));
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  PrintPrompt( )
{
int   i;
time_t ltime;
struct tm *TimePtr;
char  *tPrompt, Prompt[132], *Directory, Drive[3], Time[80], Date[80], Temp[80];

   if (!BatchEcho)
      return;

   Directory = getcwd( NULL, 0 );
   sprintf( Drive, "%c:", Directory[0] );

   time( &ltime );
   TimePtr = localtime( &ltime );

   _asctime( TimePtr, Time );
   strncpy( Temp, &Time[11], 8 );
   Temp[8] = '\0';
   strcat( Temp, ".00" );
   strcpy( Time, Temp );

   _asctime( TimePtr, Date );
   strncpy( Temp, Date, 3 );
   Temp[3] = ' ';
   sprintf( &Temp[4], "%02d-%02d-%02d", TimePtr->tm_mon+1, TimePtr->tm_mday, TimePtr->tm_year+1900 );
   strcpy( Date, Temp );

   tPrompt = GetVariable( "XDEBUGX" );

   if ( tPrompt )
   {
      if (!strcmp( tPrompt, "ON" ))
      {
         printf( "[DEBUG] " );
         DebugMode = 1;
      }
      else
      {
         DebugMode = 0;
      }
   }

   printf( PromptModifier );
   memset( Prompt, 0, sizeof(Prompt) );

   if (tPrompt = getenv( "PROMPT" ))
   {
      for( i = 0; i < strlen(tPrompt); i++ )
         if (tPrompt[i] == '$')
         {
            i++;

            if( tPrompt[i] == 'Q' || tPrompt[i] == 'q' )
               strcat (Prompt, "=" );
            else if( tPrompt[i] == '$' )
               strcat (Prompt, "$" );
            else if( tPrompt[i] == 'T' || tPrompt[i] == 't' )
               strcat (Prompt, Time );
            else if( tPrompt[i] == 'D' || tPrompt[i] == 'd' )
               strcat (Prompt, Date );
            else if( tPrompt[i] == 'P' || tPrompt[i] == 'p' )
               strcat (Prompt, Directory );
            else if( tPrompt[i] == 'V' || tPrompt[i] == 'v' )
               strcat (Prompt, "1.0" );
            else if( tPrompt[i] == 'N' || tPrompt[i] == 'N' )
               strcat (Prompt, Drive );
            else if( tPrompt[i] == 'G' || tPrompt[i] == 'g' )
               strcat (Prompt, ">" );
            else if( tPrompt[i] == 'L' || tPrompt[i] == 'l' )
               strcat (Prompt, "<" );
            else if( tPrompt[i] == 'B' || tPrompt[i] == 'b' )
               strcat (Prompt, "|" );
            else if( tPrompt[i] == '_' )
               strcat (Prompt, "\n" );
            else if( tPrompt[i] == 'E' || tPrompt[i] == 'e' )
               strcat (Prompt, "\x1b" );
            else if( tPrompt[i] == 'H' || tPrompt[i] == 'h' )
               Prompt[strlen(Prompt) - 1] = '\0';
         }
         else
         {
               Prompt[strlen(Prompt)] = tPrompt[i];
               Prompt[strlen(Prompt)+1] = '\0';
         }

      printf( Prompt );
   }
   else
   {
      printf( Directory );
      printf( ">" );
   }  

   free( Directory );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   ParseString( char *String )
{
int      i, RetCode = 0;
static   int ErrorLevel = 0;
static   char Parameters[MAX_PARMS][MAX_PARM_LENGTH];

   memset( Parameters, 0, sizeof(Parameters) );

   strupr( String );

   BreakOutVars( String );

   BuildParameters( String, Parameters );

   BreakOutMacros( Parameters );

   if (DebugMode)
   {
      i = 0;

      while( Parameters[i][0] )
      {
         printf( Parameters[i] );
         printf( " " );
         i++;
      }

      printf( "\n" );
   }

// HANDLE IF & IFNOT COMMANDS INTERNALLY, SINCE IT CAUSES A RECURSIVE CALL

   if (!strcmp( Parameters[0], "IF" ))
   {
      if (!strcmp( Parameters[1], "ERRORLEVEL" ))
      {
         if (ErrorLevel == atoi(Parameters[2]))
         {
            for( i = 0; i < MAX_PARMS - 3; i++)
               strcpy( Parameters[i], Parameters[i+3] );
         }
         else
         {
            return 0;
         }
      }
      else if (!strcmp( Parameters[1], "EXIST" ))
      {
         if (!access(Parameters[2], F_OK))
         {
            for( i = 0; i < MAX_PARMS - 3; i++)
               strcpy( Parameters[i], Parameters[i+3] );
         }
         else
         {
            return 0;
         }
      }
      else if (!strcmp( Parameters[2], "==" ))
      {
         if (!strcmp( Parameters[1], Parameters[3] ))
         {
            for( i = 0; i < MAX_PARMS - 4; i++)
               strcpy( Parameters[i], Parameters[i+4] );
         }
         else
         {
            return 0;
         }
      }
      else
      {
         printf( "Syntax error\n" );
         return 0;
      }
   }
   else if (!strcmp( Parameters[0], "IFNOT" ))
   {
      if (!strcmp( Parameters[1], "ERRORLEVEL" ))
      {
         if (ErrorLevel != atoi(Parameters[2]))
         {
            for( i = 0; i < MAX_PARMS - 3; i++)
               strcpy( Parameters[i], Parameters[i+3] );
         }
         else
         {
            return 0;
         }
      }
      else if (!strcmp( Parameters[1], "EXIST" ))
      {
         if (access(Parameters[2], F_OK))
         {
            for( i = 0; i < MAX_PARMS - 3; i++)
               strcpy( Parameters[i], Parameters[i+3] );
         }
         else
         {
            return 0;
         }
      }
      else if (!strcmp( Parameters[2], "==" ))
      {
         if (strcmp( Parameters[1], Parameters[3] ))
         {
            for( i = 0; i < MAX_PARMS - 4; i++)
               strcpy( Parameters[i], Parameters[i+4] );
         }
         else
         {
            return 0;
         }
      }
      else
      {
         printf( "Syntax error\n" );
         return 0;
      }
   }

   if (!strcmp( Parameters[0], "REM" ))
   {
      return 0;
   }
   else if (!strcmp( Parameters[0], "EXIT" ))
   {
      return 1;
   }
   else if (!strcmp( Parameters[0], "Q" ))
   {
      return 1;
   }
   else if (!strcmp( Parameters[0], "QUIT" ))
   {
      return 1;
   }
   else if (*Parameters[0] == '`' )
   {
      *Parameters[0] = ' ';
      DosCommand2( Parameters[0] );
   }
   else if (*Parameters[0] == ':' )
   {
      return 0;
   }
   else if (!strcmp( Parameters[0], "ECHO." ))
   {
      printf( "\n" );
   }
   else if (!strcmp( Parameters[0], "ASK" ))
   {
      ErrorLevel = BatchAsk( Parameters );
   }
   else if (!strcmp( Parameters[0], "LB" ))
   {
      ListBuffers( );
   }
   else if (!strcmp( Parameters[0], "LC" ))
   {
      ListConvolutions( );
   }
   else if (!strcmp( Parameters[0], "PAUSE" ))
   {
      Pause(Parameters, CountParms( Parameters ));
   }
   else if (!strcmp( Parameters[0], "ECHO" ))
   {
      Echo( Parameters, CountParms( Parameters ));
   }
   else if (!strcmp( Parameters[0], "PERCENT" ))
   {
      SetPercent(Parameters, CountParms( Parameters ));
   }
   else if (!strcmp( Parameters[0], "VESARETURNS" ))
   {
      SetVesaReturns(Parameters, CountParms( Parameters ));
   }
   else if (!strcmp( Parameters[0], "LOAD" ))
   {
      LoadGraphicFile( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "TERRAIN" ))
   {
      SaveTerrain( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "TERR" ))
   {
      SaveTerrain( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "OVER" ))
   {
      ColorOverlays( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "OVERLAY" ))
   {
      ColorOverlays( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "FFILE" ))
   {
      SetFilterFile( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "FILTERFILE" ))
   {
      SetFilterFile( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "SAVE" ))
   {
      SaveGraphicFile( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "PMOD" ))
   {
      SetPromptModifier( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "VMODE" ))
   {
      SetModeVal( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "VCOLORS" ))
   {
      SetColorCount( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GAMV" ))
   {
      SetGammaCorrection( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "CRES" ))
   {
      SetColorRes( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "FADE" ))
   {
      MakeFadeImage( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "MERGE" ))
   {
      ColorMerge( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "SET" ))
   {
      VariableSet( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "MACRO" ))
   {
      MacroSet( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "FREE" ))
   {
      FreeBuffer( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "MEM" ))
   {
      AvailableMemory( );
   }
   else if (!strcmp( Parameters[0], "?" ))
   {
      ShowHelp( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "HELP" ))
   {
      ShowHelp( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "FLIP" ))
   {
      FlipBuffer( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "CPY" ))
   {
      CopyBuffer( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "SHOW" ))
   {
      ShowBuffer( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GAMM" ))
   {
      GammaCorrection( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GAMMA" ))
   {
      GammaCorrection( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "BIOS" ))
   {
      SetBIOSInfo( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "BIOSINFO" ))
   {
      SetBIOSInfo( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "PIX" ))
   {
      Pixelize( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "VESA" ))
   {
      SetVESAInfo( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "VESAINFO" ))
   {
      SetVESAInfo( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "NORM" ))
   {
      Normalize( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "NORMALIZE" ))
   {
      Normalize( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "BIN" ))
   {
      Binarize( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GREY" ))
   {
      Grayscale( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GREYSCALE" ))
   {
      Grayscale( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GRAY" ))
   {
      Grayscale( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GRAYSCALE" ))
   {
      Grayscale( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "CONV" ))
   {
      Convolution( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "NEG" ))
   {
      Negate( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "NEGATE" ))
   {
      Negate( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "ADD" ))
   {
      Add( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "SUB" ))
   {
      Subtract( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "SUBTRACT" ))
   {
      Subtract( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "MULT" ))
   {
      Multiply( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "MULTIPLY" ))
   {
      Multiply( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "DIVIDE" ))
   {
      Divide( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "DIV" ))
   {
      Divide( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "BRIGHTEN" ))
   {
      Brighten( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "BRI" ))
   {
      Brighten( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "DARKEN" ))
   {
      Darken( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "DARK" ))
   {
      Darken( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "FILL" ))
   {
      FillColor( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "NOISE" ))
   {
      Noise( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "NOIS" ))
   {
      Noise( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "PLASMA" ))
   {
      Plasma( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "GOTO" ))
   {
      FindLabel( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "RES" ))
   {
      Resample( Parameters, CountParms( Parameters ) );
   }
   else if (!strcmp( Parameters[0], "RESAMPLE" ))
   {
      Resample( Parameters, CountParms( Parameters ) );
   }
   else
   {

      RetCode = RunBatchFile( Parameters );

      if (!RetCode)
         DosCommand( Parameters );
      else if (RetCode == 2)
         return 1;
   }

   return 0;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   CountParms( char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
int   ParmCount = 0;

   while( strlen( Parms[ParmCount+1] ) )
      ParmCount++;

   return ParmCount;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  BuildParameters( char *String, char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
int         i;
char        *ptr;
static char TempStr[PARM_SIZE];

   memset( TempStr, 0, sizeof(TempStr) );
   ptr = String;

   for( i = 0; i < MAX_PARMS; i++ )
   {
      if (sscanf( ptr, "%s", Parms[i] ) == EOF)
         break;

      ptr = &ptr[strcspn(ptr, " ")];            // find first non-space

      if (ptr)
         ptr = &ptr[strspn(ptr, " ")];          // from there, find first space
      else
         break;

      if (!ptr)
         break;
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  UnBuildParameters( char *String, char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
int   i, ParmCount;
                   
   ParmCount = CountParms( Parms ) + 1;

   strcpy( String, Parms[0] );

   for( i = 1; i < ParmCount; i++ )
   {
      strcat( String, " " );
      strcat( String, Parms[i] );
   }
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   RunBatchFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
int      Key, RetCode = 1, tptr, i;
char     FileName[MAX_PARM_LENGTH];
char     LineIn[MAX_PARM_LENGTH];
char     Temp[MAX_PARM_LENGTH];
FILE     *FilePointer;
static   int   BatchRunning = 0;

   BreakHit = 0;

   BatchRunning++;

   strcpy(FileName, Parms[0]);
   strcat(FileName, ".IPB");

   FilePointer = fopen(FileName, "r");

   if (!FilePointer)
   {
      strcpy(FileName, ProgramPath);
      strcat(FileName, "\\");
      strcat(FileName, Parms[0]);
      strcat(FileName, ".IPB");

      FilePointer = fopen(FileName, "r");
   }

   if (FilePointer)
   {
      while( 1 )
      {
         if (BreakHit)
         {
            BreakHit = 0;

            putch(7);
            printf( "\n\n[Break key hit] --> Continue? (Y/n) " );

            Key = getch( );

            printf( "%c\n\n", Key );

            if (!Key)
               getch();
            else if (Key == 'n' || Key == 'N')
               break;
         }

         if (!ReadLine( LineIn, FilePointer ))
            break;

         for( i = 1; i <= 9; i++)
         {
            while(1)
            {
               tptr = strcspn( LineIn, "%" );
               if (LineIn[tptr] == '%' && LineIn[tptr+1] == i+'0')
               {
                  LineIn[tptr] = '\0';
                  sprintf( Temp, "%s%s%s", LineIn, Parms[i], &LineIn[tptr+2]);
                  strcpy( LineIn, Temp );
               }
               else
                  break;
            }
         }

         if (BatchEcho && LineIn[0] != '@')
         {
            PrintPrompt( );
            printf( LineIn );
            printf( "\n" );
         }

         GlobalFilePointer = FilePointer;

         if (LineIn[0] == '@')
         {
            if (ParseString( &LineIn[1] ))
            {
               fclose( FilePointer );
               return 2;
            }
         }
         else
         {
            if (ParseString( LineIn ))
            {
               fclose( FilePointer );
               return 2;
            }
         }
      }
   }
   else
   {
      RetCode = 0;
   }

   BatchRunning--;

   if (!BatchRunning)
      BatchEcho = 1;

   fclose( FilePointer );

   return RetCode;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  FindLabel( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   i, j, found = 0;
long  LastPointer;
char  LineIn[MAX_PARM_LENGTH], GotoLabel[180];
FILE  *FilePointer;

   ParmCount = ParmCount;                       // Supress compiler warnings

   strcpy( GotoLabel, Parms[1] );

   FilePointer = GlobalFilePointer;

   if (!FilePointer)
      return;

   LastPointer = ftell( FilePointer );

   fseek( FilePointer, 0L, SEEK_SET );

   while( 1 )
   {
      if (!ReadLine( LineIn, FilePointer ))
         break;

      if (LineIn[0] != ':')
         continue;

      for( i = 1; LineIn[i] == ' '; i++ );

      if (!LineIn[i])
         continue;

      for( j = i; LineIn[j] && LineIn[j] != ' '; j++ );

      j--;

      if (!strnicmp( &LineIn[i], GotoLabel, j-i+1 ))
      {
         found = 1;
         break;
      }
   }

   if (!found)
      fseek( FilePointer, LastPointer, SEEK_SET );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [INPUT.C     ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
