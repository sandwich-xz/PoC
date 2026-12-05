# PoC archive

Proof-of-concept inputs used in vulnerability reports for
[FFmpeg libswscale](#ffmpeg--libswscale-incomplete-fix-53f88ba1),
[assimp COLLADA](#assimp--collada-incomplete-fix-1f5bf56) and
[cJSON Utils](#cjson--cjsonutils_mergepatch-self-patch).

Everything here is a test input for a defensive bug report. No exploit code.

---

## FFmpeg - libswscale incomplete fix (53f88ba1)

The fix `53f88ba1cfde8d8357a9ce405e4be2709df0280c` clamps the filter read
window in `initFilter`, but the clamp uses the *aligned* source width, so it is
never active for tight-stride buffers.  A second, unpublished input still
crashes the patched tree (and current HEAD) in the same functions:

| file | sha256 |
|---|---|
| `ffmpeg-sws_min2.c` | `d73d665b50e38e0be26b3b9d7aa79fbf6590d51dc3c76bf2ef2edb3ff61d72e3` |

`ffmpeg-sws_min2.c` is a ~60 line API reproducer.  It allocates *exact size*
planes (stride == width, one `malloc` per plane) and calls
`sws_scale()` with the same parameters as the fuzzer.

```sh
gcc -O1 -g -fsanitize=address ffmpeg-sws_min2.c \
    $(pkg-config --cflags --libs libswscale libavutil) \
    -o sws_min2
./sws_min2 yuv420p 1 1 yuv420p 1 23 0x80000
# heap-buffer-overflow READ in hScale8To15_c (libswscale/swscale.c)
```

Note: the default `av_frame_get_buffer()` 32-byte alignment hides these bugs;
exact-size planes are required (as in the upstream fuzzer's `exact_buffer`
build).

---

## assimp - COLLADA incomplete fix (1f5bf56)

Commit `1f5bf56` adds length checks around `ColladaParser::CopyVertex`, but the
checks are keyed on the *number of source vertices* only.  Files that reach
`CopyVertex` with a missing POSITION channel, a short vertex array or an
out-of-range accessor still read out of bounds on HEAD (issue #7138, #7101):

| file | sha256 |
|---|---|
| `assimp-collada_no_vertex_channel.dae` | `b70cccae32b834ef89be71bf7c3a5a7910d8a5bd5a807e10045ba6fb6d8faff8` |
| `assimp-collada_skin_oob.dae` | `67d230873b76e6c3e8ad451b64a2ba90fec0add8e24bca96e0f15217368ff220` |
| `assimp-collada_vcount_oob.dae` | `20c16637736164fda723419b1f3b1eb79d976b4694f13b637c1a71aaae33ea44` |
| `assimp-collada_anim_accessor_oob.dae` | `d7c5b8896899d35b4585d3d7c0cefbf43152e7d5acbb02a21d4b83f8c769ef16` |
| `assimp-collada_anim_time_oob.dae` | `4df90ea3565ca11829bf31a9c5d97ebebc30923d4eb25176b354557a4e8211f3` |
| `assimp-collada_skin_mat_oob.dae` | `3462a154da01be9ba3cab447a807d2ec22ef70ce50292e9678039be97c9d767a` |

```sh
# HEAD 90c7050e2, ASan build (see issue #7138 for full cmake line)
./assimp info assimp-collada_no_vertex_channel.dae
# heap-buffer-overflow in Assimp::ColladaParser::CopyVertex
#   code/AssetLib/Collada/ColladaParser.cpp:1941
```

All six files crash a stock `assimp info` build with ASan under Debug.

---

## cJSON - cJSONUtils_MergePatch self-patch

`cJSONUtils_MergePatch(doc, doc)` (target == patch) leaves a dangling pointer
and reads it after `cJSON_Delete`:

| file | sha256 |
|---|---|
| `cjson-merge-self-patch.md` | `fed5ce311bb3bc2943df215b22112e6f8d64c5bd0e40250ddf53282e49b028ec` |

The 10-byte input, the minimal C reproducer and the expected ASan trace are in
that markdown file.  Same root cause as CVE-2026-87933 (public seed, not a new
claim).

---

## SHA-256 verification

```sh
sha256sum -c SHA256SUMS 2>/dev/null || \
  for f in *.dae *.c *.md; do sha256sum "$f"; done
```
