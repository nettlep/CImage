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
  ±   [LATEXTRN.H  ] - Externals for LATEX library                           ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

extern   GLOBS LATXGlobals;

extern   void  (*LATXTexturedFlatHLine)(INT Width, CHR *Data, FXD Bx1, FXD By1, FXD Bx2, FXD By2, INT Sx1, INT Sx2, INT Sy, INT ShadeVal);
extern   void  (*LATXTexturedGouraudHLine)();

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// Internal globals

extern   INT   GourBitmapWidth;
extern   CHR   *GourData;
extern   INT   GourBx1;
extern   INT   GourBy1;
extern   INT   GourBx2;
extern   INT   GourBy2;
extern   INT   GourSx1;
extern   INT   GourSx2;
extern   INT   GourSy;
extern   INT   GourShadeValFrom;
extern   INT   GourShadeValTo;
extern   CHR   *PaletteTable;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

extern   RGB      GlobPalette[MAXCOLOR];
extern   OCTREE   *GlobOctTree;
extern   INT      GlobSize;
extern   INT      GlobReduceLevel;
extern   INT      GlobLeafLevel;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [LATEXTRN.H  ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
