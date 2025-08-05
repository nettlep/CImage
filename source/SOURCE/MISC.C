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
  ±   [MISC.C      ] - Miscellaneous functions                               ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <signal.h>
#include <ctype.h>
#include <dos.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  ShowPercent( long Range, long Current )
{
double         Percent;
static   int   LastPercent = 0;

   if (!PercentSwitch)
   {
      return;
   }

   if (Current > Range)
      return;

   Percent = (double) Current / ((double)Range / 100.0);

   if ((int) Percent != LastPercent)
   {
      LastPercent = (int) Percent;
      printf("Completion:  %%%-3d\r", LastPercent ); 
   }
}
  
  
/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  DosCommand( char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
char  String[257];

   UnBuildParameters( String, Parms );

   if (system( String ))
      printf( "Command processor not present or no LOW memory available\n" );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  DosCommand2( char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
char  String[257];

   UnBuildParameters( String, Parms );

   if (system( &String[1] ))
      printf( "Command processor not present or no LOW memory available\n" );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  AvailableMemory( )
{
union    REGS  inregs, outregs;
struct   SREGS sregs;

   inregs.w.ax = 0x0500;
   inregs.x.edi = FP_OFF(&MemInfoStruct);
   sregs.es = FP_SEG(&MemInfoStruct);
   sregs.ds = 0;
   sregs.fs = 0;
   sregs.gs = 0;

   int386x( DPMI_INT, &inregs, &outregs, &sregs );

   printf( "Largest available block of memory:  %d (%Xh)\n", MemInfoStruct.LargestAvailBlock, MemInfoStruct.LargestAvailBlock );
   printf( "    Size of paging/file partition:  %d (%Xh)\n", MemInfoStruct.PagingFileSize, MemInfoStruct.PagingFileSize );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  GoodBeep( void )
{
   sound( 2000 );
   delay( 50 );
   nosound( );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  BadBeep( void )
{
   sound( 100 );
   delay( 500 );
   nosound( );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

int   BatchAsk( char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
int            i, Key;
static   char  String[MAX_PARM_LENGTH*MAX_PARMS];

   UnBuildParameters( String, &Parms[2] );

   printf( String );

   printf( " _\b" );

   Key = getch( );

   printf( "%c\n", Key );

   if (!Key) {getch(); return 0;}

   for( i = 0; i < strlen( Parms[1] ); i++)
      if (toupper(Parms[1][i]) == toupper(Key))
         return i+1;

   return 0;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Pause( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
static   char  String[MAX_PARM_LENGTH*MAX_PARMS];

   UnBuildParameters( String, &Parms[1] );

   if (ParmCount < 1)
      strcpy( String, "Press any key to continue..." );

   printf( String );

   printf( " " );

   if (!getch( )) getch();

   printf( "\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Echo( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
static   char  String[MAX_PARM_LENGTH*MAX_PARMS];

   if (ParmCount < 1)
   {
      printf( "Echo is %s", BatchEcho ? "ON\n":"OFF\n");
      return;
   }

   if (!strcmp(Parms[1], "ON"))
   {
      BatchEcho = 1;
      return;
   }

   if (!strcmp(Parms[1], "OFF"))
   {
      BatchEcho = 0;
      return;
   }

   UnBuildParameters( String, &Parms[1] );
   printf( String );
   printf( "\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [MISC.C      ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
