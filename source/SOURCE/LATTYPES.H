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
  ±   [LATTYPES.H  ] - Types for LATEX library                               ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef  int                  FXD;
typedef  float                FLT;
typedef  double               DBL;
typedef  char                 BYT;
typedef  char                 CHR;
typedef  short int            WRD;
typedef  long int             INT;
typedef  long int             LNG;
typedef  unsigned char        UBYT;
typedef  unsigned short int   UWRD;
typedef  unsigned long int    UINT;
typedef  unsigned long int    ULNG;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef  INT      (* ifunptr)();

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct vesainfo
{

   CHR   Signature[4];
   WRD   Version;
   CHR   *OEMString;
   UBYT  Capabilities[4];
   WRD   *VideoModeList;
   WRD   Available64KBlocks;
   CHR   reserved[236];

} VESA;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct svgainfo
{

   WRD   ModeAttributes;
   UBYT  WinAAttrubutes;
   UBYT  WinBAttrubutes;
   WRD   WinGranularity;
   WRD   WinSize;
   UWRD  WinASegment;
   UWRD  WinBSegment;
   void  *FunctionPointer;
   WRD   BytesPerScanline;

// Optional fields (now mandatory)

   WRD   XResolution;
   WRD   YResolution;
   UBYT  XCharSize;
   UBYT  YCharSize;
   UBYT  NumberOfPlanes;
   UBYT  BitsPerPixel;
   UBYT  NumberOfBanks;
   UBYT  MemoryModel;
   UBYT  BankSize;
   UBYT  NumberOfImagePages;
   UBYT  reserved01;

// New direct color fields

   UBYT  RedMaskSize;
   UBYT  RedFieldPosition;
   UBYT  GreenMaskSize;
   UBYT  GreenFieldPosition;
   UBYT  BlueMaskSize;
   UBYT  BlueFieldPosition;
   UBYT  ReservedMaskSize;
   UBYT  ReservedFieldPosition;
   UBYT  DirectColorModeInfo;

   UBYT  reserved02[216];

// LATEX internal stuff...This is calculated in PRIMS.C

   INT   WinPerScreen;
   INT   WinPerScreenLeftover;
   INT   WinIncrement;

} SVGA;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct vfont
{

   LNG   Offsets[TOTAL_FONT_CHARS];
   CHR   *Font;

} VFONT;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef  struct bmap
{

   CHR   Name[DEF_STR_LEN];
   WRD   Width;
   WRD   Height;
   UBYT  *Data;

} BMAP;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct vector
{

   FXD   dx;
   FXD   dy;
   FXD   dz;

} VEC;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct p2d
{

   FXD   x;
   FXD   y;

} P2D;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct p3d
{

   FXD   x;
   FXD   y;
   FXD   z;

} P3D;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct vertex
{

   P3D   Location;
   P3D   LRotated;

   VEC   Vector;
   VEC   VRotated;

   FXD   Color;
   FXD   AngleToCamera;
   BYT   OnScreen;
   P2D   ScreenPos;

} VER;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct rotation
{

   INT   Roll;
   INT   Pitch;
   INT   Yaw;

} ROT;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct light
{

   CHR   Name[DEF_STR_LEN];
   P3D   Location;
   FXD   Intensity;

} LGT;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct lightlist
{

   INT   Count;
   LGT   *Raw;

} LLS;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct verlist
{

   INT   Count;
   VER   *Raw;

} VLS;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct tri
{

   INT   Vertex1;
   INT   Vertex2;
   INT   Vertex3;
   VEC   Normal;
   VEC   RotatedNormal;
   P3D   Center;
   FXD   Color;
   FXD   AngleToCamera;

   P2D   M1;
   P2D   M2;
   P2D   M3;
   BMAP  *Bitmap;

} TRI;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct trilist
{

   INT   Count;
   TRI   *Raw;

} TLS;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct quad
{

   INT   Vertex1;
   INT   Vertex2;
   INT   Vertex3;
   INT   Vertex4;
   VEC   Normal;
   VEC   RotatedNormal;
   P3D   Center;
   FXD   Color;
   FXD   AngleToCamera;

   P2D   M1;
   P2D   M2;
   P2D   M3;
   P2D   M4;
   BMAP  *Bitmap;

} QUAD;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct quadlist
{

   INT   Count;
   QUAD  *Raw;

} QLS;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct pointlist
{

   INT   Count;
   INT   *Raw;

} PLS;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct boundingbox
{

   FXD   XMin, XMax;
   FXD   YMin, YMax;
   FXD   ZMin, ZMax;

} BBX;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct objectlist
{

   INT   Count;
   struct object *Raw;

} OBL;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct object
{
   CHR   Name[DEF_STR_LEN];                     // Contains text name of object

   FXD   AmbientLight;                          // OBJ's ambient light
   FXD   BaseColor;                             // Base color of solid objects
   LLS   LightList;                             // List of light sources

   BYT   Textured;                              // Flag to texture object

   BYT   ShowBacks;                             // Flag to show backs of prims
   BYT   ShadeModel;                            // Shading model (1=Gouraud)
   BYT   DrawFlags;                             // If 0, not drawn

   ROT   Orientation;                           // Orientation of camera
   VEC   Direction;                             // Unit vector - looking at...
   P3D   Location;                              // Center of object
   P3D   RotationalCenter;                      // Center of object's rotation
   P3D   LookingAt;                             // (Roll)  front of object
   P3D   LookingRight;                          // (Pitch) left of object
   P3D   LookingUp;                             // (Yaw)   above object

   VLS   VertexList;                            // Vertex List
   TLS   TriList;                               // Tris
   QLS   QuadList;                              // Quads
   PLS   PointList;                             // List of points

   INT   Type;                                  // For developer's use
   INT   DevUse[DEV_USE_COUNT];                 // For use by the developer

   BBX   BoundingBox;                           // Bounding Box for object

   struct object *Camera;                       // Only used by Universe Object

   OBL   ChildList;                             // Children

   FXD   Ka;                                    // Ambient reflection coefficient
   FXD   Kd;                                    // Diffuse reflection coefficient
   FXD   Ks;                                    // Specular-reflection coefficient
   FXD   ShineValue;                            // Value passed into MAKEMAP

} OBJ;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct globals
{

   VESA  VESAInfo;
   SVGA  SVGAInfo;

   FXD   fResX, fResY;
   INT   iResX, iResY;

   P2D   Center;
   INT   TotalColors;
   INT   BackgroundColor;
   CHR   *DrawScreen;
   BYT   DetailLevel;

   INT   MapCount;
   CHR   *PaletteTable;
   BMAP  *MapList;

   INT   LightCount;
   LGT   *LightList[MAX_LIGHTS];

   FXD   SineTable[ROT_POINTS+1];
   FXD   CosTable[ROT_POINTS+1];

   INT   IRQ_OkToCopy;
   INT   UseIRQ;

   WRD   Port3x4;

   INT   ScaleFactorX;
   INT   ScaleFactorY;

   INT   InitFlag;
   INT   DebugState;

   INT   ScanlineTable[1024];

} GLOBS;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct objparselist
{

   CHR   Label[10];
   INT   (*Handler)(CHR **FileData, OBJ **Object);

} OBJPARSELIST;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct lgtparselist
{

   CHR   Label[10];
   INT   (*Handler)(CHR **FileData, LGT **Light);

} LGTPARSELIST;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct byteparselist
{
   CHR   Label[10];
   BYT   Value;

} BYTEPARSELIST;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct memreport
{

   INT   InitFlag;
   INT   MaxMemAtOneTime;
   INT   TotalMemInUse;
   INT   TotalElements;

} MEMREP;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct memlist
{
   void  *Address;
   INT   Size;
   char  Owner[MEM_NAME_LEN];
   struct memlist *Next;

} MEMLIST;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct Image
{

   CHR   Used;
   INT   ResX, ResY;
   INT   WindowBorderLeft, WindowBorderTop, WindowBorderRight, WindowBorderBottom;
   INT   WindowLeft, WindowTop, WindowRight, WindowBottom;
   CHR   *Buffer;
   CHR   *Saved;

} IMAGE;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef  struct   pcx_header
{

   UBYT  Identifier;
   UBYT  Version;
   UBYT  Encode;
   UBYT  Bits;
   UWRD  Left, Top, Right, Bottom;
   UWRD  AdapterWidth, AdapterHeight;

} PCXHD;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef  struct   pcx_info
{

   UBYT  VMode;
   UBYT  Planes;
   UWRD  BytesPerLine;
   UBYT  RFU[60];

} PCXIN;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef  struct   pcx_file
{

   PCXHD Header;
   UBYT  Pal16[16*3];
   PCXIN Info;

} PCXFL;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct rgb_values
{

   CHR   Red;
   CHR   Green;
   CHR   Blue;

} RGB;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef struct color_frequencies
{

   INT   R;
   INT   G;
   INT   B;

} CLR_F;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

typedef  struct node                            /* octree node data structure */
{

  UWRD   Leaf;
  UWRD   Level;
  UWRD   ColorIndex;
  UWRD   Children;
  ULNG   ColorCount;
  CLR_F  RGBSum;
  struct node *NextReduceable;
  struct node *Next[8];

} OCTREE;

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [LATTYPES.H  ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
