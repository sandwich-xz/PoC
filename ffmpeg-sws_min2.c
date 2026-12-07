#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libavutil/imgutils.h>
#include <libavutil/pixdesc.h>
#include <libswscale/swscale.h>

/*
 * Minimal reproducer: sws_scale() overreads the last source line.
 * Source and destination planes are allocated with tight strides
 * (linesize == width * bytes per pixel, no alignment padding).
 *
 * usage: sws_min2 <srcFmt> <srcW> <srcH> <dstFmt> <dstW> <dstH> [flags]
 */
int main(int argc, char **argv)
{
    if (argc < 7) {
        fprintf(stderr, "usage: %s srcFmt srcW srcH dstFmt dstW dstH [flags]\n", argv[0]);
        return 2;
    }
    enum AVPixelFormat srcFmt = av_get_pix_fmt(argv[1]);
    int srcW = atoi(argv[2]), srcH = atoi(argv[3]);
    enum AVPixelFormat dstFmt = av_get_pix_fmt(argv[4]);
    int dstW = atoi(argv[5]), dstH = atoi(argv[6]);
    int flags = argc > 7 ? (int)strtol(argv[7], NULL, 0) : SWS_BILINEAR;
    struct SwsContext *sws;
    uint8_t *src[4] = {0}, *dst[4] = {0};
    int srcStride[4] = {0}, dstStride[4] = {0};
    ptrdiff_t ssp[4], dsp[4];
    size_t ssz[4], dsz[4];
    int i;

    if (srcFmt == AV_PIX_FMT_NONE || dstFmt == AV_PIX_FMT_NONE) {
        fprintf(stderr, "bad pix fmt\n");
        return 2;
    }
    if (av_image_fill_linesizes(srcStride, srcFmt, srcW) < 0) return 2;
    if (av_image_fill_linesizes(dstStride, dstFmt, dstW) < 0) return 2;
    for (i = 0; i < 4; i++) { ssp[i] = srcStride[i]; dsp[i] = dstStride[i]; }
    if (av_image_fill_plane_sizes(ssz, srcFmt, srcH, ssp) < 0) return 2;
    if (av_image_fill_plane_sizes(dsz, dstFmt, dstH, dsp) < 0) return 2;
    for (i = 0; i < 4; i++) {
        if (ssz[i]) { src[i] = malloc(ssz[i]); if (!src[i]) return 2; memset(src[i], 0x40, ssz[i]); }
        if (dsz[i]) { dst[i] = malloc(dsz[i]); if (!dst[i]) return 2; memset(dst[i], 0, dsz[i]); }
    }

    fprintf(stderr, "sws: %s %dx%d -> %s %dx%d flags=0x%x tight srcStride=%d dstStride=%d\n",
            argv[1], srcW, srcH, argv[4], dstW, dstH, flags, srcStride[0], dstStride[0]);

    sws = sws_getContext(srcW, srcH, srcFmt, dstW, dstH, dstFmt, flags, NULL, NULL, NULL);
    if (!sws) { fprintf(stderr, "sws_getContext failed\n"); return 2; }

    sws_scale(sws, (const uint8_t * const *)src, srcStride, 0, srcH, dst, dstStride);

    sws_freeContext(sws);
    for (i = 0; i < 4; i++) { free(src[i]); free(dst[i]); }
    printf("ok\n");
    return 0;
}
