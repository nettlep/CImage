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

int   main( int argc, char *argv[] )
{
short chksum = 0, chksum2 = 0;
int   i, j, Pos, Length, InFile, err = 0;
char  SerialNumber1[80], SerialNumber2[80], *Buffer, InName[80];

   printf( "Serialize v1.0 -- Serialization program by Paul Nettle.\n" );
   printf( "Copyright 1993 Paul D. Nettle.  All Rights Reserved.\n\n" );

   if (argc != 2)
   {
      printf( "Usage:  Scheck <infile>\n" );
      printf( "   where <infile> is the input file\n" );

      return( err );
   }

   strcpy( InName, argv[1] );

   InFile = open( InName, O_RDONLY|O_BINARY );
   if (!InFile == -1)
   {
      printf( "Fatal Error:  Unable to open input file\n" );
      return( err );
   }

   Length = lseek( InFile, 0L, SEEK_END );
   if (Length == -1)
   {
      printf( "Fatal Error:  Unable to seek input file\n" );
      return( err );
   }

   if (lseek( InFile, 0L, SEEK_SET ) == -1)
   {
      printf( "Fatal Error:  Unable to seek input file\n" );
      return( err );
   }

   Buffer = malloc( Length );
   if (!Buffer)
   {
      printf( "Fatal Error:  Unable to allocate output buffer\n" );
      return( err );
   }

   if (read(InFile, Buffer, Length) != Length)
   {
      printf( "Fatal Error:  Unable to read input file\n" );
      return( err );
   }

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// FIND THE VISIBLE ONE

   for (i = 0; i < Length; i++ )
      if (!memcmp( &Buffer[i], "Serial #:  ", 11 ))
         break;

   if (i >= Length)
   {
      printf( "Fatal Error:  Unable to locate serial number in input file\n" );
      return( err );
   }

   memcpy( SerialNumber1, &Buffer[i+11], 16 );
   SerialNumber1[16] = '\0';

   printf( "Visible Serial Number is:  \"%s\"\n", SerialNumber1 );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// FIND THE ENCRYPTED ONE

   for (i = 0; i < Length; i++ )
      if (!memcmp( &Buffer[i], "", 9 ))
         break;

   if (i >= Length)
   {
      printf( "Fatal Error:  Unable to locate encrypted serial number in input file\n" );
      return( err );
   }

   Pos = i-2;

   for (j = 0, i = Pos+11; i < Pos+11+16; i++, j++)
   {
      chksum += (unsigned char) Buffer[i];
      SerialNumber2[j] = ((unsigned char) (Buffer[i]^0x55) << 5) +
                         ((unsigned char) (Buffer[i]^0x55) >> 3);
   }

   SerialNumber2[16] = '\0';
   printf( "Encrypted Serial Number is:  \"%s\"\n\n", SerialNumber2 );
   if (strcmp( SerialNumber1, SerialNumber2))
   {
      printf( "******************************\n" );
      printf( "*SERIAL NUMBERS DO NOT MATCH!*\n" );
      printf( "******************************\n\n" );
      err++;
   }

   printf( "Calculated checksum on encrypted serial number is:  %d\n", chksum );

   chksum2 = (unsigned char) Buffer[Pos];
   chksum2 *= 256;
   chksum2 += (unsigned char) Buffer[Pos+1] & 0xff;

   printf( "Checksum on encrypted serial number is:  %d\n\n", chksum2 );
   if (chksum != chksum2)
   {
      printf( "*************************\n" );
      printf( "*CHECKSUMS DO NOT MATCH!*\n" );
      printf( "*************************\n\n" );
      err++;
   }

   close( InFile );

   printf( "Processing complete\n" );
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [SERIAL.C    ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
