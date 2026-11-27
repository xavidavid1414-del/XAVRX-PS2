#include <3ds.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    PAGE_HOME = 0,
    PAGE_GAMES,
    PAGE_SYSTEM,
    PAGE_SETTINGS,
    PAGE_ABOUT,
    PAGE_COUNT
} Page;

static Page current_page = PAGE_HOME;
static PrintConsole top_screen;
static PrintConsole bottom_screen;

static const char *page_names[PAGE_COUNT] = {
    "HOME", "GAME LIBRARY", "SYSTEM", "SETTINGS", "ABOUT"
};

static void draw_header(const char *subtitle) {
    consoleSelect(&top_screen);
    consoleClear();
    printf("\x1b[1;36m");
    printf("================================================\n");
    printf("                 X A V R X  -  P S 2             \n");
    printf("================================================\n");
    printf("\x1b[0m");
    printf("\n  %s\n\n", subtitle);
}

static void draw_home(void) {
    draw_header("EXPERIMENTAL PLAYSTATION 2 PROJECT");
    printf("  Welcome to XAVRX-PS2\n\n");
    printf("  +--------------------------------------------+\n");
    printf("  |               SYSTEM STATUS                |\n");
    printf("  |                                            |\n");
    printf("  |  Frontend          : RUNNING               |\n");
    printf("  |  Emulator core     : NOT INTEGRATED         |\n");
    printf("  |  Compatibility    : NOT TESTED             |\n");
    printf("  +--------------------------------------------+\n\n");
    printf("  Select a section using the bottom screen.\n");
    printf("  A: Select    B: Back    START: Exit\n");
}

static void draw_games(void) {
    draw_header("GAME LIBRARY");
    printf("  No game list has been added yet.\n\n");
    printf("  Planned library support:\n");
    printf("    - User-selected PS2 disc images\n");
    printf("    - Game title and file information\n");
    printf("    - Per-game compatibility status\n\n");
    printf("  NOTE: A library browser does not mean games\n");
    printf("  can run. The PS2 emulation core is separate.\n");
}

static void draw_system(void) {
    draw_header("SYSTEM FILES");
    printf("  PlayStation 2 BIOS\n\n");
    printf("  Status: NOT CONFIGURED\n\n");
    printf("  XAVRX-PS2 will require a BIOS dump from a\n");
    printf("  PlayStation 2 console owned by the user.\n\n");
    printf("  BIOS files are not included with this project.\n");
}

static void draw_settings(void) {
    draw_header("SETTINGS");
    printf("  DISPLAY\n");
    printf("    Screen layout       : Dual-screen UI\n");
    printf("    Rendering options   : Not available yet\n\n");
    printf("  AUDIO\n");
    printf("    Output              : Not available yet\n\n");
    printf("  CONTROLS\n");
    printf("    Input               : 3DS buttons\n\n");
    printf("  PERFORMANCE\n");
    printf("    Profiles            : Not available yet\n");
}

static void draw_about(void) {
    draw_header("ABOUT XAVRX-PS2");
    printf("  Project : XAVRX-PS2\n");
    printf("  Target  : New Nintendo 2DS XL / 3DS family\n");
    printf("  License : GNU GPL v3.0\n");
    printf("  Stage   : Frontend prototype\n\n");
    printf("  This build is an interface prototype only.\n");
    printf("  It does not currently emulate PlayStation 2\n");
    printf("  games. Full-speed PS2 emulation is beyond the\n");
    printf("  practical capability of 3DS-class hardware.\n");
}

static void draw_bottom(void) {
    consoleSelect(&bottom_screen);
    consoleClear();
    printf("\x1b[1;35m");
    printf("=============== NAVIGATION ===============\n");
    printf("\x1b[0m");
    printf("\n");
    for (int i = 0; i < PAGE_COUNT; ++i) {
        if (current_page == (Page)i) {
            printf("  > %s <\n", page_names[i]);
        } else {
            printf("    %s\n", page_names[i]);
        }
    }
    printf("\n");
    printf("Tap a section or use LEFT/RIGHT.\n");
    printf("A: Select   B: Home   START: Exit\n");
}

static void draw_ui(void) {
    switch (current_page) {
        case PAGE_HOME:     draw_home(); break;
        case PAGE_GAMES:    draw_games(); break;
        case PAGE_SYSTEM:   draw_system(); break;
        case PAGE_SETTINGS: draw_settings(); break;
        case PAGE_ABOUT:    draw_about(); break;
        default:            current_page = PAGE_HOME; draw_home(); break;
    }
    draw_bottom();
    consoleSelect(&top_screen);
}

static void navigate_touch(void) {
    touchPosition touch;
    hidTouchRead(&touch);
    if (touch.px == 0 && touch.py == 0) return;

    /* Five vertically stacked touch targets on the lower screen. */
    unsigned int index = (unsigned int)touch.py * PAGE_COUNT / 240;
    if (index >= PAGE_COUNT) index = PAGE_COUNT - 1;
    current_page = (Page)index;
    draw_ui();
}

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_TOP, &top_screen);
    consoleInit(GFX_BOTTOM, &bottom_screen);
    hidSetRepeat(25, 8);

    draw_ui();

    while (aptMainLoop()) {
        hidScanInput();
        u32 down = hidKeysDown();

        if (down & KEY_START) break;
        if (down & KEY_B) current_page = PAGE_HOME;
        if (down & KEY_LEFT) {
            current_page = (Page)((current_page + PAGE_COUNT - 1) % PAGE_COUNT);
        }
        if (down & KEY_RIGHT) {
            current_page = (Page)((current_page + 1) % PAGE_COUNT);
        }
        if (down & KEY_A) {
            /* A confirms the currently selected section. */
            draw_ui();
        }

        if (down & KEY_TOUCH) navigate_touch();
        if (down & (KEY_B | KEY_LEFT | KEY_RIGHT)) draw_ui();

        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
