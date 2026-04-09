#include <math.h>
#include <ncurses.h>
#include <time.h>

#include "cube.h"
#include "debug.h"
#include "ncdraw.h"

#define KEY_QUIT         'q'
#define FRAME_DELAY_MS   100
#define INITIAL_ANGLE_X  0.4
#define INITIAL_ANGLE_Y  0.6
#define ROTATION_SPEED_X (M_PI / 96)
#define ROTATION_SPEED_Y (M_PI / 64)
#define SLEEP(msecs)                                                           \
    do {                                                                       \
        struct timespec ts;                                                    \
        ts.tv_sec  = msecs / 1000;                                             \
        ts.tv_nsec = (msecs % 1000) * 1000000;                                 \
        nanosleep(&ts, NULL);                                                  \
    } while (0)

void loop(void);

int main(void) {
    init_canvas();
    loop();

    return 0;
}

void loop(void) {
    Cube *cube = create_cube();
    ASSERT_NOT_NULL(cube);

    // initial rotation for better 3D view
    rotate_cube(cube, X, INITIAL_ANGLE_X);
    rotate_cube(cube, Y, INITIAL_ANGLE_Y);

    draw_cube(cube);
    refresh();

    while (TRUE) {
        int ch = getch();
        if ((ch) == KEY_QUIT) {
            destroy_cube(cube);
            return;
        }

        clear();
        rotate_cube(cube, Y, ROTATION_SPEED_Y);
        rotate_cube(cube, X, ROTATION_SPEED_X);
        draw_cube(cube);
        refresh();

        SLEEP(FRAME_DELAY_MS);
    }
}
