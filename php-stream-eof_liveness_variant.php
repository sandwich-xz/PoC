<?php
/* Variant: same invariant as GH-25586 (a userspace stream handler callback may
 * fclose() its own stream), but in a handler the fix did not cover:
 * php_userstreamop_set_option() -> PHP_STREAM_OPTION_CHECK_LIVENESS ->
 * user_stream_set_check_liveliness() -> stream_eof(), with no
 * PHP_STREAM_FLAG_NO_FCLOSE around the user callback.
 * After fclose() the stream is freed; php_stream_eof() then writes/reads
 * stream->eof and zif_feof() uses the stream again.
 */
class W {
    public $context;
    function stream_open($path, $mode, $options, &$opened_path) { return true; }
    function stream_eof() { global $s; fclose($s); return true; }
}
stream_wrapper_register("bomb", "W");
$s = fopen("bomb://", "r");
var_dump(feof($s));

