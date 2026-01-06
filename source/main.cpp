#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <citro2d.h>
#include <3ds.h>
#include "graphics.h"
#include "utils.h"
#include "game.h"
#include "gamestates.h"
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
	} else {
		printf("romfs Init Successful!\n");
		levels = parsePuzzlePack("romfs:/puzzles.txt");
	}

	graphicsInit(&gfx);

	Game game;
	game.level = levels[0];

	touchPosition touch;
    
    //Read the touch screen coordinates
    hidTouchRead(&touch);

	float hexRad = innerHexRadius(game.level.radius, SCREEN_HEIGHT/2);

	GameState* currentState = new SplashState();
	GlobalGameData gameData;
	gameData.levels = levels;
	
	// Main loop
	while (aptMainLoop())
	{
		hidScanInput();

		// Your code goes here
		u32 kDown = hidKeysHeld();
		if ((kDown & KEY_START) && (kDown & KEY_SELECT))
			break; // break in order to return to hbmenu

		optional<GameState*> newStateMaybe = currentState->tick(&gameData);
		if(newStateMaybe.has_value()){
			printf("changing?\n");
			delete currentState;
			currentState = *newStateMaybe;
		}

		currentState->draw(&gfx, &gameData);

	}
	delete currentState;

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
