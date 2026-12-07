#include <stdio.h>
#include <stdlib.h>
#include "gd.h"

int main(int argc, char **argv)
{
    int x = argc > 1 ? atoi(argv[1]) : 0;
    int y = argc > 2 ? atoi(argv[2]) : 0;
    int sx = argc > 3 ? atoi(argv[3]) : 8;
    int sy = argc > 4 ? atoi(argv[4]) : 8;
    gdImagePtr im, tile;
    int gx, gy, wx2, wy2, idx, psz;

    im = gdImageCreateTrueColor(sx, sy);
    if (!im) { fprintf(stderr, "im alloc failed\n"); return 2; }
    tile = gdImageCreateTrueColor(2, 2);
    if (!tile) { fprintf(stderr, "tile alloc failed\n"); return 2; }
    gdImageFilledRectangle(tile, 0, 0, 1, 1, gdTrueColor(1, 2, 3));
    gdImageSetTile(im, tile);

    if (getenv("SHOW_VALUES")) {
        gx = gdImageSX(im); gy = gdImageSY(im);
        wx2 = gx; wy2 = gy;
        idx = y + x * wy2;
        psz = gx * gy;
        fprintf(stderr,
            "values: im=%dx%d x=%d y=%d wx2=%d wy2=%d guard_pass=%d pts_index=%d pts_size=%d oob=%d\n",
            gx, gy, x, y, wx2, wy2,
            !(x < 0 || x > wx2 || y < 0 || y > wy2), idx, psz, idx >= psz);
    }
    fprintf(stderr, "calling gdImageFill(im=%dx%d, x=%d, y=%d, gdTiled)\n", sx, sy, x, y);
    gdImageFill(im, x, y, gdTiled);
    gdImageDestroy(tile);
    gdImageDestroy(im);
    fprintf(stderr, "RETURNED OK\n");
    return 0;
}
