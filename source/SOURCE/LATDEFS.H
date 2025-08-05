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
  ±   [LATDEFS.H   ] - Definitions for LATEX library                         ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

// Each customer gets two versions of the library.  One with and one without
// the following #define

//#define  RELEASE

#define  IO_BUFFER_SIZE       1024

#define  FOREVER              for(;;)

#define  LATEX_DEBUG_FILE     "LATEX.DBG"
#define  ERR_FILE             "LATEX.ERR"
#define  MEM_FILE             "LATEX.MEM"

#define  MOUSE_INT            0x33

#define  MOUSE_INIT           0x0000
#define  MOUSE_READ_INF       0x0003
#define  MOUSE_SET_POS        0x0004
#define  MOUSE_SET_COL        0x0008
#define  MOUSE_SET_ROW        0x0007

#define  INT_VB               0x02
#define  VGA_STATUS_REGISTER  0x3C2

#define  INT_A00              0x20
#define  EOI                  0x20

#define  ROT_POINTS           (360*4)

#define  DEF_DELTA            1000

#define  DRAW_TRI             0x01
#define  DRAW_QUAD            0x02
#define  DRAW_POINTS          0x04
#define  DRAW_ALL             0x07
#define  DRAW_NONE            0x00

#define  VESA_INT             0x10
#define  VIDEO_INT            0x10
#define  GET_VESA_INFO        0x00
#define  GET_SVGA_INFO        0x01
#define  SET_SVGA_MODE        0x02
#define  GET_SVGA_MODE        0x03
#define  SET_VID_WINDOW       0x05
#define  GET_VID_WINDOW       0x05

#define  TOTAL_FONT_CHARS     96
#define  FONT_CHAR_OFFSET     ' '

#define  MEM_NAME_LEN         20

#define  MAP_NAME_LEN         20
#define  MAP_COLORS           256
#define  MAP_SHADES           64 // if this changes so do the asm files...

#define  USD_LINE_LENGTH      512
#define  USD_FILE_CHUNK       1024

#define  DEV_USE_COUNT        10

#define  MAX_LIGHTS           100

#define  BACKFACE_ANGLE       (FLT_TO_FXD(-0.2))

#define  DEF_STR_LEN          (40)

#define  INIT_VAL             0x1234

#define  DEFAULT_SCALE_FACTOR_X 200
#define  DEFAULT_SCALE_FACTOR_Y 200

#define  MAX_TRANS_DEPTH      1000

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define  DEBUG_NONE           0
#define  DEBUG_BASIC          0x00000001
#define  DEBUG_MEM            0x00000002
#define  DEBUG_FUNCS          0x00000004
#define  DEBUG_ALL            0xffffffff

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#ifndef TRUE
 #define TRUE 1
#endif

#ifndef FALSE
 #define FALSE 0
#endif

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

enum
{

   FLAT = 1,
   GOURAUD

};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

enum
{

   SOLID = 0,
   TEXTURED

};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

enum
{

   DETAIL_DOUBLEBOTH = 0,
   DETAIL_DOUBLEHORIZ,
   DETAIL_DOUBLEVERT,
   DETAIL_HIGH,

};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

enum
{

   PARSE_STOP = 0,
   PARSE_CONTINUE,
   PARSE_BRACE_BEG,
   PARSE_BRACE_END

};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define  LE_NONE        0

enum
{

LE_NOMEM = 400,
LE_MEMLEAK,
LE_NOMEMOFF,
LE_NOTAVAIL,
LE_NOCREATE,
LE_VINOTAVAIL,
LE_SINOTAVAIL,
LE_MODENOTAVAIL,
LE_GMODENOTAVAIL,
LE_SWNOTAVAIL,
LE_GWNOTAVAIL,
LE_NOMAPFILE,
LE_NOMAPREAD,
LE_NOMAPSEEK,
LE_MAPNOTFOUND,
LE_NOUSDOPEN,
LE_NOUSDOPENINC,
LE_USDSYNTAX,
LE_RANGE,
LE_NOERROPEN,
LE_NOERRRESET,
LE_VFAIL,
LE_AFAIL,
LE_NOMOUSE,
LE_BADIMAGE,
LE_BADTGATYPE,
LE_INVALIDFILETYPE,
LE_INVALIDGIFFILE,
LE_NOCOMPBMP,
LE_NOGIFINTERLACE,
LE_NOMEMIMG,
LE_NOMEMPAL,
LE_NOOPEN,
LE_NOREAD,
LE_NOTBMP,
LE_NOTPCX,
LE_NOTPCX256,
LE_NOTPCXENCODE,
LE_NOWRITE,
LE_BADCODE,
LE_UNKNOWN

};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

// The following modes are defined with XXXX_YYY where XXXX is the vertical
// resolution, and YYY is the number of colors.

enum
{

VESA_MODE_200_256 = 0xFF,
VESA_MODE_400_256,
VESA_MODE_480_256,
VESA_MODE_600_16,
VESA_MODE_600_256,
VESA_MODE_768_16,
VESA_MODE_768_256,
VESA_MODE_1024_16,
VESA_MODE_1024_256,
VESA_MODE_TEXT01,
VESA_MODE_TEXT02,
VESA_MODE_TEXT03,
VESA_MODE_TEXT04,
VESA_MODE_TEXT05,
VESA_MODE_200_32K,
VESA_MODE_200_64K,
VESA_MODE_200_16M,
VESA_MODE_480_32K,
VESA_MODE_480_64K,
VESA_MODE_480_16M,
VESA_MODE_600_32K,
VESA_MODE_600_64K,
VESA_MODE_600_16M,
VESA_MODE_768_32K,
VESA_MODE_768_64K,
VESA_MODE_768_16M,
VESA_MODE_1024_32K,
VESA_MODE_1024_64K,
VESA_MODE_1024_16M

};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

enum{
   IMAGETYPE_IPI,
   IMAGETYPE_TGA,
   IMAGETYPE_BMP,
   IMAGETYPE_IMG,
   IMAGETYPE_GIF,
   IMAGETYPE_G24,
   IMAGETYPE_PCX,
   IMAGETYPE_UNKNOWN
};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

enum{
   TOP_DOWN,
   BOTTOM_UP
};

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// Misc. GIF defines

#define  LOCAL_MAP            (0x80)
#define  INTERLACE            (0x40)
#define  MAX_CODES            4095

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// Misc. octree quantization defines

#define  TESTBIT(a,i) (((a)&(1<<(i)))>>(i))
#define  MAXCOLOR     256                        /* max number of colors */
#define  MAXDEPTH     7                          /* max depth of octree - 1 */
#define  MAXCOLS      2048                       /* max width of image */

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

#define  MAXCOLREGVAL          63
#define  MAX256PALETTECOLORS   256

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [LATDEFS.H   ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
