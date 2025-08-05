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
  ±   [MACROS.C    ] - Image processor's system macros                       ±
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

static   MACL  MacList = {NULL, NULL, NULL};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  MacroSet( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   i, j;
char  NewVal[128];
void  *t;
MACL  *Prev, *Current;

   if ( ParmCount < 1 )
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "MACRO" );

      Current = &MacList;

      printf( "Current Macros:\n" );

      if (Current->Macro == NULL)
         printf( "None.\n" );

      while( Current->Macro != NULL )
      {
         printf( "%s=%s\n", Current->Macro, Current->Value );
         Current = Current->Next;
      }

      return;
   }

   // Just macro name?  Clear it.

   else if ( ParmCount < 2 )
   {
      sprintf( NewVal, "%s", Parms[2] );

      for( i = 3; i <= ParmCount; i++ )
      {
         strcat( NewVal, " " ); 
         strcat( NewVal, Parms[i] );
      }

      Prev = NULL;
      Current = &MacList;

      while( Current->Macro )
      {
         if (!strcmp( Parms[1], Current->Macro ))
         {
            free( Current->Macro );
            free( Current->Value );

            if (Prev)
            {
               Prev->Next = Current->Next;
               free( Current );
            }
            else
            {
               if (Current->Next)
               {
                  Current->Macro = Current->Next->Macro;
                  Current->Value = Current->Next->Value;

                  if (Current->Next->Next)
                  {
                     t = (void *) Current->Next;
                     Current->Next = Current->Next->Next;
                     free( t );
                  }
                  else
                  {
                     Current->Next->Macro = NULL;
                     Current->Next->Value = NULL;
                  }
               }
               else
               {
                  free( Current->Macro );
                  Current->Macro = NULL;
                  free( Current->Value );
                  Current->Value = NULL;
               }
            }

            return;
         }
         else
         {
            Prev = Current;
            Current = Current->Next;
         }
      }
   }

   // Add/Replace it.

   else
   {
      for( i = 2; i <= ParmCount; i++ )
         for( j = 0; j < strlen(Parms[i]); j++ )
            if (Parms[i][j] == '^')
               Parms[i][j] = ';';

      sprintf( NewVal, "%s", Parms[2] );

      for( i = 3; i <= ParmCount; i++ )
      {
         strcat( NewVal, " " ); 
         strcat( NewVal, Parms[i] );
      }

      Current = &MacList;

      // Already there?  Replace?

      while( Current->Macro )
      {
         if (!strcmp( Parms[1], Current->Macro ))
         {
            t = (void *) Current->Value;

            if (!(t = malloc( strlen( NewVal ) + 1 )))
            {
               printf ( "Not enough memory to change macro\n" );
               return;
            }

            free( Current->Value );

            Current->Value = (char *) t;

            strcpy( Current->Value, NewVal );

            return;
         }

         if ( Current->Next )
            Current = Current->Next;
         else
            break;
      }

      Prev = Current;

      // Not found, so add it.

      if (!(Prev->Next = (MACL *) malloc(sizeof(MACL))))
      {
         printf ( "Not enough memory to add macro\n" );
         return;
      }

      if (!(Prev->Value = malloc(strlen( NewVal ) + 1)))
      {
         printf ( "Not enough memory to add macro\n" );
         free (Prev->Next);
         free (Prev);
         return;
      }

      if (!(Prev->Macro = malloc(strlen( Parms[2] ) + 1)))
      {
         printf ( "Not enough memory to add macro\n" );
         free (Prev);
         free (Prev->Next);
         free (Prev->Value);
         return;
      }

      Prev->Next->Macro = NULL;
      Prev->Next->Value = NULL;
      Prev->Next->Next = NULL;

      strcpy( Current->Macro, Parms[1] );
      strcpy( Current->Value, NewVal );

      return;
   }
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

char *GetMacro( char *MacroName )
{
char  Temp[132];
MACL  *Current;

   Current = &MacList;

   strcpy( Temp, MacroName );
   strupr( Temp );

   while( Current->Macro )
   {
      if (!strcmp( Temp, Current->Macro ))
         return Current->Value;

      Current = Current->Next;
   }

   return NULL;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  BreakOutMacros( char Parms[MAX_PARMS][MAX_PARM_LENGTH] )
{
int         i, NewParmCount, cprm = 0;
char        *ptr;
static char TempString[PARM_SIZE];
static char NewParms[MAX_PARMS][MAX_PARM_LENGTH];

   while( 1 )
   {
      if (!Parms[cprm][0])
         break;

      ptr = GetMacro( Parms[cprm] );

      if (ptr)
      {
         strcpy( TempString, ptr );

         BuildParameters( TempString, NewParms );
         NewParmCount = CountParms( NewParms ) + 1;

         // Need to insert?
         if (NewParmCount > 1)
         {
            for( i = MAX_PARMS-1; i > cprm; i-- )
               strcpy( Parms[i+NewParmCount-1], Parms[i] );

            for( i = cprm; i < NewParmCount+cprm; i++ )
               strcpy( Parms[i], NewParms[i-cprm] );
         }
         else
         {
            strcpy( Parms[cprm], NewParms[0] );
         }

         cprm = 0;
      }
      else
      {
         cprm++;
      }
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [VAR.C       ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

