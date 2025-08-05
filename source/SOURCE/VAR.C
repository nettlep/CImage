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
  ±   [VAR.C       ] - Image processor's system variable functions           ±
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

static   VARL  VarList = {NULL, NULL, NULL};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  VariableSet( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   i;
char  NewVal[128];
void  *t;
VARL  *Prev, *Current;

   if ( ParmCount < 1 )
   {
      printf( "Invalid number of parameters\n" );
      InternalHelp( "SET" );

      Current = &VarList;

      printf( "Current Environment Variables:\n" );

      if (Current->Name == NULL)
         printf( "None.\n" );

      while( Current->Name != NULL )
      {
         printf( "%s=%s\n", Current->Name, Current->Value );
         Current = Current->Next;
      }

      return;
   }

   // Just variable name?  Clear it.

   else if ( ParmCount < 2 )
   {
      sprintf( NewVal, "%s", Parms[2] );

      for( i = 3; i <= ParmCount; i++ )
      {
         strcat( NewVal, " " ); 
         strcat( NewVal, Parms[i] );
      }

      Prev = NULL;
      Current = &VarList;

      while( Current->Name )
      {
         if (!strcmp( Parms[1], Current->Name ))
         {
            free( Current->Name );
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
                  Current->Name = Current->Next->Name;
                  Current->Value = Current->Next->Value;

                  if (Current->Next->Next)
                  {
                     t = (void *) Current->Next;
                     Current->Next = Current->Next->Next;
                     free( t );
                  }
                  else
                  {
                     Current->Next->Name = NULL;
                     Current->Next->Value = NULL;
                  }
               }
               else
               {
                  free( Current->Name );
                  Current->Name = NULL;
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
      sprintf( NewVal, "%s", Parms[2] );

      for( i = 3; i <= ParmCount; i++ )
      {
         strcat( NewVal, " " ); 
         strcat( NewVal, Parms[i] );
      }

      Current = &VarList;

      // Already there?  Replace?

      while( Current->Name )
      {
         if (!strcmp( Parms[1], Current->Name ))
         {
            t = (void *) Current->Value;

            if (!(t = malloc( strlen( NewVal ) + 1 )))
            {
               printf ( "Not enough memory to change variable\n" );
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

      if (!(Prev->Next = (VARL *) malloc(sizeof(VARL))))
      {
         printf ( "Not enough memory to add variable\n" );
         return;
      }

      if (!(Prev->Value = malloc(strlen( NewVal ) + 1)))
      {
         printf ( "Not enough memory to add variable\n" );
         free (Prev->Next);
         free (Prev);
         return;
      }

      if (!(Prev->Name = malloc(strlen( Parms[2] ) + 1)))
      {
         printf ( "Not enough memory to add variable\n" );
         free (Prev);
         free (Prev->Next);
         free (Prev->Value);
         return;
      }

      Prev->Next->Name = NULL;
      Prev->Next->Value = NULL;
      Prev->Next->Next = NULL;

      strcpy( Current->Name, Parms[1] );
      strcpy( Current->Value, NewVal );

      return;
   }
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

char *GetVariable( char *VariableName )
{
char  Temp[132];
VARL  *Current;

   Current = &VarList;

   strcpy( Temp, VariableName );
   strupr( Temp );

   while( Current->Name )
   {
      if (!strcmp( Temp, Current->Name ))
         return Current->Value;

      Current = Current->Next;
   }

   return NULL;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  BreakOutVars( char *String )
{
int   Done = 0;
char  Temp[257], TempName[80], *ptr;
VARL  *Current;

   Current = &VarList;

   while( !Done )
   {
      strcpy( Temp, String );

      Done = 1;

      while( Current->Name )
      {
         sprintf( TempName, "%%%s%%", Current->Name );

         if (ptr = strstr( Temp, TempName ))
         {
            memmove(&ptr[strlen(Current->Value)], &ptr[strlen(TempName)], strlen(&ptr[strlen(TempName)])+1);
            memmove(ptr, Current->Value, strlen(Current->Value));

            Done = 0;
            break;
         }

         Current = Current->Next;
      }

      if (!Done)
         strcpy( String, Temp );
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [VAR.C       ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

