#include <genesis.h>
#include "resources.h"

/*
 * MORTAL KOMBAT: REVOLUTION 2.0
 * Demo 0.1 — стартовый экран.
 *
 * The title and menu labels are baked into the indexed background image.
 * Only the gold selection chevron is drawn dynamically.
 */

#define START_CURSOR_X       17
#define START_CURSOR_Y       20
#define SETTINGS_CURSOR_X    14
#define SETTINGS_CURSOR_Y    22

#define MENU_START           0
#define MENU_SETTINGS        1

static void drawMenuCursor(u8 selected)
{
    /* Remove both previous positions before drawing the current selector. */
    VDP_clearText(START_CURSOR_X, START_CURSOR_Y, 1);
    VDP_clearText(SETTINGS_CURSOR_X, SETTINGS_CURSOR_Y, 1);

    if (selected == MENU_START)
    {
        VDP_drawText(">", START_CURSOR_X, START_CURSOR_Y);
    }
    else
    {
        VDP_drawText(">", SETTINGS_CURSOR_X, SETTINGS_CURSOR_Y);
    }
}

int main(void)
{
    u8 selected = MENU_START;
    u16 previousPad = 0;
    u16 pad;

    /* Native Mega Drive display mode. */
    VDP_setScreenWidth320();
    VDP_setPlaneSize(64, 32, TRUE);

    /* Load the 16-colour background palette and draw the full-screen image. */
    PAL_setPalette(PAL0, menu_bg.palette->data, DMA);
    VDP_drawImageEx(
        BG_B,
        &menu_bg,
        TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX),
        0,
        0,
        FALSE,
        TRUE
    );

    /* Palette 3 colour 1 is used by the built-in 1-bit text font as the cursor. */
    {
        u16 cursorPalette[16] =
        {
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0xE8B45C),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000),
            RGB24_TO_VDPCOLOR(0x000000)
        };

        PAL_setPalette(PAL3, cursorPalette, DMA);
    }

    /* Keep the selector on Plane A so it appears above the menu background. */
    VDP_setTextPlane(BG_A);
    VDP_setTextPalette(PAL3);
    VDP_setTextPriority(TRUE);

    drawMenuCursor(selected);

    while (TRUE)
    {
        pad = JOY_readJoypad(JOY_1);

        /* Edge-triggered navigation: one move per button press. */
        if ((pad & BUTTON_UP) && !(previousPad & BUTTON_UP))
        {
            selected = MENU_START;
            drawMenuCursor(selected);
        }
        else if ((pad & BUTTON_DOWN) && !(previousPad & BUTTON_DOWN))
        {
            selected = MENU_SETTINGS;
            drawMenuCursor(selected);
        }

        /*
         * START and A intentionally do nothing in Demo 0.1.
         * The two menu destinations will be implemented in a later stage.
         */
        previousPad = pad;
        SYS_doVBlankProcess();
    }

    return 0;
}
