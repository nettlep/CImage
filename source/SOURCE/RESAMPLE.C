// Originally released under a custom license.
// This historical re-release is provided under the MIT License.
// See the LICENSE file in the repo root for details.
//
// https://github.com/nettlep
//
/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±                                                                          ±
  ±   Copyright (c) 1997 Paul D. Nettle.  All Rights Reserved.               ±
  ±                                                                          ±
  ±   [Resample.c  ] - Resample routines                                     ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#include <math.h>
#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <dos.h>
#include "cimage.h"

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

void  Resample( char Parms[MAX_PARMS][MAX_PARM_LENGTH], int ParmCount  )
{
int	x, y;
int	NewXRes, NewYRes, OldXRes, OldYRes, inBuf, outBuf;
char	*InVideoBuffer, *OutVideoBuffer, *tempBuf;
char	*tempScanline1, *tempScanline2;
IMAGE	*InBuffer, *OutBuffer;

	if (ParmCount > 4)
		printf( "[ingnoring extra parameters]\n" );

	if (ParmCount < 3)
	{
		printf( "Invalid number of parameters\n" );
		InternalHelp( "RESAMPLE" );
		return;
	}

	NewXRes = atoi(Parms[1]);
	NewYRes = atoi(Parms[2]);
	inBuf   = atoi(Parms[3]);

	if (!ValidBuffer(inBuf))
		return;

	if (!BufferList[inBuf].Used)
	{
		printf( "Input buffer is not in use\n" );
		return;
	}

	InBuffer = &BufferList[inBuf];

	if (NewXRes <= 0)
	{
		printf( "Invalid xres\n" );
		return;
	}

	if (NewYRes <= 0)
	{
		printf( "Invalid yres\n" );
		return;
	}

	if (ParmCount > 3)
	{
		outBuf = atoi(Parms[4]);

		if (!ValidBuffer(outBuf))
			return;

		if (BufferList[outBuf].Used)
		{
			printf( "Output buffer is in use\n" );
			return;
		}
	}
	else
	{
		if ((outBuf = (int) FindFirstBuffer( )) == -1) return;
		printf( "[Buffer %d]\n", outBuf );
	}

	// Allocate output buffer

	OutBuffer         = &BufferList[outBuf];
	OutBuffer->ResX   = NewXRes;
	OutBuffer->ResY   = NewYRes;
	OutBuffer->Buffer = malloc( OutBuffer->ResX * OutBuffer->ResY * 3 );

	if (!OutBuffer->Buffer)
	{
		printf( "Unable to allocate output buffer space\n" );
		return;
	}

	memset( OutBuffer->Buffer, 0, OutBuffer->ResX * OutBuffer->ResY * 3 );
	InVideoBuffer = InBuffer->Buffer;
	OutVideoBuffer = OutBuffer->Buffer;

	OldXRes = InBuffer->ResX;
	OldYRes = InBuffer->ResY;

	// Allocate intermediate buffer (NewXRes x OldYRes)

	tempBuf = malloc(NewXRes * OldYRes * 3);

	if (!tempBuf)
	{
		printf( "Unable to allocate intermediate buffer space\n" );
		return;
	}

	tempScanline1 = malloc(MAX(OldYRes, NewYRes) * 3);

	if (!tempScanline1)
	{
		printf( "Unable to allocate intermediate scanline space\n" );
		return;
	}

	tempScanline2 = malloc(MAX(OldYRes, NewYRes) * 3);

	if (!tempScanline2)
	{
		printf( "Unable to allocate intermediate scanline space\n" );
		return;
	}

	// First pass

	for (y = 0; y < OldYRes; y++)
	{
		resampleSpan(NewXRes, &tempBuf[y*NewXRes*3],
			     OldXRes, &InVideoBuffer[y*OldXRes*3]);
	}

	for (x = 0; x < NewXRes; x++)
	{
		// Copy a column into a scanline

		for (y = 0; y < OldYRes; y++)
		{
			tempScanline1[y*3+0] = tempBuf[(y*NewXRes+x)*3+0];
			tempScanline1[y*3+1] = tempBuf[(y*NewXRes+x)*3+1];
			tempScanline1[y*3+2] = tempBuf[(y*NewXRes+x)*3+2];
		}

		resampleSpan(NewYRes, tempScanline2, OldYRes, tempScanline1);

		// Put it back

		for (y = 0; y < NewYRes; y++)
		{
			OutVideoBuffer[(y*NewXRes+x)*3+0] = tempScanline2[y*3+0];
			OutVideoBuffer[(y*NewXRes+x)*3+1] = tempScanline2[y*3+1];
			OutVideoBuffer[(y*NewXRes+x)*3+2] = tempScanline2[y*3+2];
		}

	}

	free(tempBuf);
	free(tempScanline1);
	free(tempScanline2);

	OutBuffer->Used = 1;
	printf( "\nResample done\n" );
}

// ----------------------------------------------------------------------------

void	resampleSpan( unsigned short dWidth, unsigned char *dst, unsigned short sWidth, unsigned char *src )
{
	if (sWidth >= dWidth)
	{
		int	sCur, i;
		float	ss = 0.0f, se = 0.0f;
		float	sDelta = (float) dWidth / (float) sWidth, dCur = 0.0;
		float	*fDest = (float *) malloc(dWidth * 3 * sizeof(float));
		memset( fDest, 0, dWidth * 3 * sizeof(float) );

		for (sCur = 0; sCur < sWidth; sCur++, dCur += sDelta)
		{
			ss = se;
			se += sDelta;

			if ((int) se == (int) ss)
			{
				fDest[(int)dCur*3+0] += (float) src[sCur*3+0] * sDelta;
				fDest[(int)dCur*3+1] += (float) src[sCur*3+1] * sDelta;
				fDest[(int)dCur*3+2] += (float) src[sCur*3+2] * sDelta;
			}
			else
			{
				fDest[(int)(dCur-0)*3+0] += (float) src[sCur*3+0] * (ceil(ss) - ss);
				fDest[(int)(dCur-0)*3+1] += (float) src[sCur*3+1] * (ceil(ss) - ss);
				fDest[(int)(dCur-0)*3+2] += (float) src[sCur*3+2] * (ceil(ss) - ss);

				if (dCur < dWidth - 1)
				{
					fDest[(int)(dCur+1)*3+0] += (float) src[sCur*3+0] * (se - ceil(ss));
					fDest[(int)(dCur+1)*3+1] += (float) src[sCur*3+1] * (se - ceil(ss));
					fDest[(int)(dCur+1)*3+2] += (float) src[sCur*3+2] * (se - ceil(ss));
				}
			}
		}

		for (i = 0; i < dWidth; i++)
		{
			dst[i*3+0] = fDest[i*3+0];
			dst[i*3+1] = fDest[i*3+1];
			dst[i*3+2] = fDest[i*3+2];
		}

		free(fDest);
	}
	else
	{
		int	dIndex = 0;
		float	count = (float) (sWidth-1) / (float) dWidth;
		float	sIndex = 0.0f;

		while( dIndex++ < dWidth )
		{
			char	*sTemp = &src[(int) sIndex * 3];
			float	multiplier = sIndex - floor(sIndex);
			sIndex += count;

			*(dst++) = ((float) sTemp[0] * (1.0f - multiplier) +
				    (float) sTemp[3] * multiplier);
			*(dst++) = ((float) sTemp[1] * (1.0f - multiplier) +
				    (float) sTemp[4] * multiplier);
			*(dst++) = ((float) sTemp[2] * (1.0f - multiplier) +
				    (float) sTemp[5] * multiplier);
		}
	}
}

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [Resample.c  ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

