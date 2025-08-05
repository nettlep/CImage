/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±                                                                          ±
  ±   Copyright (c) 1993 Paul D. Nettle.  All Rights Reserved.               ±
  ±                                                                          ±
  ±   [SERIAL.C    ] - Serialization program                                 ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <conio.h>
#include <fcntl.h>
#include <string.h>
#include <sys\stat.h>

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  main( int argc, char *argv[] )
{
short chksum = 0;
int   i, j, Pos, Length, InFile, OutFile;
char  SerialNumber[80], *Buffer, InName[80], OutName[80];

   printf( "Serialize v1.0 -- Serialization program by Paul Nettle.\n" );
   printf( "Copyright 1993 Paul D. Nettle.  All Rights Reserved.\n\n" );

   if (argc != 4)
   {
      printf( "Usage:  Serial <infile> <outfile> <serial>\n" );
      printf( "   where <infile> is the input file\n" );
      printf( "         <outfile> is the output file\n" );
      printf( "         <serial> is the serial number (in xxxx-xxxx-xxxxxx format)\n" );
      
      return;
   }

   strcpy( InName, argv[1] );
   strcpy( OutName, argv[2] );
   strcpy( SerialNumber, argv[3] );

   if (strlen(SerialNumber) != 16)
   {
      printf( "Fatal Error:  Serial number is not the proper length\n" );
      return;
   }

   InFile = open( InName, O_RDONLY|O_BINARY );
   if (!InFile == -1)
   {
      printf( "Fatal Error:  Unable to open input file\n" );
      return;
   }

   OutFile = open( OutName, O_BINARY|O_RDWR|O_TRUNC|O_CREAT,S_IREAD|S_IWRITE );
   if (OutFile == -1)
   {
      printf( "Fatal Error:  Unable to open output file\n" );
      return;
   }

   Length = lseek( InFile, 0L, SEEK_END );
   if (Length == -1)
   {
      printf( "Fatal Error:  Unable to seek input file\n" );
      return;
   }

   if (lseek( InFile, 0L, SEEK_SET ) == -1)
   {
      printf( "Fatal Error:  Unable to seek input file\n" );
      return;
   }

   Buffer = malloc( Length );
   if (!Buffer)
   {
      printf( "Fatal Error:  Unable to allocate output buffer\n" );
      return;
   }

   if (read(InFile, Buffer, Length) != Length)
   {
      printf( "Fatal Error:  Unable to read input file\n" );
      return;
   }

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// FIND THE VISIBLE ONE

   for (i = 0; i < Length; i++ )
      if (!memcmp( &Buffer[i], "Serial #:  ", 11 ))
         break;

   if (i == Length)
   {
      printf( "Fatal Error:  Unable to locate serial number in input file\n" );
      return;
   }

   memcpy( &Buffer[i+11], SerialNumber, 16 );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// FIND THE ENCRYPTED ONE

   for (i = 0; i < Length; i++ )
      if (!memcmp( &Buffer[i], "zz", 11 ))
         break;

   if (i == Length)
   {
      printf( "Fatal Error:  Unable to locate encrypted serial number in input file\n" );
      return;
   }

   Pos = i;

   for (j = 0, i = Pos+11; i < Pos+11+16; i++, j++)
   {
      Buffer[i] = (((unsigned char) SerialNumber[j] << 3) +
                  ((unsigned char) SerialNumber[j] >> 5)) ^ 0x55;
      chksum += (unsigned char) Buffer[i];
   }

   Buffer[Pos] = (char) (chksum >> 8);
   Buffer[Pos+1] = (char) (chksum & 0xff);

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// WRITE OUT THE FILE

   if (write(OutFile, Buffer, Length) != Length)
   {
      printf( "Fatal Error:  Unable to write output file\n" );
      return;
   }

   close( InFile );
   close( OutFile );

   printf( "Processing complete\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [SERIAL.C    ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
