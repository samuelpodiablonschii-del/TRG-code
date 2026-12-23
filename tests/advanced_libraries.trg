// Regression tests for TRG's binary, regex, compression, and AI libraries.
add (controls)
assert_equal mouse_left "released"
assert_equal mouse_right "released"
assert_equal mouse_middle "released"
assert_equal pointer_moved "released"
assert_equal pointer_delta_x 0
assert_equal pointer_delta_y 0
add (ai)
add (binary)
add (regex)
add (compression)

binary to_bin 42 binary_value
binary from_bin 101010 decoded_number
binary to_hex "TRG" hex_value
binary from_hex "545247" decoded_hex
binary base64_encode "Hello TRG" base64_value
binary base64_decode "SGVsbG8gVFJH" decoded_base64

bit and 12 10 and_value
bit xor 12 10 xor_value
bit shift_left 3 2 shifted_value

checksum crc32 "123456789" crc_value
regex match "TRG language" "^TRG" regex_match
regex search "version 4.2" "[0-9]+\.[0-9]+" regex_position
regex replace "TRG language" "language" "runtime" replaced_text

compress encode "aaabbbcccc" packed
compress decode packed restored

say "binary=" binary_value
say "decoded_number=" decoded_number
say "hex=" hex_value
say "decoded_hex=" decoded_hex
say "base64=" base64_value
say "decoded_base64=" decoded_base64
say "and=" and_value
say "xor=" xor_value
say "shift=" shifted_value
say "crc32=" crc_value
say "regex=" regex_match
say "regex_position=" regex_position
say "replaced=" replaced_text
say "restored=" restored
add (crypto)
add (logging)
add (profiler)
crypto sha256 "abc" sha256_abc
assert_equal sha256_abc "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
crypto hmac_sha256 "key" "The quick brown fox jumps over the lazy dog" hmac_value
assert_equal hmac_value "f7bc83f430538424b13298e6aa6fb143ef4d59a14946175997479dbc2d1a3cd8"
log info "advanced library regression test"
profile start advanced_smoke
wait 1ms
profile stop advanced_smoke elapsed_ms
assert elapsed_ms >= 0

say "TRG_ADVANCED_LIBRARIES_PASSED"

ai network logic_net 2;4;1
ai teach logic_net 0;0 0
ai teach logic_net 0;1 1
ai teach logic_net 1;0 1
ai teach logic_net 1;1 1
ai train logic_net 6000 0.4
ai save logic_net "tests/logic-network.trgai"
ai load "tests/logic-network.trgai" restored_network
ai classify logic_net 0;1 or_result
ai classify restored_network 0;1 restored_or_result
ai classify logic_net 0;0 zero_result
if or_result = true (
    if zero_result = false (
        say "TRG_AI_NETWORK_PASSED"

        if restored_or_result = true (
            say "TRG_AI_NETWORK_PERSISTENCE_PASSED"
        )
    )
)

// add (all) must enable core libraries that are easy to miss.
add (all)
time unix all_time
convert number 42 all_number
assert all_time >= 0
assert_equal all_number 42
say "TRG_ADD_ALL_REGRESSION_PASSED"
