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

## YARA (additional)

| file | triggers |
|---|---|
| `yara-repeat-end_oob.yarc` | REPEAT_END fiber sync OOB (compiled rule) |
| `yara-truncated-operand_trunc_operand.yarc` | truncated operand OOB (compiled rule) |

## qpdf / Ghostscript / libxslt

| file | triggers |
|---|---|
| `qpdf-nested-objstm-chain.pdf` | nested ObjStm chain recursion (GHSA-3v42-h8mj-8q3h) |
| `ghostscript-indexed-nan_oob.pdf` | Indexed colour space NaN index OOB |
| `libxslt-profiler_poc.xsl` + `libxslt-profiler_doc.xml` | pretty_templ_match OOB under --profile (77d114fe incomplete) |

## poppler / dnsmasq / rpm / 7zip / radare2

| file | triggers |
|---|---|
| `poppler-splashclip-yMaxAA_overflow.pdf` | SplashClip yMaxAA overflow |
| `poppler-splashclip-tiling-pattern_stackexhaust.pdf` | nested tiling pattern recursion stack exhaustion |
| `dnsmasq-empty-dhcp-option_poc_t1_58.conf` | empty dhcp-option 58 value NULL deref |
| `dnsmasq-empty-dhcp-option_dhcp_discover.py` | DHCP DISCOVER trigger for the above |
| `rpm-legacy-header-tag_poc.rpm` | legacy header tag type confusion |
| `7zip-cab-cross-volume_poc1_lzx_then_mszip_v1.cab` + `..._v2.cab` | CAB cross-volume method confusion |
| `radare2-iso9660-susp-sl_oob.img` | ISO9660/SUSP SL component length OOB |

## Git (additional) / Arrow / FLAC

| file | triggers |
|---|---|
| `git-sparse-index_crafted` | sparse-index entry_count mismatch NULL deref |
| `arrow-splitwhitespace_poc.bin` | SplitWhitespace OOB |
| `flac-foreign-metadata_poc_new.wav` + `flac-foreign-metadata_gen_rf64.py` | ds64 dataSize overflow |

## Vim / Pillow (additional)

| file | triggers |
|---|---|
| `vim-sug-empty-tree_victim.txt` | victim buffer for .sug empty tree NULL deref |
| `pillow-readonly-core-write.pgm` | (existing) |

## glslang

| file | triggers |
|---|---|
| `poc1.comp` | long vector component overflow |
| `poc2.comp` | long vector component overflow (variant) |
| `poc3.comp` | long vector component overflow (variant) |
| `control_valid.comp` | valid control shader |
| `poc_validate_comp_overflow.zip` | glslangValidator reproducer archive |

## ICU / Leptonica / net-snmp / krb5 / Wireshark

| file | triggers |
|---|---|
| `icu-genrb-keypool_pocA_tablekey.txt` | genrb table key pool overflow |
| `icu-genrb-keypool_pocB_translit.txt` | genrb transliterator key overflow |
| `icu-genrb-keypool_pocC_dependency.txt` | genrb dependency key overflow |
| `icu-genrb-keypool_pocD_key_200000.txt` | genrb long key (200000 chars) |
| `leptonica-fpix-rop_poc_1x1.fpix` + `leptonica-fpix-rop_poc_min.c` | fpixRasterop 1x1 OOB (harness) |
| `netsnmp-import_VALID-MIB.txt` + `netsnmp-import_chain20000.tar.gz` | MIB import recursion stack overflow |
| `krb5-db2_db_orig2.bin` + `krb5-db2_db_sib2.bin` + `krb5-db2_gen_poc.py` | db2 btree cross-endian page OOB |
| `wireshark-gob_gob_min.pcap` + `wireshark-gob_array_int.pcap` | Gob dissector NULL write |

## YARA (VM) / Redis / OpenSSL / HAProxy / protobuf

| file | triggers |
|---|---|
| `yara-vmstack_set.yarc` + `yara-vmstack_v_call.yar` | YARA VM stack set OOB |
| `yara-vmstack_v_call_patched.yarc` + `yara-vmstack_disabled.yarc` | YARA VM stack variants |
| `redis-cluster-ping_rl_poc.py` | cluster PING ext OOB |
| `openssl-pkcs7_ts-noecontent.tsr` + `openssl-pkcs7_gen_ts.py` | PKCS7 content residual |
| `haproxy-qpack_poc_gh3302_public.bin` + `haproxy-qpack_ub_5b.bin` | QPACK GH-3302 |
| `protobuf-textformat_anyofany_2000.txt` + `protobuf-textformat_anyofany_6000.txt` | TextFormat Any recursion |

## Subversion / FreeRADIUS / GnuTLS

| file | triggers |
|---|---|
| `svn-dumpfile-v1_poc_B_v1neg.dump` | dumpfile v1 negative derived content length heap overflow |
| `freeradius-eapfast-pac_poc_148.bin` | EAP-FAST PAC opaque stack overwrite |
| `gnutls-privkey-openssl_poc_p0_trunc_header.pem` | truncated DEK-Info header (original PoC) |
| `gnutls-privkey-openssl_poc_p1_trunc_hex.pem` | truncated DEK-Info hex (sibling PoC) |

## Disclaimer

Inputs only; no exploit code, no weaponization. Some entries are sanitizer-only
(ASan/UBSan) and may not crash a release build. Report links live in each
project's issue/advisory, not here.
