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
  ±   [VALS.C      ] - Sets internal system values                           ±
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

void  SetModeVal( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "The Current Mode is:  " );

      switch( VideoMode )
      {
         case BIOS:
            printf( "BIOS\n\n" );
            break;

         case VESA:
            printf( "VESA\n\n" );
            break;

         case _MRES256COLOR:
            printf( "11\n\n" );
            break;

         case _URES256COLOR:
            printf( "12\n\n" );
            break;

         case _VRES256COLOR:
            printf( "13\n\n" );
            break;

         case _SVRES256COLOR:
            printf( "15\n\n" );
            break;

         case _XRES256COLOR:
            printf( "17\n\n" );
            break;
      }

      printf( "Modes available:\n" );
      printf( "   11.......320 x 200, 256 color\n" );
      printf( "   12.......640 x 400, 256 color\n" );
      printf( "   13.......640 x 480, 256 color\n" );
      printf( "   15.......800 x 600, 256 color\n" );
      printf( "   17......1024 x 768, 256 color\n" );
      printf( "   BIOS....BIOS mode\n" );
      printf( "   VESA....VESA mode\n" );
      return;
   }

   strupr( Parms[1] );

   if (!strcmp( Parms[1], "BIOS" ))
   {
      VideoMode = BIOS;
      VideoColors = BIOSCols;
      ColorResolution = 64;
      return;
   }

   if (!strcmp( Parms[1], "VESA" ))
   {
      if (!VESAEnable)
      {
         printf( "This board does not have VESA capabilities - Ignoring command\n" );
         return;
      }

      VideoMode = VESA;
      VideoColors = VESACols;

      if (VESACols == 256)
         ColorResolution = 64;
      else
         ColorResolution = 256;

      return;
   }

   switch (atoi(Parms[1]))
   {
      case 11:
         VideoMode = _MRES256COLOR;
         VideoColors = 256;
         ColorResolution = 64;
         break;

      case 12:
         VideoMode = _URES256COLOR;
         VideoColors = 256;
         ColorResolution = 64;
         break;

      case 13:
         VideoMode = _VRES256COLOR;
         VideoColors = 256;
         ColorResolution = 64;
         break;

      case 15:
         VideoMode = _SVRES256COLOR;
         VideoColors = 256;
         ColorResolution = 64;
         break;

      case 17:
         VideoMode = _XRES256COLOR;
         VideoColors = 256;
         ColorResolution = 64;
         break;

      default:
         printf( "Uknown Mode\n\n" );
         printf( "Modes available:\n" );
         printf( "   11.......320 x 200, 256 color\n" );
         printf( "   12.......640 x 400, 256 color\n" );
         printf( "   13.......640 x 480, 256 color\n" );
         printf( "   15.......800 x 600, 256 color\n" );
         printf( "   17......1024 x 768, 256 color\n" );
         printf( "   BIOS....BIOS mode\n" );
         printf( "   VESA....VESA mode\n" );
         break;
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetColorCount( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Current displayable colors:  %d\n", VideoColors );
      return;
   }

   if (atol(Parms[1]) > 0 && atol(Parms[1]) < (256*256*256) )
      VideoColors = atol(Parms[1]);
   else
      printf( "Invalid color count (%ld).  Valid range is 1 - %ld\n", atol(Parms[1]), 256*256*256-1 );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetGammaCorrection( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Current gamma correction value:  %lf\n", GammaCorrectionValue );
      return;
   }

   if (atof(Parms[1]) >= 0 && atof(Parms[1]) < 20 )
      GammaCorrectionValue = atof(Parms[1]);
   else
      printf( "Invalid gamma correction value (%lf).  Valid range is 0.0 - 20.0\n", atof(Parms[1]), 256*256*256-1 );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetColorRes( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Current color resolution is %d\n", ColorResolution );
      return;
   }

   if (atoi( Parms[1] ) > 0 && atoi( Parms[1] ) < 257)
      ColorResolution = atoi( Parms[1] );
   else
      printf( "Invalid color resolution (%d).  Valid range is 1 - 256\n", atoi(Parms[1]) );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetBIOSInfo( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   i;

   if (ParmCount > 3)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Current Settings:\n" );
      printf( "    BIOS Video Mode   :  %Xh (%d)\n", BIOSMode, BIOSMode );
      printf( "    Resolution        :  %dx%d\n", BIOSResX, BIOSResY );
      printf( "    Displayable Colors:  %d\n\n", BIOSCols );
      InternalHelp( "BIOSINFO" );
      return;
   }

   strupr( Parms[1] );

   sscanf( Parms[1], "%X", &i );

   if (i < 1 && i > 255)
   {
      printf( "Invalid mode number (%d).  Valid range is 1 - 255\n", i);
      return;
   }

   if (ParmCount > 1)
   {
      if (atol(Parms[2]) < 1 && atol(Parms[2]) > 500000)
      {                                                                                  
         printf( "Invalid x resolution (%ld).  Valid range is 1 - 500000\n", atol(Parms[3]));
         return;
      }
   }

   if (ParmCount > 2)
   {
      if (atol(Parms[3]) < 1 && atol(Parms[3]) > 500000)
      {
         printf( "Invalid y resolution (%ld).  Valid range is 1 - 500000\n", atol(Parms[4]));
         return;
      }
   }

   BIOSMode = i;
   BIOSCols = 256;

   if (ParmCount > 1)
      BIOSResX = atol(Parms[2]);

   if (ParmCount > 2)
      BIOSResY = atol(Parms[3]);

   if (VideoMode == BIOS)
   {
      VideoColors = BIOSCols;
      ColorResolution = 64;
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetVESAInfo( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   Mode;

   if (!VESAEnable)
   {
      printf( "This board does not have VESA capabilities - Ignoring command\n" );
      return;
   }

   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      ListVESAModes( );

      printf( "- MORE -\r" ); if (!getch()) getch();

      ListVESAModeInfo( );

      printf( "- MORE -\r" ); if (!getch()) getch(); printf( "        \r" );

      InternalHelp( "VESAINFO" );

      return;
   }

   strupr( Parms[1] );

   sscanf( Parms[1], "%X", &Mode );

   if (TestVESAMode(Mode))
   {
      GetVESAInformation( Mode, VESAInfo, VESAModeInfo );

      VESAMode = Mode;
      VESAResX = VESAModeInfo->ResX;
      VESAResY = VESAModeInfo->ResY;
      VESACols = 1 << VESAModeInfo->BitsPerPixel;

      if (VideoMode == VESA)
      {
         VideoColors = VESACols;

         if (VESACols == 256)
            ColorResolution = 64;
         else
            ColorResolution = 256;
      }
   }
   else
   {
      printf( "Invalid VESA Mode (%Xh)\n\n", Mode );
      return;
   }

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetPercent( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Percents are %s", PercentSwitch ? "ON\n":"OFF\n");
      return;
   }

   if (!strcmp(Parms[1], "ON"))
   {
      PercentSwitch = 1;
      return;
   }

   if (!strcmp(Parms[1], "OFF"))
   {
      PercentSwitch = 0;
      return;
   }

   printf( "Invalid parameter:  \"%s\"\n", Parms[1] );
   InternalHelp( "PERCENT" );
   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetVesaReturns( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Vesa returns are %s", VESAReturns ? "ON\n":"OFF\n");
      return;
   }

   if (!strcmp(Parms[1], "ON"))
   {
      VESAReturns = 1;
   }
   else if (!strcmp(Parms[1], "OFF"))
   {
      VESAReturns = 0;
   }
   else
   {
      printf( "Invalid parameter:  \"%s\"\n", Parms[1] );
   }

   VESAEnable = GetVESAInformation( VESAMode, VESAInfo, VESAModeInfo );

   if (VESAEnable)
      printf( "VESA Extensions found - Enabling VESA capabilities\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetFilterFile( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      printf( "Current filter file:  %s\n", FilterFileName);
      return;
   }

   strcpy( FilterFileName, Parms[1] );

   printf( "Filter file name set to:  %s\n", FilterFileName );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  SetPromptModifier( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount )
{
int   Key;

   if (ParmCount > 1)
      printf( "[Ignoring extra parameters]\n" );

   if (ParmCount < 1)
   {
      if (PromptModifier[0] )
      {
         printf( "Current prompt modifier:  \"%s\"\n\n", PromptModifier);

         printf( "Erase (y/N)? " );

         Key = getch( );

         if (!Key)
            getch();
         else if (Key == 'y' || Key == 'Y')
            PromptModifier[0] = '\0';

         printf( "%c\n", Key );
      }
      else
         printf( "Currently, there is no prompt modifier\n" );

      return;
   }

   strcpy( PromptModifier, Parms[1] );

   printf( "Prompt modifier set to:  %s\n", PromptModifier );

   return;
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [VALS.C      ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
