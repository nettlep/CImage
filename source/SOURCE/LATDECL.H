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
  ±   [LATDECL.H   ] - Fuction declarations for LATEX library                ±
  ±                                                                          ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// BUFFIO.C

INT   LATXRead( INT Handle, CHR *Buffer, INT Length );
void  LATXFlushBuffer( void );
INT   LATXWrite( INT Handle, CHR *Buffer, INT Length );
INT   LATXSeek( INT Handle, LNG Offset, INT Origin );
INT   LATXOpen( CHR *FileName, INT Flags1, INT Flags2 );
INT   LATXClose( INT Handle );
CHR   *LATXReadString( INT Handle, CHR *Buffer, INT MaxLength );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// COLOR.C

void  LATXGetVertexInformation( OBJ *Object, P3D *CameraLoc, FXD ColorRange );
void  LATXCalcObjectProjection( VLS *VList, OBJ *Universe );
void  LATXGetTriInformation( OBJ *Object, P3D *CameraLoc, FXD ColorRange );
void  LATXGetQuadInformation( OBJ *Object, P3D *CameraLoc, FXD ColorRange );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// DECODER.C

INT   LATXGifDecoder(void *FilePointer, INT LineWidth, CHR *Buffer, INT ImgWidth, ifunptr WriteLine);

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// DRAW.C

void  LATXDrawObject( OBJ *Object, OBJ *Universe );
void  LATXDrawGouraudTriSet( OBJ *Object );
void  LATXDrawFlatTriSet( OBJ *Object );
void  LATXDrawGouraudQuadSet( OBJ *Object );
void  LATXDrawFlatQuadSet( OBJ *Object );
void  LATXDrawPointsSet( OBJ *Object );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// ENCODER.C

INT   LATXGifEncoder( CHR *FName, INT GWidth, INT GHeight, RGB *Palette, ifunptr GetPixel );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// ERRORS.C

CHR   *LATXGetErrorString( WRD ErrorCode );
void  _LATXFatalError( CHR *File, INT Line, INT ErrorCode, CHR *Notes );
void  LATXResetErrorFile( void );
void  _LATXLogError( CHR *File, INT Line, INT ErrorCode, CHR *Notes );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// FLAT.C

void  LATXTexturedFlatHLineHighDetail( INT Width, CHR *Data, FXD Bx1, FXD By1, FXD Bx2, FXD By2, INT Sx1, INT Sx2, INT Sy, INT ShadeVal );
void  LATXTexturedFlatHLineDoubleHoriz( INT Width, CHR *Data, FXD Bx1, FXD By1, FXD Bx2, FXD By2, INT Sx1, INT Sx2, INT Sy, INT ShadeVal );
void  LATXTexturedFlatHLineDoubleVert( INT Width, CHR *Data, FXD Bx1, FXD By1, FXD Bx2, FXD By2, INT Sx1, INT Sx2, INT Sy, INT ShadeVal );
void  LATXTexturedFlatHLineDoubleBoth( INT Width, CHR *Data, FXD Bx1, FXD By1, FXD Bx2, FXD By2, INT Sx1, INT Sx2, INT Sy, INT ShadeVal );
void  LATXTexturedFlatTri( BMAP *Bitmap, FXD Sx1, FXD Sy1, FXD Sx2, FXD Sy2, FXD Sx3, FXD Sy3, FXD Bx1, FXD By1, FXD Bx2, FXD By2, FXD Bx3, FXD By3, INT ShadeVal);
void  LATXTexturedFlatFlatToPoint( BMAP *Bitmap, FXD Sx1, FXD Sx2, FXD STop, FXD Sx3, FXD SBottom, FXD Bx1, FXD By1, FXD Bx2, FXD By2, FXD Bx3, FXD By3, INT ShadeVal);
void  LATXTexturedFlatPointToFlat( BMAP *Bitmap, FXD Sx1, FXD STop, FXD Sx3, FXD Sx4, FXD SBottom, FXD Bx1, FXD By1, FXD Bx3, FXD By3, FXD Bx4, FXD By4, INT ShadeVal);
void  LATXSolidFlatHLine( INT Sx1, INT Sx2, INT Sy, INT Color, INT ShadeVal );
void  LATXSolidFlatTri( FXD Sx1, FXD Sy1, FXD Sx2, FXD Sy2, FXD Sx3, FXD Sy3, INT Color, INT ShadeVal);
void  LATXSolidFlatFlatToPoint( FXD Sx1, FXD Sx2, FXD STop, FXD Sx3, FXD SBottom, INT Color, INT ShadeVal);
void  LATXSolidFlatPointToFlat( FXD Sx1, FXD STop, FXD Sx3, FXD Sx4, FXD SBottom, INT Color, INT ShadeVal);

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// GLOBALS.C

void  LATXInitGlobals( void );
void  LATXSetDebugStateFromFile( void );
INT   LATXGetDebugState( void );
void  LATXSetDebugState( INT State );
void  LATXSetDetailLevel( BYT Detail );
BYT   LATXGetDetailLevel( void );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// GOURAUD.C

void  LATXTexturedGouraudHLineHighDetail( void );
void  LATXTexturedGouraudHLineDoubleHoriz( void );
void  LATXTexturedGouraudHLineDoubleVert( void );
void  LATXTexturedGouraudHLineDoubleBoth( void );
void  LATXTexturedGouraudTri( BMAP *Bitmap, FXD Sx1, FXD Sy1, FXD Sx2, FXD Sy2, FXD Sx3, FXD Sy3, FXD Bx1, FXD By1, FXD Bx2, FXD By2, FXD Bx3, FXD By3, FXD ShadeVal1, FXD ShadeVal2, FXD ShadeVal3);
void  LATXTexturedGouraudFlatToPoint( BMAP *Bitmap, FXD Sx1, FXD Sx2, FXD STop, FXD Sx3, FXD SBottom, FXD Bx1, FXD By1, FXD Bx2, FXD By2, FXD Bx3, FXD By3, FXD ShadeVal1, FXD ShadeVal2, FXD ShadeVal3);
void  LATXTexturedGouraudPointToFlat( BMAP *Bitmap, FXD Sx1, FXD STop, FXD Sx3, FXD Sx4, FXD SBottom, FXD Bx1, FXD By1, FXD Bx3, FXD By3, FXD Bx4, FXD By4, FXD ShadeVal1, FXD ShadeVal3, FXD ShadeVal4);
void  LATXSolidGouraudHLine( INT Color, INT Sx1, INT Sx2, INT Sy, FXD ShadeValFrom, FXD ShadeValTo );
void  LATXSolidGouraudTri( INT Color, FXD Sx1, FXD Sy1, FXD Sx2, FXD Sy2, FXD Sx3, FXD Sy3, FXD ShadeVal1, FXD ShadeVal2, FXD ShadeVal3);
void  LATXSolidGouraudFlatToPoint( INT Color, FXD Sx1, FXD Sx2, FXD STop, FXD Sx3, FXD SBottom, FXD ShadeVal1, FXD ShadeVal2, FXD ShadeVal3);
void  LATXSolidGouraudPointToFlat( INT Color, FXD Sx1, FXD STop, FXD Sx3, FXD Sx4, FXD SBottom, FXD ShadeVal1, FXD ShadeVal3, FXD ShadeVal4);

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// IMAGE.C

INT   LATXGetFileType( CHR *Name );
IMAGE *LATXCreateImage( INT XRes, INT YRes );
void  LATXDestroyImage( IMAGE **Image );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// INT.C

void  LATXInitializeInterrupts( void );
void  LATXResetInterrupts( void );
void  interrupt far LATXInterruptRoutine( );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// INT86.C

void  LATXint86( INT intno, union REGS *InputRegs, union REGS *OutputRegs );
void  LATXint86x( INT intno, union REGS *InputRegs, union REGS *OutputRegs, struct SREGS *sregs );
void  *LATXDMalloc( INT Size );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// LATEX.C

WRD   LATXInit( INT VideoMode );
void  LATXUninit( void );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// LIGHTS.C

LGT   *LATXAddLight( OBJ *Object );
INT   LATXGetLightCount( LLS *Light );
void  LATXSetLightName( LGT *Light, CHR *Name );
CHR   *LATXGetLightName( LGT *Light );
void  LATXSetLightLocation( LGT *Light, P3D *Location );
P3D   *LATXGetLightLocation( LGT *Light);
void  LATXSetLightIntensity( LGT *Light, FXD Intensity );
FXD   LATXGetLightIntensity( LGT *Light);

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// LOAD.C

INT   LATXReadImage( CHR *FileName, IMAGE **Image );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// MAPS.C

INT   LATXSelectMapFile( CHR *MapFileName );
INT   LATXAssignTriMap( CHR *MapName, OBJ *Object, INT Index, P2D Map1, P2D Map2, P2D Map3 );
INT   LATXAssignQuadMap( CHR *MapName, OBJ *Object, INT Index, P2D Map1, P2D Map2, P2D Map3, P2D Map4 );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// MATH.C

FXD   LATXQuadInView( QUAD *Quad, OBJ *Universe );
FXD   LATXTriInView( TRI *Triangle, OBJ *Universe );
FXD   LATXAngleFromVectors( VEC *Vector1, VEC *Vector2 );
void  LATXVectorToUnitVector( VEC *Vector );
FXD   LATXDotProductOfVector(VEC *V);
FXD   LATXDotProductOfVectors(VEC *V1, VEC *V2);
void  LATXGetTriNormalFromVertex( TRI *Triangle, VER *VList, VEC *Vector );
void  LATXGetQuadNormalFromVertex( QUAD *Quad, VER *VList, VEC *Vector );
INT   LATXGetTriDistance( TRI *Triangle, P3D *VList, P3D *FromWhere );
INT   LATXGetDistance( P3D *Point1, P3D *Point2 );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// MEM.C

void  LATXInitMem( void );
void  LATXUninitMem( void );
void  *_LATXMalloc( INT Size, CHR *OwnerFile, INT OwnerLine );
void  *_LATXRealloc( void *Address, INT Size, CHR *OwnerFile, INT OwnerLine );
void  LATXFree( void *Address );
void  LATXMemAdd( void *Address, INT Size, CHR *Owner );
void  LATXDumpMemLog( void );
void  LATXGetMemReport( MEMREP *MemReport );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// MOUSE.C

INT   LATXInitMouse( void );
void  LATXSetMousePosition( INT X, INT Y );
void  LATXSetMouseRange( INT X1, INT X2, INT Y1, INT Y2 );
void  LATXReadMouse( INT *Col, INT *Row, INT *BLeft, INT *BRight );
void  LATXUninitMouse( );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// OBJECTS.C

INT   LATXCreateObject( OBJ **Object );
void  LATXDeleteObject( OBJ **Object );
INT   LATXAddChild( OBJ *Parent );
INT   LATXRemoveChild( OBJ *Parent, INT WhichChild );
OBJ   *LATXGetChild( OBJ *Parent, INT Index );
void  LATXInheritObject( OBJ *Parent, OBJ *Child );
INT   LATXGetChildCount( OBJ *Parent );
void  LATXMakeObjectDefault( OBJ *Child );
INT   LATXGetObjectCount( OBL *Object );
void  LATXSetObjectName( OBJ *Object, CHR *Name );
CHR   *LATXGetObjectName( OBJ *Object );
void  LATXSetObjectAmbientLight( OBJ *Object, FXD Ambient );
FXD   LATXGetObjectAmbientLight( OBJ *Object );
void  LATXSetObjectAmbientReflectCoefficient( OBJ *Object, FXD Ka );
FXD   LATXGetObjectAmbientReflectCoefficient( OBJ *Object );
void  LATXSetObjectDiffuseReflectCoefficient( OBJ *Object, FXD Kd );
FXD   LATXGetObjectDiffuseReflectCoefficient( OBJ *Object );
void  LATXSetObjectSpecularReflectCoefficient( OBJ *Object, FXD Ks );
FXD   LATXGetObjectSpecularReflectCoefficient( OBJ *Object );
void  LATXSetObjectShineCoefficient( OBJ *Object, FXD ShineValue );
FXD   LATXGetObjectShineCoefficient( OBJ *Object );
void  LATXSetObjectBaseColor( OBJ *Object, FXD BaseColor );
FXD   LATXGetObjectBaseColor( OBJ *Object );
void  LATXSetObjectShowBacks( OBJ *Object, BYT ShowBacks );
BYT   LATXGetObjectShowBacks( OBJ *Object );
void  LATXSetObjectShadeModel( OBJ *Object, BYT ShadeModel );
BYT   LATXGetObjectShadeModel( OBJ *Object );
void  LATXSetObjectTextured( OBJ *Object, BYT Textured );
BYT   LATXGetObjectTextured( OBJ *Object );
void  LATXSetObjectDrawFlags( OBJ *Object, BYT DrawFlags );
BYT   LATXGetObjectDrawFlags( OBJ *Object );
void  LATXSetObjectOrientation( OBJ *Object, ROT *Rotation );
ROT   *LATXGetObjectOrientation( OBJ *Object);
void  LATXSetObjectDirection( OBJ *Object, VEC *Direction );
VEC   *LATXGetObjectDirection( OBJ *Object );
void  LATXSetObjectLocation( OBJ *Object, P3D *Location );
P3D   *LATXGetObjectLocation( OBJ *Object);
void  LATXSetObjectRotationalCenter( OBJ *Object, P3D *Center );
P3D   *LATXGetObjectRotationalCenter( OBJ *Object );
void  LATXSetObjectLooking( OBJ *Object, P3D *At, P3D *Right, P3D *Up );
void  LATXGetObjectLooking( OBJ *Object, P3D *At, P3D *Right, P3D *Up );
void  LATXSetObjectType( OBJ *Object, INT Type );
INT   LATXGetObjectType( OBJ *Object );
void  LATXSetObjectDevUse( OBJ *Object, INT Index, INT Value );
INT   LATXGetObjectDevUse( OBJ *Object, INT Index );
INT   LATXSetObjectCamera( OBJ *Object, OBJ *Camera );
OBJ   *LATXGetObjectCamera( OBJ *Object );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// OCTREE.C

void  LATXResetColorReduction(void);
INT   LATXReducePalette( IMAGE *Image );
INT   LATXGenOctree(IMAGE *Image);
void  LATXInitPalette(OCTREE *Tree, INT *Index);
INT   LATXGetClosestColor(UBYT r, UBYT g, UBYT b);
void  LATXKillTree(OCTREE **Tree);

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// POINTS.C

INT   LATXAddObjectPointList(OBJ *Object);
INT   LATXGetPointCount( PLS *PList);
void  LATXSetObjectPointVertices( OBJ *Object, INT Index, INT V );
void  LATXGetObjectPointVertices( OBJ *Object, INT Index, INT *V );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// PRIMS.C

INT   LATXInitScreen( void );
INT   LATXGetVESAInfo( VESA *VESAInfoStruct );
INT   LATXGetSVGAInfo( SVGA *SVGAInfoStruct, INT ModeNumber );
INT   LATXSetMode( INT ModeNumber, INT ClearFlag );
INT   LATXGetMode( INT *ModeNumber );
void  LATXClearScreen( CHR Color );
void  LATXCopyToScreen( CHR *CopyFrom );
void  LATXCopyFromScreen( CHR *CopyTo );
INT   LATXSetVideoWindow( INT WindowFlag, INT WindowPos );
INT   LATXGetVideoWindow( INT WindowFlag, INT *WindowPos );
INT   LATXSetPalette( INT Start, INT Count, CHR *Colors );
INT   LATXGetPalette( INT Start, INT Count, CHR *Colors );
INT   LATXSetTextMode( void );
void  LATXSetPixel( UINT X, UINT Y, CHR Color );
UINT  LATXGetPixel( UINT X, UINT Y );
void  LATXSetPixelScreen( UINT X, UINT Y, CHR Color );
UINT  LATXGetPixelScreen( UINT X, UINT Y );
void  LATXDrawLine( INT X1, INT Y1, INT X2, INT Y2, CHR Color );
void  LATXDrawLineScreen( INT X1, INT Y1, INT X2, INT Y2, CHR Color );
VFONT *LATXRegisterFont( UBYT *Font );
void  LATXDrawText( VFONT *Font, CHR *String, INT X, INT Y );
void  LATXDrawTextScreen( VFONT *Font, CHR *String, INT X, INT Y );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// QUADS.C

INT   LATXAddObjectQuadList(OBJ *Object);
INT   LATXGetQuadCount( QLS *QList);
void  LATXSetObjectQuadVertices( OBJ *Object, INT Index, INT V1, INT V2, INT V3, INT V4 );
void  LATXGetObjectQuadVertices( OBJ *Object, INT Index, INT *V1, INT *V2, INT *V3, INT *V4 );
void  LATXSetObjectQuadNormal( OBJ *Object, INT Index );
void  LATXGetObjectQuadNormal( OBJ *Object, INT Index, VEC *Normal );
void  LATXSetObjectQuadCenter( OBJ *Object, INT Index );
void  LATXGetObjectQuadCenter( OBJ *Object, INT Index, P3D *Center );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// READUSD.C

INT   LATXReadUSD( CHR *FileName, OBJ **Universe );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// RSCALE.C

INT   LATXGet2D( P2D *Point2, VER *Point3, P3D *Location );
void  LATXOrientObject( OBJ *Object, ROT *Rotation );
void  LATXOrientVertList( VLS *VList, P3D *Center, ROT *Rotation, P3D *At, P3D *Up, P3D *Right );
void  LATXOrientTriList( TLS *TriList, P3D *Center, ROT *Rotation, P3D *At, P3D *Up, P3D *Right );
void  LATXOrientQuadList( QLS *QuadList, P3D *Center, ROT *Rotation, P3D *At, P3D *Up, P3D *Right );
void  LATXRotatePoint(P3D *Out, P3D *In, P3D *Center, INT Amount, P3D *AxisPoint );
void  LATXRotateVertex(VER *Out, VER *In, P3D *Center, FXD Amount, P3D *AxisPoint );
void  LATXRotateVector(VEC *Out, VEC *In, P3D *Center, INT Amount, P3D *AxisPoint );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// SAVE.C

INT   LATXWriteImage( CHR *FileName, IMAGE *Image, INT UpsideDownFlag );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// TRIS.C

INT   LATXAddObjectTriList(OBJ *Object);
INT   LATXGetTriCount( TLS *TList);
void  LATXSetObjectTriVertices( OBJ *Object, INT Index, INT V1, INT V2, INT V3 );
void  LATXGetObjectTriVertices( OBJ *Object, INT Index, INT *V1, INT *V2, INT *V3 );
void  LATXSetObjectTriNormal( OBJ *Object, INT Index );
void  LATXGetObjectTriNormal( OBJ *Object, INT Index, VEC *Normal );
void  LATXSetObjectTriCenter( OBJ *Object, INT Index );
void  LATXGetObjectTriCenter( OBJ *Object, INT Index, P3D *Center );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
// VERTICES.C

INT   LATXAddObjectVertex(OBJ *Object);
INT   LATXGetVertexCount( VLS *VList);
void  LATXSetObjectVertex( OBJ *Object, INT Index, VER *Vertex );
INT   LATXGetObjectVertex( OBJ *Object, INT Index, VER *Vertex );

/*±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±
  ±   [LATDECL.H   ] - End Of File                                           ±
  ±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±*/
