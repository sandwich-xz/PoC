#include <jxl/encode.h>
#include <jxl/encode_cxx.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static const char* stname(JxlEncoderStatus s) {
  switch (s) {
    case JXL_ENC_SUCCESS: return "SUCCESS";
    case JXL_ENC_ERROR: return "ERROR";
    case JXL_ENC_NEED_MORE_OUTPUT: return "NEED_MORE_OUTPUT";
    default: return "?";
  }
}

int main(int argc, char** argv) {
  int mode = argc > 1 ? atoi(argv[1]) : 0;
  JxlEncoder* enc = JxlEncoderCreate(nullptr);
  if (!enc) { printf("no enc\n"); return 2; }
  JxlBasicInfo info;
  JxlEncoderInitBasicInfo(&info);
  info.bits_per_sample = 8;
  info.num_color_channels = 3;
  info.num_extra_channels = 0;
  info.uses_original_profile = JXL_TRUE;
  size_t img_w = 5, img_h = 3;
  if (mode == 3) { info.xsize = 100; info.ysize = 100; }
  else if (mode == 4) { info.xsize = 8; info.ysize = 8; }
  else { info.xsize = 5; info.ysize = 3; }
  printf("set basic rc=%s\n", stname(JxlEncoderSetBasicInfo(enc, &info)),
         mode == 3 ? "100x100" : "5x3");
  JxlColorEncoding ce;
  JxlColorEncodingSetToSRGB(&ce, JXL_FALSE);
  printf("set color rc=%s\n", stname(JxlEncoderSetColorEncoding(enc, &ce)));
  JxlEncoderFrameSettings* fs = JxlEncoderFrameSettingsCreate(enc, nullptr);
  if (mode == 3 || mode == 4) {
    JxlFrameHeader fh;
    JxlEncoderInitFrameHeader(&fh);
    fh.layer_info.have_crop = JXL_TRUE;
    if (mode == 3) { fh.layer_info.crop_x0 = 0; fh.layer_info.crop_y0 = 0; fh.layer_info.xsize = 5; fh.layer_info.ysize = 3; }
    if (mode == 4) { fh.layer_info.crop_x0 = 3; fh.layer_info.crop_y0 = 2; fh.layer_info.xsize = 5; fh.layer_info.ysize = 3; }
    printf("set frame header rc=%s\n", stname(JxlEncoderSetFrameHeader(fs, &fh)));
    img_w = fh.layer_info.xsize; img_h = fh.layer_info.ysize;
  }
  std::vector<uint8_t> img(img_w * img_h * 3);
  for (size_t i = 0; i < img.size(); i++) img[i] = (uint8_t)(i * 37 + 11);
  JxlPixelFormat fmt = {3, JXL_TYPE_UINT8, JXL_NATIVE_ENDIAN, 0};
  printf("add frame rc=%s (%zux%zu buf=%zu)\n", stname(JxlEncoderAddImageFrame(fs, &fmt, img.data(), img.size())), img_w, img_h, img.size());
  if (mode == 1) { JxlBasicInfo i2 = info; i2.xsize = 64; i2.ysize = 64; printf("set basic2 rc=%s\n", stname(JxlEncoderSetBasicInfo(enc, &i2))); }
  if (mode == 2) { JxlBasicInfo i2 = info; i2.num_extra_channels = 1; printf("set basic2 rc=%s\n", stname(JxlEncoderSetBasicInfo(enc, &i2))); }
  JxlEncoderCloseInput(enc);
  std::vector<uint8_t> out(1 << 16);
  uint8_t* next = out.data();
  size_t avail = out.size();
  JxlEncoderStatus st;
  int it = 0;
  while ((st = JxlEncoderProcessOutput(enc, &next, &avail)) == JXL_ENC_NEED_MORE_OUTPUT) {
    if (++it > 100) break;
    out.resize(out.size() * 2);
    size_t used = (size_t)(next - out.data());
    next = out.data() + used;
    avail = out.size() - used;
  }
  printf("process rc=%s produced=%zu\n", stname(st), (size_t)(next - out.data()));
  JxlEncoderDestroy(enc);
  printf("DONE mode=%d\n", mode);
  return 0;
}