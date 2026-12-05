# PoC archive — ASan reproducers

Reproducers for memory-safety bugs found by fuzzing unmodified upstream HEAD with AddressSanitizer.
Every file is the exact input that triggers the ASan report; sha256 listed below.
No CVE has been assigned to these at the time of writing; they are not fixed in the referenced HEAD.

## FFmpeg (HEAD 6821e70f)

Build: `./configure --disable-x86asm && make -j$(nproc)` with `-fsanitize=address -g`.
Harness source: `sws_exact.c` (see the FFmpeg report in the corresponding issue); inputs drive `sws_scale()` with exact-size planes.

| file | triggers |
|---|---|
| `ffmpeg-bayer_bggr16be_to_rgb48_copy-crash-4e19acf41bdcaef274485109f65f7f8fadd2749f.bin` | bayer_bggr16be_to_rgb48_copy |
| `ffmpeg-bayer_bggr16le_to_rgb48_copy-crash-54113041483ef2aa7faa57c526551452eb96f591.bin` | bayer_bggr16le_to_rgb48_copy |
| `ffmpeg-bayer_bggr8_to_rgb24_copy-crash-02f060c229698e61f323a807ee15879f923b4711.bin` | bayer_bggr8_to_rgb24_copy |
| `ffmpeg-bayer_gbrg16be_to_rgb48_copy-crash-af6eefa7d8bbe55f856d85ef1bb3acd8b23f39a3.bin` | bayer_gbrg16be_to_rgb48_copy |
| `ffmpeg-bayer_gbrg16le_to_rgb48_copy-crash-2b45cd0fba86679cc50710d314a6ed404a854b2b.bin` | bayer_gbrg16le_to_rgb48_copy |
| `ffmpeg-bayer_gbrg8_to_rgb24_copy-crash-9ce933c28cd115a11f8a04992a1ce7c3c2a8e2b5.bin` | bayer_gbrg8_to_rgb24_copy |
| `ffmpeg-bayer_grbg16be_to_rgb48_copy-crash-0960db685d9bdda2501fda63fb531d43240e7a69.bin` | bayer_grbg16be_to_rgb48_copy |
| `ffmpeg-bayer_grbg8_to_rgb24_copy-crash-0372f9edfdceedab7f1cd62d813ec026d20fdefb.bin` | bayer_grbg8_to_rgb24_copy |
| `ffmpeg-bayer_rggb16be_to_rgb48_copy-crash-2a58e53685ef149771c1068454ce41d082fd81ee.bin` | bayer_rggb16be_to_rgb48_copy |
| `ffmpeg-bayer_rggb16le_to_rgb48_copy-crash-bb8169b02d4960881272facec1f142b87c40ea5e.bin` | bayer_rggb16le_to_rgb48_copy |
| `ffmpeg-bayer_rggb8_to_rgb24_copy-crash-8a7036280ad606cd6edebd2051478be74b794783.bin` | bayer_rggb8_to_rgb24_copy |
| `ffmpeg-F19-fast-bilinear-f19_crash-6779d5694b285f1427d58059107a2ca932b49007.bin` | F19-fast-bilinear-f19_crash-6779d5694b285f1427d58059107a2ca932b49007.bin |
| `ffmpeg-F19-fast-bilinear-f19_crash-a5e50cdbe010446b40d4eafc9f4c5f6b18c56b82.bin` | F19-fast-bilinear-f19_crash-a5e50cdbe010446b40d4eafc9f4c5f6b18c56b82.bin |
| `ffmpeg-F20-f20_bayer_grbg16le.bin` | F20-f20_bayer_grbg16le.bin |
| `ffmpeg-F21-cascade-f21_sws_cascade_129b.bin` | F21-cascade-f21_sws_cascade_129b.bin |
| `ffmpeg-F21-cascade-f21_sws_cascade_135b.bin` | F21-cascade-f21_sws_cascade_135b.bin |
| `ffmpeg-F21-repro-sws_cascade_repro.c` | F21-repro-sws_cascade_repro.c |
| `ffmpeg-hScale16To15_c-crash-0117cde167f1175a76f654ffeef0c24757072a07.bin` | hScale16To15_c |
| `ffmpeg-hScale16To19_c-crash-214e6c1edf07792e5a39bdc6b8d0aaf40a6d9471.bin` | hScale16To19_c |
| `ffmpeg-hScale8To15_c-crash-01cc0aa7fd8fbf9f9336808529dd90cc14943ccb.bin` | hScale8To15_c |
| `ffmpeg-hScale8To19_c-crash-0bb7b5f4f2f8f346920a935ab187554ab8a2e6a0.bin` | hScale8To19_c |
| `ffmpeg-monoblack2Y_c-crash-1426ff37855a537cfe91897cfdb8875ff5e97073.bin` | monoblack2Y_c |
| `ffmpeg-monowhite2Y_c-crash-cc40fa7c8227abd5d7208dc47f5f90e5a055a5fd.bin` | monowhite2Y_c |

## assimp (HEAD 90c7050)

Build: `git checkout 90c7050`, cmake `-DCMAKE_BUILD_TYPE=Release -fsanitize=address`.
Run: `ASAN_OPTIONS=abort_on_error=1 ./bin/assimp export <file> /tmp/out.obj`.

| file | triggers |
|---|---|
| `assimp-bad.ogex` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-collada_anim_accessor_oob.dae` | heap-buffer-overflow READ 12, CreateAnimation ColladaLoader.cpp:1293 |
| `assimp-collada_anim_time_oob.dae` | heap-buffer-overflow READ 4, ReadFloat ColladaLoader.cpp:97 |
| `assimp-collada_no_vertex_channel.dae` | heap-buffer-overflow READ, CopyVertex ColladaParser.cpp:1941 |
| `assimp-collada_polylist_vcount.dae` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-collada_skin_mat_oob.dae` | heap-buffer-overflow READ 4, ReadFloat ColladaLoader.cpp:97 |
| `assimp-collada_skin_oob.dae` | heap-buffer-overflow READ 8, CreateMesh ColladaLoader.cpp:797 |
| `assimp-collada_vcount_huge.dae` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-collada_vcount_oob.dae` | heap-buffer-overflow READ, CreateMesh ColladaLoader.cpp:782 |
| `assimp-collada_vweights_negcount.dae` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-collada_weight_idx_oob.dae` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-csm_outer_loop.bin` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-gltf2_cycle.gltf` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-order_loop.csm` | DoS/assert PoC (not a memory-safety claim) |
| `assimp-ply_sortbyptype.bin` | DoS/assert PoC (not a memory-safety claim) |

## cJSON (HEAD 6d9f244)

```c
cJSON *doc = cJSON_Parse("{\"a\":\"x\"}");
cJSONUtils_MergePatch(doc, doc);   /* target == patch */
```

Build with `-fsanitize=address`; the 10-byte input file contains mode byte `0x01` followed by `{"a":"x"}`.

| file | triggers |
|---|---|
| `cjson-merge-self-patch.bin` | heap-use-after-free READ 8, `cJSON_Utils.c:1378` |

## sha256

```
c61396622ed09dba92de46dca1e0b4a04c60b37f2494753df3cf278af4dd7cc1  assimp-bad.ogex
d7c5b8896899d35b4585d3d7c0cefbf43152e7d5acbb02a21d4b83f8c769ef16  assimp-collada_anim_accessor_oob.dae
4df90ea3565ca11829bf31a9c5d97ebebc30923d4eb25176b354557a4e8211f3  assimp-collada_anim_time_oob.dae
b70cccae32b834ef89be71bf7c3a5a7910d8a5bd5a807e10045ba6fb6d8faff8  assimp-collada_no_vertex_channel.dae
6e6b35ca6a2799680169c8debf802ecb68ecb5dfe376dec1050351f27bfb2c12  assimp-collada_polylist_vcount.dae
3462a154da01be9ba3cab447a807d2ec22ef70ce50292e9678039be97c9d767a  assimp-collada_skin_mat_oob.dae
67d230873b76e6c3e8ad451b64a2ba90fec0add8e24bca96e0f15217368ff220  assimp-collada_skin_oob.dae
e9d7fc891bef7304d9d0dc21d7366cfe94070c92aacbebd940583d3bca245fcd  assimp-collada_vcount_huge.dae
20c16637736164fda723419b1f3b1eb79d976b4694f13b637c1a71aaae33ea44  assimp-collada_vcount_oob.dae
4cc2a69e4539e3b74036c90cf065011aa4aab3e24016f744b9b80241915c2b8c  assimp-collada_vweights_negcount.dae
a382b16f5003249aba6ec3c6730c8ab0200fbd1980857b3027d72d2562f9b421  assimp-collada_weight_idx_oob.dae
551239b0d023ec7701ededfda833899239271a4e5a41e7ca84cfc983e47d7e62  assimp-csm_outer_loop.bin
d2861cdd377cf4a0c82ed7033245028edd8afc48d85fc97b82b013e8672beaea  assimp-gltf2_cycle.gltf
3021250daa9dd5d42d2ed26d7d1af578292370b4cd4cd389a5eba8d8b72e227c  assimp-order_loop.csm
e9e1a0391114f6c136c9db1239cdef59834563674ef98ac18671c547ecbc33df  assimp-ply_sortbyptype.bin
43b1b440ef50233082c50b2a58b9bc5795ae046f34f749c66bf2b1bc82c9043b  cjson-merge-self-patch.bin
ee7a92d6d42937dbed76ff721f9b252228eea4e04c680a5dd612148cd3241bb9  ffmpeg-bayer_bggr16be_to_rgb48_copy-crash-4e19acf41bdcaef274485109f65f7f8fadd2749f.bin
a119ecaa78f58eac6a09a9eb75523192dd1d69ae268b69d1c96f31574ed7c94f  ffmpeg-bayer_bggr16le_to_rgb48_copy-crash-54113041483ef2aa7faa57c526551452eb96f591.bin
0f99a75628b81314aa82614d9ee1cd5b332de8032b32a5e040a73ceb987d95ae  ffmpeg-bayer_bggr8_to_rgb24_copy-crash-02f060c229698e61f323a807ee15879f923b4711.bin
3e5561cc4d9b97782f72d69bdc959a2605af9f65fe650707f2ec85ed5418a3ff  ffmpeg-bayer_gbrg16be_to_rgb48_copy-crash-af6eefa7d8bbe55f856d85ef1bb3acd8b23f39a3.bin
4f8d7835cc1942a87a0464683dd4bd5ca511e4a8ba46b3cc4261fc7a276ed6c1  ffmpeg-bayer_gbrg16le_to_rgb48_copy-crash-2b45cd0fba86679cc50710d314a6ed404a854b2b.bin
d6f8ef9f185dd74b77221a2a856dc1b97e8e5789de96321fc12cae79ba326c9b  ffmpeg-bayer_gbrg8_to_rgb24_copy-crash-9ce933c28cd115a11f8a04992a1ce7c3c2a8e2b5.bin
c9eba1bbac594cfc78bf057632f2b3cf91fe7c7e420358a612b686cf2c639bab  ffmpeg-bayer_grbg16be_to_rgb48_copy-crash-0960db685d9bdda2501fda63fb531d43240e7a69.bin
feb5ddd484cbd70f1372b6ec2fb7b6f870aa02a95c8c18c93cd2f166d3806ce3  ffmpeg-bayer_grbg8_to_rgb24_copy-crash-0372f9edfdceedab7f1cd62d813ec026d20fdefb.bin
a2d83133735b6c8e532b6c98de92837974c78a0b988838894771fa33f10b8922  ffmpeg-bayer_rggb16be_to_rgb48_copy-crash-2a58e53685ef149771c1068454ce41d082fd81ee.bin
d0dcaa978cd62d16a91291a16f51269789ba6313c163d7c06486c2ce2023b524  ffmpeg-bayer_rggb16le_to_rgb48_copy-crash-bb8169b02d4960881272facec1f142b87c40ea5e.bin
259a5d71145c114af6e261e92b3ba4651eca251054f536445986712b2d6ade16  ffmpeg-bayer_rggb8_to_rgb24_copy-crash-8a7036280ad606cd6edebd2051478be74b794783.bin
25c583571a1c90b339e23b43719e2f14148f8d9fcdda31ca0a3514ab14c4d756  ffmpeg-F19-fast-bilinear-f19_crash-6779d5694b285f1427d58059107a2ca932b49007.bin
266287304b640c4921d91299da8565463695eca991879be064363b03f29633bd  ffmpeg-F19-fast-bilinear-f19_crash-a5e50cdbe010446b40d4eafc9f4c5f6b18c56b82.bin
c1fb543df2af0c5f4e3061a692b9cd3d8dcdc0c046bb16f58a211e7c08bb3e2a  ffmpeg-F20-f20_bayer_grbg16le.bin
073ee43a1ade3247789c867e750cf7e51fa29f01fecbd4738773ab4ed1194cea  ffmpeg-F21-cascade-f21_sws_cascade_129b.bin
4b072c42d5c503f14abdba54dd7061fe81701fe2dbfebacc4e2afd9bdbfbb244  ffmpeg-F21-cascade-f21_sws_cascade_135b.bin
70cfff4d0f7968fa3b68ff458704fb035c29b0455c2b7edc7194a0defbb83ff1  ffmpeg-F21-repro-sws_cascade_repro.c
3c76e3e0d8cd8baf2584e93b106937e1acd1a1947e9d65a4129fddccaf83e024  ffmpeg-hScale16To15_c-crash-0117cde167f1175a76f654ffeef0c24757072a07.bin
15df7fbd5ff377b0b939231fdf8252d7b19f7db0387b309422bd89e49f8a43e6  ffmpeg-hScale16To19_c-crash-214e6c1edf07792e5a39bdc6b8d0aaf40a6d9471.bin
bdf72f38d55eec791822ea1d08e80c587fd994d6e2c985230f7245281d218016  ffmpeg-hScale8To15_c-crash-01cc0aa7fd8fbf9f9336808529dd90cc14943ccb.bin
717798f236504be562ab6622260dde6332909a15674fa96f619815ba617a4e49  ffmpeg-hScale8To19_c-crash-0bb7b5f4f2f8f346920a935ab187554ab8a2e6a0.bin
f9ae27722c55f938ee84185b5894c0e9aa2a8737dbdfe1afb683784744e82549  ffmpeg-monoblack2Y_c-crash-1426ff37855a537cfe91897cfdb8875ff5e97073.bin
51650247b4e069d4b6d6e4a2e14ada9582f8d99064119df7f9ca14e4e9bb4911  ffmpeg-monowhite2Y_c-crash-cc40fa7c8227abd5d7208dc47f5f90e5a055a5fd.bin
```
