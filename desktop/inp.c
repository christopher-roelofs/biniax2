/******************************************************************************
BINIAX INPUT-RELATED IMPLEMENTATIONS (SDL2 + GAMEPAD)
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

#include <stdlib.h>
#include <ctype.h>

#include "inc.h"

BNX_INP _Inp;

static SDL_GameController *_Pad = 0;

/* Map a window-space mouse/touch point into the game's 640x480 logical space,
   accounting for SDL_RenderSetLogicalSize letterboxing (and the integer-scale
   black bars when that's enabled). */
static void winToLogical( int winX, int winY, int *lx, int *ly )
{
	int		ww = cGfxScreenX;
	int		wh = cGfxScreenY;
	float	sx = 1.0f, sy = 1.0f;
	float	scale;
	float	dw, dh, ox, oy;

	if ( _Gfx.window != 0 )
	{
		SDL_GetWindowSize( _Gfx.window, &ww, &wh );
	}

	scale = (float) ww / (float) cGfxScreenX;
	if ( (float) wh / (float) cGfxScreenY < scale )
	{
		scale = (float) wh / (float) cGfxScreenY;
	}

	dw = cGfxScreenX * scale;
	dh = cGfxScreenY * scale;
	ox = ( ww - dw ) * 0.5f;
	oy = ( wh - dh ) * 0.5f;

	sx = scale; sy = scale;
	(void) sx; (void) sy;

	*lx = (int) ( ( winX - ox ) / scale );
	*ly = (int) ( ( winY - oy ) / scale );

	if ( *lx < 0 ) *lx = 0;
	if ( *ly < 0 ) *ly = 0;
	if ( *lx >= cGfxScreenX ) *lx = cGfxScreenX - 1;
	if ( *ly >= cGfxScreenY ) *ly = cGfxScreenY - 1;
}

static void openFirstController( void )
{
	int i, n;

	if ( _Pad != 0 ) return;

	n = SDL_NumJoysticks();
	for ( i = 0; i < n; ++i )
	{
		if ( SDL_IsGameController( i ) )
		{
			_Pad = SDL_GameControllerOpen( i );
			if ( _Pad != 0 ) return;
		}
	}
}

BNX_BOOL inpInit()
{
	_Inp.keyUp		= BNX_FALSE;
	_Inp.keyDown	= BNX_FALSE;
	_Inp.keyLeft	= BNX_FALSE;
	_Inp.keyRight	= BNX_FALSE;
	_Inp.keyAltUp	= BNX_FALSE;
	_Inp.keyAltDown	= BNX_FALSE;
	_Inp.keyAltLeft	= BNX_FALSE;
	_Inp.keyAltRight= BNX_FALSE;
	_Inp.keyPageUp	= BNX_FALSE;
	_Inp.keyPageDown= BNX_FALSE;
	_Inp.keyA		= BNX_FALSE;
	_Inp.keyB		= BNX_FALSE;
	_Inp.keyC		= BNX_FALSE;
	_Inp.keyQuit	= BNX_FALSE;
	_Inp.keyDel		= BNX_FALSE;

	_Inp.mousePress	= BNX_FALSE;
	_Inp.mouseX		= 0;
	_Inp.mouseY		= 0;

	_Inp.letter		= 0;

	openFirstController();
	SDL_StartTextInput();

	return BNX_TRUE;
}

void inpUpdate()
{
	SDL_Event	event;
	int			x, y, lx, ly;

	while( SDL_PollEvent( &event ) )
	{
		switch( event.type )
		{
			case SDL_KEYDOWN:
				/* SDL 1.2 had key repeat off unless SDL_EnableKeyRepeat was
				   called (the original never did); SDL2 always sends repeats.
				   Drop them so a held key is one move, as in the original. */
				if ( event.key.repeat != 0 )
				{
					break;
				}
				switch( event.key.keysym.sym )
				{
					case SDLK_SPACE :
						_Inp.keyC		= BNX_TRUE;
						break;
					case SDLK_RETURN :
					case SDLK_KP_ENTER :
						_Inp.keyA		= BNX_TRUE;
						break;
					case SDLK_ESCAPE :
						_Inp.keyB		= BNX_TRUE;
						break;
					case SDLK_KP_8:
					case SDLK_UP :
						_Inp.keyUp		= BNX_TRUE;
						break;
					case SDLK_KP_2:
					case SDLK_DOWN :
						_Inp.keyDown	= BNX_TRUE;
						break;
					case SDLK_KP_4:
					case SDLK_LEFT :
						_Inp.keyLeft	= BNX_TRUE;
						break;
					case SDLK_KP_6:
					case SDLK_RIGHT :
						_Inp.keyRight	= BNX_TRUE;
						break;

					case SDLK_w :
						_Inp.keyAltUp	= BNX_TRUE;
						break;
					case SDLK_s :
						_Inp.keyAltDown	= BNX_TRUE;
						break;
					case SDLK_a :
						_Inp.keyAltLeft	= BNX_TRUE;
						break;
					case SDLK_d :
						_Inp.keyAltRight= BNX_TRUE;
						break;

					case SDLK_BACKSPACE :
					case SDLK_DELETE :
						_Inp.keyDel = BNX_TRUE;
						break;
					case SDLK_PAGEUP :
						_Inp.keyPageUp	= BNX_TRUE;
						break;
					case SDLK_PAGEDOWN :
						_Inp.keyPageDown= BNX_TRUE;
						break;
					default:
						break;
				}
			break;

			case SDL_TEXTINPUT:
			{
				/* Take the first ASCII printable char from the UTF-8 string. */
				unsigned char c = (unsigned char) event.text.text[ 0 ];
				if ( c >= 0x20 && c < 0x80 )
				{
					_Inp.letter = (char) toupper( c );
				}
			}
			break;

			case SDL_CONTROLLERDEVICEADDED:
				if ( _Pad == 0 )
				{
					openFirstController();
				}
			break;

			case SDL_CONTROLLERDEVICEREMOVED:
				if ( _Pad != 0 &&
					 event.cdevice.which == SDL_JoystickInstanceID(
						SDL_GameControllerGetJoystick( _Pad ) ) )
				{
					SDL_GameControllerClose( _Pad );
					_Pad = 0;
				}
			break;

			case SDL_CONTROLLERBUTTONDOWN:
				switch( event.cbutton.button )
				{
					case SDL_CONTROLLER_BUTTON_DPAD_UP:
						_Inp.keyUp = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
						_Inp.keyDown = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
						_Inp.keyLeft = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
						_Inp.keyRight = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_A:
						_Inp.keyA = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_B:
						_Inp.keyB = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_X:
					case SDL_CONTROLLER_BUTTON_Y:
						_Inp.keyC = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_START:
						_Inp.keyA = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_BACK:
						_Inp.keyB = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
						_Inp.keyPageUp = BNX_TRUE; break;
					case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
						_Inp.keyPageDown = BNX_TRUE; break;
					default: break;
				}
			break;

			case SDL_MOUSEBUTTONDOWN :
				_Inp.mousePress = BNX_TRUE;
				winToLogical( event.button.x, event.button.y, &lx, &ly );
				_Inp.mouseX = (BNX_INT16) lx;
				_Inp.mouseY = (BNX_INT16) ly;
			break;

			case SDL_FINGERDOWN :
			{
				int ww = cGfxScreenX, wh = cGfxScreenY;
				if ( _Gfx.window != 0 )
				{
					SDL_GetWindowSize( _Gfx.window, &ww, &wh );
				}
				_Inp.mousePress = BNX_TRUE;
				winToLogical( (int)( event.tfinger.x * ww ),
				              (int)( event.tfinger.y * wh ), &lx, &ly );
				_Inp.mouseX = (BNX_INT16) lx;
				_Inp.mouseY = (BNX_INT16) ly;
			}
			break;

			case SDL_QUIT:
				_Inp.keyQuit = BNX_TRUE;
				SDL_Quit();
				exit( 2 );
			break;

		}
	}

	SDL_GetMouseState( &x, &y );
	winToLogical( x, y, &lx, &ly );
	_Inp.mouseX = (BNX_INT16) lx;
	_Inp.mouseY = (BNX_INT16) ly;
}

BNX_BOOL inpKeyLeft()
{
	if ( _Inp.keyLeft == BNX_TRUE )
	{
		_Inp.keyLeft = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyRight()
{
	if ( _Inp.keyRight == BNX_TRUE )
	{
		_Inp.keyRight = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyUp()
{
	if ( _Inp.keyUp == BNX_TRUE )
	{
		_Inp.keyUp = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyDown()
{
	if ( _Inp.keyDown == BNX_TRUE )
	{
		_Inp.keyDown = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyAltLeft()
{
	if ( _Inp.keyAltLeft == BNX_TRUE )
	{
		_Inp.keyAltLeft = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyAltRight()
{
	if ( _Inp.keyAltRight == BNX_TRUE )
	{
		_Inp.keyAltRight = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyAltUp()
{
	if ( _Inp.keyAltUp == BNX_TRUE )
	{
		_Inp.keyAltUp = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyAltDown()
{
	if ( _Inp.keyAltDown == BNX_TRUE )
	{
		_Inp.keyAltDown = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyA()
{
	if ( _Inp.keyA == BNX_TRUE )
	{
		_Inp.keyA = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyB()
{
	if ( _Inp.keyB == BNX_TRUE )
	{
		_Inp.keyB = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyC()
{
	if ( _Inp.keyC == BNX_TRUE )
	{
		_Inp.keyC = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyPageUp()
{
	if ( _Inp.keyPageUp == BNX_TRUE )
	{
		_Inp.keyPageUp = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyPageDown()
{
	if ( _Inp.keyPageDown == BNX_TRUE )
	{
		_Inp.keyPageDown = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpKeyDel()
{
	if ( _Inp.keyDel == BNX_TRUE )
	{
		_Inp.keyDel = BNX_FALSE;
		return BNX_TRUE;
	}

	return BNX_FALSE;
}

BNX_BOOL inpExit()
{
	return _Inp.keyQuit;
}

char inpGetChar()
{
	char ch = 0;
	if ( _Inp.letter > 0 )
	{
		ch = _Inp.letter;
		_Inp.letter = 0;
	}

	return ch;
}

BNX_INP *inpDirect()
{
	return &_Inp;
}
