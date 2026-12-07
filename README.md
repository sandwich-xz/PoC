# PoC archive — ASan reproducers

Reproducers for memory-safety bugs found by fuzzing unmodified upstream HEAD
with AddressSanitizer, plus incomplete-fix bypasses (a fix lands but the same
class of input still crashes patched code).

Every file is the exact input (or the small harness when the bug needs a
programmatic setup). SHA-256 in `SHA256SUMS.txt`.

**Status policy**: this repo is the disclosure archive. Files are added only
after the finding has been reported upstream (private advisory, upstream issue,
or CNVD). If a file is here, its report exists.

## FFmpeg (HEAD 6821e70f)

Harness: `ffmpeg-sws_min2.c` / `sws_lf_exact.tar.xz` (from the CVE folders).
Build with `-fsanitize=address -g`, run `sws_scale()` with exact-size planes.

| file | triggers |
|---|---|
| `ffmpeg-sws-hscale_crash-01cc0aa7.bin` | sws hscale 16→15, OOB write (incomplete fix 53f88ba1) |
| `ffmpeg-sws-bayer_crash-8a703628.bin` | bayer_bggr16→rgb48 copy, heap OOB read |
| `ffmpeg-sws-mono_crash-1426ff37.bin` | mono→rgb copy, heap OOB read |
| `ffmpeg-sws-f19-fast-bilinear.bin` | fast_bilinear x/y overflow, heap OOB read |

## assimp (COLLADA)

| file | triggers |
|---|---|
| `assimp-collada_anim_accessor_oob.dae` | accessor count vs source stride |
| `assimp-collada_anim_time_oob.dae` | animation time accessor |
| `assimp-collada_no_vertex_channel.dae` | missing vertex channel |
| `assimp-collada_skin_mat_oob.dae` | skin material index |
| `assimp-collada_skin_oob.dae` | skin joint index |
| `assimp-collada_vcount_oob.dae` | vertex count in mesh |

## cJSON

| file | triggers |
|---|---|
| `cjson-merge-self-patch.md` | analysis of the self-patch merge bug |

## libjxl

| file | triggers |
|---|---|
| `libjxl-frame-skip_poc1_variant.jxl` | JxlDecoderSkipCurrentFrame extra-channel UAF |
| `libjxl-ec-pixelformat_h5030b.cc` | GetExtraChannelPixelFormat OOB (harness) |

## YARA

| file | triggers |
|---|---|
| `yara-yrc-chained_poc1b_chain_oob.yarc` | chained_to loop OOB |
| `yara-repeat-end_oob.bin` | REPEAT_END fiber sync OOB |
| `yara-truncated-operand_oob.bin` | truncated operand OOB |

## PHP

| file | triggers |
|---|---|
| `php-stream-chunk_uaf_variant.php` | stream chunk realloc UAF |
| `php-stream-eof_liveness_variant.php` | stream_eof liveness UAF |

## QuickJS

| file | triggers |
|---|---|
| `quickjs-bytecode_call_internal_oob.bin` | deserialized bytecode call OOB |

## Git

| file | triggers |
|---|---|
| `git-reftable-fsck_table_trunc67.ref` | reftable fsck NULL deref |

## GLib

| file | triggers |
|---|---|
| `glib-treemagic_oob.treemagic` | tree_magic tuple OOB |

## Godot

| file | triggers |
|---|---|
| `godot-cve-2026-110735_poc_id.res` | resource id out-of-range (incomplete fix) |
| `godot-tga-palette_poc_idx1.tga` | TGA palette index 1 with 2-color palette |

## Vim

| file | triggers |
|---|---|
| `vim-sug-empty-tree_xx.utf-8.spl` + `.sug` | empty SUGWORDTREE NULL deref (9.2.1392 incomplete fix) |

## Pillow / Ruby / memcached

| file | triggers |
|---|---|
| `pillow-readonly-core-write.pgm` | PIL write into read-only core buffer |
| `ruby-stforeach-replace_poc.rb` | Hash#replace during st_foreach UAF |
| `memcached-logger-arity_poc_bin_set_allocfail.bin` | logger arity misalignment |

## MuPDF / OpenCV / libssh2 / libgd

| file | triggers |
|---|---|
| `mupdf-cff-charstring-index_poc1.pdf` | CFF charstring index OOB |
| `opencv-aruco-getbits_poc.cpp` | aruco getBits OOB (harness) |
| `libssh2-sftp-mkdir_harness.c` | SFTP mkdir EAGAIN OOB (harness) |
| `libgd-imagefilltiled_poc.c` | gdImageFillTiled OOB (harness) |

## radare2

| file | triggers |
|---|---|
| `radare2-ntfs-bitmap_pocA.img` | $BITMAP name offset OOB |
| `radare2-ntfs-indexalloc_pocE.img` | $INDEX_ALLOCATION attribute length OOB |

## OpenSlide / LibVNC / CUPS

| file | triggers |
|---|---|
| `openslide-ventana-ovf_ovf.bif` | Ventana BIF tile-count overflow (CVE-2026-48977 incomplete fix) |
| `libvnc-tight_poc_new.vnc` | Tight compactLen guard bypass |
| `cups-ppd-lowercase-width_bypass.ppd` | case-sensitive type guard bypass (lowercase width) |

## netCDF / ClamAV / HDF5 / Blender

| file | triggers |
|---|---|
| `netcdf-v1h_dimcnt_oob.nc` | v1h_get_NC_dimarray null-check gap |
| `netcdf-v1h_attcnt_oob.nc` | v1h attribute count overflow |
| `clamav-yc-oep-oob.exe` | yC OEP offset OOB |
| `hdf5-sinfo_bigcount.h5` | sinfo segment count OOB |
| `blender-embedded-collection_poc.blend` | embedded collection NULL deref |

## Disclaimer

Inputs only; no exploit code, no weaponization. Some entries are sanitizer-only
(ASan/UBSan) and may not crash a release build. Report links live in each
project's issue/advisory, not here.
