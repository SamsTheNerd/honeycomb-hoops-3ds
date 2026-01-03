#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <citro2d.h>
#include <3ds.h>
#include "graphics.h"
#include "utils.h"
#include "game.h"
#include "testLevels.h"

int main(int argc, char* argv[])
{
	gfxInitDefault();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
	// consoleInit(GFX_BOTTOM, NULL);

	// Create screens
	C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
	C3D_RenderTarget* bottom = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT); // side?

	// printf("Hello, world!\n");

	Game game;
	game.level = testLevel1;

	// Main loop
	while (aptMainLoop())
	{
		// gspWaitForVBlank();
		// gfxSwapBuffers();
		hidScanInput();

		// Your code goes here
		u32 kDown = hidKeysDown();
		if (kDown & KEY_START)
			break; // break in order to return to hbmenu

		// printf("\x1b[1;1HSimple citro2d shapes example");
		// printf("\x1b[2;1HCPU:     %6.2f%%\x1b[K", C3D_GetProcessingTime()*6.0f);
		// printf("\x1b[3;1HGPU:     %6.2f%%\x1b[K", C3D_GetDrawingTime()*6.0f);
		// printf("\x1b[4;1HCmdBuf:  %6.2f%%\x1b[K", C3D_GetCmdBufUsage()*100.0f);

		drawGame(top, bottom, &game);
	}

	C2D_Fini();
	C3D_Fini();
	gfxExit();
	return 0;
}
