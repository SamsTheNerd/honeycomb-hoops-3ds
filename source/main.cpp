#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <citro2d.h>
#include <3ds.h>
#include "graphics.h"
#include "utils.h"
#include "game.h"
#include "testLevels.h"
#include <algorithm>
#include <malloc.h>
#include <errno.h>
#include <stdarg.h>
#include <unistd.h>

#include <fcntl.h>

#include <sys/types.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// stuff for 3dslink debugging
#define SOC_ALIGN       0x1000
#define SOC_BUFFERSIZE  0x100000

static u32 *SOC_buffer = NULL;
s32 sock = -1, csock = -1;

__attribute__((format(printf,1,2)))
void failExit(const char *fmt, ...);


//---------------------------------------------------------------------------------
void socShutdown() {
//---------------------------------------------------------------------------------
	printf("waiting for socExit...\n");
	socExit();

}

int main(int argc, char* argv[])
{

	GfxObj gfx;
	graphicsInit(&gfx);
	int ret;
	// allocate buffer for SOC service
	SOC_buffer = (u32*)memalign(SOC_ALIGN, SOC_BUFFERSIZE);

	if(SOC_buffer == NULL) {
		failExit("memalign: failed to allocate\n");
	}

	// Now intialise soc:u service
	if ((ret = socInit(SOC_buffer, SOC_BUFFERSIZE)) != 0) {
    	failExit("socInit: 0x%08X\n", (unsigned int)ret);
	}

	// register socShutdown to run at exit
	// atexit functions execute in reverse order so this runs before gfxExit
	atexit(socShutdown);


	link3dsStdio();
	// consoleInit(GFX_TOP, NULL);
	// printf("Hello, world!\n");

	std::vector<Level> levels;
	Result rc = romfsInit();
	if (rc){
		printf("romfsInit: %08lX\n", rc);
		// exit(0);
	} else {
		printf("romfs Init Successful!\n");
		// levels = parsePuzzlePack("romfs:/puzzles.txt");
	}

	Game game;
	game.level = testLevel1;

	touchPosition touch;

	HexCoord lastPosition;
	bool isDrawing = false;
    
    //Read the touch screen coordinates
    hidTouchRead(&touch);

	float hexRad = innerHexRadius(game.level.radius, SCREEN_HEIGHT/2);
	float detectRangeSq = 3/4*hexRad*1*hexRad*1;

	// Main loop
	while (aptMainLoop())
	{
		hidScanInput();

		// Your code goes here
		u32 kDown = hidKeysDown();
		if (kDown & KEY_START)
			break; // break in order to return to hbmenu

		// printf("\x1b[1;1HSimple citro2d shapes example");
		// printf("\x1b[2;1HCPU:     %6.2f%%\x1b[K", C3D_GetProcessingTime()*6.0f);
		// printf("\x1b[3;1HGPU:     %6.2f%%\x1b[K", C3D_GetDrawingTime()*6.0f);
		// printf("\x1b[4;1HCmdBuf:  %6.2f%%\x1b[K", C3D_GetCmdBufUsage()*100.0f);

		//Read the touch screen coordinates
		
		hidTouchRead(&touch);
		if(touch.px <= 0 || touch.py <= 0){
			isDrawing = false;
		} else {
			HexCoord onHex = screenPosToHexCoord(touch.px, touch.py, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, game.level.radius, SCREEN_HEIGHT/2);
			if(hexDistance({0,0}, onHex) <= game.level.radius){
				// printf("onHex (q: %d, r: %d) | last (q: %d, r: %d) | isDrawing: %d\n", onHex.q, onHex.r, lastPosition.q, lastPosition.r, isDrawing);
				if(isDrawing && onHex != lastPosition){
					// we've moved! update our lines
					if(hexDistance(onHex, lastPosition) == 1){
						HexLine line = validateHexLine(onHex, lastPosition);
						auto alreadyInThereItr = std::find(game.lines.begin(), game.lines.end(), line);
						if(alreadyInThereItr != game.lines.end()){
							game.lines.erase(alreadyInThereItr);
						} else {
							game.lines.push_back(line);
						}
						game.victory = validateGameSolution(&game);
					}
				}
				isDrawing = true;
				lastPosition = onHex;
			} else {
				isDrawing = false;
			}
		}

		drawGame(&gfx, &game);
	}

	// can probably just do this here idk?
	romfsExit();
	graphicsUninit(&gfx);
	return 0;
}

//---------------------------------------------------------------------------------
void failExit(const char *fmt, ...) {
//---------------------------------------------------------------------------------

	if(sock>0) close(sock);
	if(csock>0) close(csock);

	va_list ap;

	printf(CONSOLE_RED);
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	printf(CONSOLE_RESET);
	printf("\nPress B to exit\n");

	while (aptMainLoop()) {
		gspWaitForVBlank();
		hidScanInput();

		u32 kDown = hidKeysDown();
		if (kDown & KEY_B) exit(0);
	}
}
