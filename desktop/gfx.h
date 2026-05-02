/******************************************************************************
BINIAX GRAPHICS-RELATED DEFINITIONS
COPYRIGHT JORDAN TUZSUZOV, (C) 2005-2009

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.

LICENSE ORIGIN : http://www.gzip.org/zlib/zlib_license.html

For complete product license refer to LICENSE.TXT file

******************************************************************************/

#ifndef _BNX_GFX_H
#define _BNX_GFX_H

/******************************************************************************
INCLUDES
******************************************************************************/

#include "inc.h"

#include <SDL.h>
#include <SDL_image.h>

/******************************************************************************
LAYOUT VARIANT - selected at compile time via -DBNX_HANDHELD
******************************************************************************/
/* Both variants render into an offscreen logical surface; SDL_RenderSetLogicalSize
   then scales/letterboxes the canvas onto the real panel resolution. */

#ifdef BNX_HANDHELD

/* 640x480 logical canvas, asset folder data/graphics_handheld/ */

#define cGfxScreenX		640
#define cGfxScreenY		480
#define cGfxAssetPath	"data/graphics_handheld/"

#define cGfxZeroX		26
#define cGfxZeroY		422
#define cGfxNextPlusX	38
#define cGfxShieldPlusX	0
#define cGfxPairPlusX	102
#define cGfxPairPlusY	-51
#define cGfxPlayerPlusX	19
#define cGfxMarkerPlusX	56
#define cGfxMarkerPlusY	-51

/* Font: source sheet stays at original 16x32 cells (256x256 sheet); display
   cells are smaller, SDL_BlitScaled does nearest-neighbour at draw time. */
#define cGfxFontSrcX	16
#define cGfxFontSrcY	32
#define cGfxFontSizeX	13
#define cGfxFontSizeY	26

#define cGfxInfoBar		24
#define cGfxSpray		240

#define cGfxScoreX		24
#define cGfxScoreY		43
#define cGfxBestX		264
#define cGfxBestY		43
#define cGfxScore1X		24
#define cGfxScore1Y		22
#define cGfxScore2X		24
#define cGfxScore2Y		54

#define cGfxMoveCX		552
#define cGfxMoveCY		148
#define cGfxLegendX		546
#define cGfxLegendY		120

#define cGfxOptionX		266
#define cGfxOptionY		192
#define cGfxOptionDY	29
#define cGfxMessageX	60
#define cGfxMessageY	168
#define cGfxRunsLeftY	456
#define cGfxClearsAX	547
#define cGfxClearsAY	264
#define cGfxClearsTX	547
#define cGfxClearsTY	436

#define cGfxHelpY		6
#define cGfxHelpDY		24

#define cGfxParticleSpeed	24
#define cGfxParticleMinSp	8
#define cGfxParticleFall	3

#define cGfxJTextSpeed		-8

#define cGfxRoadmapBX		77
#define cGfxRoadmapBY		263
#define cGfxRoadmapDY		-41
#define cGfxRoadmapBSize	40

#define cGfxKeyboardX		148
#define cGfxKeyboardY1		252
#define cGfxKeyboardY2		148

#else /* !BNX_HANDHELD - default 800x600 desktop build */

#define cGfxScreenX		800
#define cGfxScreenY		600
#define cGfxAssetPath	"data/graphics/"

#define cGfxZeroX		32
#define cGfxZeroY		527
#define cGfxNextPlusX	48
#define cGfxShieldPlusX	0
#define cGfxPairPlusX	128
#define cGfxPairPlusY	-64
#define cGfxPlayerPlusX	24
#define cGfxMarkerPlusX	70
#define cGfxMarkerPlusY	-64

/* Identity scale - source and display cells match. SDL_BlitScaled at 1:1 is
   equivalent to plain SDL_BlitSurface. */
#define cGfxFontSrcX	16
#define cGfxFontSrcY	32
#define cGfxFontSizeX	16
#define cGfxFontSizeY	32

#define cGfxInfoBar		30
#define cGfxSpray		300

#define cGfxScoreX		30
#define cGfxScoreY		54
#define cGfxBestX		330
#define cGfxBestY		54
#define cGfxScore1X		30
#define cGfxScore1Y		28
#define cGfxScore2X		30
#define cGfxScore2Y		68

#define cGfxMoveCX		690
#define cGfxMoveCY		185
#define cGfxLegendX		683
#define cGfxLegendY		150

#define cGfxOptionX		332
#define cGfxOptionY		240
#define cGfxOptionDY	36
#define cGfxMessageX	75
#define cGfxMessageY	210
#define cGfxRunsLeftY	570
#define cGfxClearsAX	684
#define cGfxClearsAY	330
#define cGfxClearsTX	684
#define cGfxClearsTY	545

#define cGfxHelpY		7
#define cGfxHelpDY		30

#define cGfxParticleSpeed	30
#define cGfxParticleMinSp	10
#define cGfxParticleFall	4

#define cGfxJTextSpeed		-10

#define cGfxRoadmapBX		96
#define cGfxRoadmapBY		329
#define cGfxRoadmapDY		-51
#define cGfxRoadmapBSize	50

#define cGfxKeyboardX		185
#define cGfxKeyboardY1		315
#define cGfxKeyboardY2		185

#endif /* BNX_HANDHELD */

/******************************************************************************
SHARED CONSTANTS - identical for both build variants
******************************************************************************/

#define cGfxColorDepth	32
#define cGfxFontTileX	14
#define cGfxFontTileY	10
#define cGfxSpraySize	5

#define cGfxRunsLeftX	( cGfxScreenX >> 1 )

#define cGfxHelpX		( cGfxScreenX >> 1 )
#define cGfxHelpLines	(( cGfxScreenY - cGfxHelpY ) / cGfxHelpDY)
#define cGfxHelpPage	(cGfxHelpLines >> 1)

#define cGfxMenuEffect	500

#define cGfxFall		4
#define cGfxShake		3
#define cGfxCursors		2

#define cGfxBrickElement 4
#define cGfxMaxElements ( cMaxElements + 1 )

#define cGfxWinBlending	200

#define cGfxCursorSpeed	3
#define cGfxMaxTextLine	128

#define cGfxMaxPartTime		60
#define cGfxExePartTime		6
#define cGfxParticleSet		4
#define cGfxMaxParticles	cGridX * cGridY
#define cGfxParticleLife	50
#define cGfxParticleState	3

#define cGfxMaxWave			16
#define cGfxStrLen			200

#define cGfxMaxAlpha		255
#define cGfxAlphaStep		16
#define cGfxWelcomeWait		1200

#define cGfxJTextLive		30

#define cGfxRoadmapIter		32

#define cGfxKeyGridX		10
#define cGfxKeyGridY		4
#define cGfxHofNoKeyboard	0
#define cGfxHofKeyboardUp	1
#define cGfxHofKeyboardDn	2

#define cGfxTutorialSteps	12

/* Touch / mouse hit-boxes (in logical canvas coordinates, per layout variant). */
enum {
	cGfxIndField = 0,
	cGfxIndEscape,
	cGfxIndSpaceR,
	cGfxIndSpaceT,
	cGfxIndMax,
};
typedef struct BNX_BOX
{
	BNX_INT16	x1;
	BNX_INT16	y1;
	BNX_INT16	x2;
	BNX_INT16	y2;
} BNX_BOX;

#ifdef BNX_HANDHELD
static BNX_BOX _BNX_BOXES[ cGfxIndMax ] = {
	{  14, 102, 525, 470 },
	{ 572,   0, 640,  32 },
	{ 544, 248, 624, 304 },
	{ 544, 412, 624, 464 }
};
static BNX_BOX _BNX_MENU_BOXES[ cMaxOptions ] = {
	{ 146, 232, 380, 251 },
	{ 168, 258, 360, 278 },
	{ 167, 289, 360, 309 },
	{ 193, 316, 336, 336 },
	{ 186, 344, 341, 366 },
	{ 237, 374, 291, 394 },
	{ 236, 402, 290, 422 }
};
#else
static BNX_BOX _BNX_BOXES[ cGfxIndMax ] = {
	{ 18, 128, 656, 588 },
	{ 715, 0, 800, 40 },
	{ 680, 310, 780, 380 },
	{ 680, 515, 780, 580 }
};
static BNX_BOX _BNX_MENU_BOXES[ cMaxOptions ] = {
	{ 183, 290, 475, 314 },
	{ 210, 323, 450, 348 },
	{ 209, 361, 450, 386 },
	{ 241, 395, 420, 420 },
	{ 232, 430, 426, 457 },
	{ 296, 468, 364, 492 },
	{ 295, 503, 362, 528 }
};
#endif

static char virtualKBD[ cGfxKeyGridY ][ cGfxKeyGridX ] = {
	"1234567890",
	"QWERTYUIOP",
	"ASDFGHJKLe",
	"ZXCVBNM  b",
};

/******************************************************************************
LOCAL GRAPHICS DATA (VIDEO BUFFERS, IMAGES, FONTS, ETC.)
******************************************************************************/

typedef char BNX_HELPLINE[ cGfxMaxTextLine ];

typedef struct BNX_PARTICLE
{
	BNX_INT16	x[ cGfxParticleSet ];
	BNX_INT16	y[ cGfxParticleSet ];
	BNX_INT16	dx[ cGfxParticleSet ];
	BNX_INT16	dy[ cGfxParticleSet ];
	BNX_INT16	status;

} BNX_PARTICLE;

typedef struct BNX_JUMPYTEXT
{
	BNX_INT16	x;
	BNX_INT16	y;
	BNX_INT16	index;
	BNX_INT16	downtime;
} BNX_JUMPYTEXT;

typedef struct BNX_GFX
{
	/* SDL2 plumbing: render into an offscreen logical surface, upload to a
	   streaming texture, let SDL_RenderSetLogicalSize handle scaling. */
	SDL_Window		*window;
	SDL_Renderer	*renderer;
	SDL_Texture		*frame;

	SDL_Surface		*screen;	/* Logical backbuffer (800x600 or 640x480). */

	SDL_Surface		*logo;
	SDL_Surface		*splash;
	SDL_Surface		*roadmap;
	SDL_Surface		*help;
	SDL_Surface		*window_img;	/* "window" sprite (renamed to avoid SDL_Window collision) */

	SDL_Surface		*background[ cMaxModes ];
	SDL_Surface		*elements[ cGfxMaxElements ];
	SDL_Surface		*movecount;
	SDL_Surface		*cursors[ cGfxCursors ];
	SDL_Surface		*markers[ cMaxPlayers ];
	SDL_Surface		*part[ cGfxParticleState ];

	SDL_Surface		*font;
	SDL_Surface		*keyboard;

	BNX_HELPLINE	*helptxt;
	BNX_INT16		helplin;

	BNX_JUMPYTEXT	jtext;

	BNX_PARTICLE	particle[ cGfxMaxParticles ];

} BNX_GFX;

extern BNX_GFX _Gfx;

/******************************************************************************
PUBLIC FUNCTIONS
******************************************************************************/

BNX_BOOL gfxInit();

void gfxUpdate();

void gfxRenderEntry( void );

void gfxRenderMenu( const BNX_INT16 option );

void gfxRenderHelp( BNX_INT16 *line );

void gfxRenderHof( BNX_HALL *hof, BNX_INT16 hofview );

void gfxRenderGame( BNX_GAME *game );

void gfxPrintText( BNX_INT16 x, BNX_INT16 y, const char *text );

void gfxPrintTextWave( BNX_INT16 x, BNX_INT16 y, const char *text, BNX_INT16 start );

void gfxMessageBox( BNX_INT16 x, BNX_INT16 y, const char *text );

void gfxGetVirtualKey( BNX_GAME *game, BNX_INP *inp );

void gfxGetVirtualChar( BNX_GAME *game, BNX_INP *inp );

BNX_INT16 gfxGetMenuOption( BNX_INP *inp );

void gfxGetHelpPen( BNX_INP *inp );

/******************************************************************************
HELPER FUNCTIONS
******************************************************************************/

#endif
