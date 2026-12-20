// Regression tests for the ten additional domain libraries.
add (geometry)
geometry_distance 0 0 3 4 distance
assert_equal distance 5
add (color)
color_hex_valid "#AABBCC" valid_color
assert_equal valid_color true
add (datetime)
datetime_is_leap_year 2000 leap
assert_equal leap true
add (validation)
validation_ipv4 "192.168.1.1" valid_ip
assert_equal valid_ip true
add (encoding)
encoding_hex_encode "TRG" hex
assert_equal hex "545247"
add (hashing)
hashing_fnv1a "hello" hash
assert_equal hash "a430d84680aabd0b"
add (randomx)
randomx_int 4 4 random_value
assert_equal random_value 4
add (collections)
collections_chunk_count 10 3 chunks
assert_equal chunks 4
add (vector3)
vector3_dot 1 2 3 4 5 6 dot
assert_equal dot 32
add (formatting)
formatting_bytes 1536 human_size
assert_equal human_size "1.50 KiB"
say "TRG_DOMAIN_LIBRARIES_PASSED"


// Boundary and alternate-format checks.
add (datetime)
datetime_days_in_month 2024 2 february_days
assert_equal february_days 29
datetime_days_in_month 1900 2 century_days
assert_equal century_days 28

add (color)
color_hex_valid "#abc" short_color
assert_equal short_color true
color_hex_to_rgb "#abc" short_rgb
assert_equal short_rgb "170,187,204"

add (validation)
validation_ipv4 "256.0.0.1" invalid_ip
assert_equal invalid_ip false

add (encoding)
encoding_base64_encode "TRG" base64_value
assert_equal base64_value "VFJH"

add (collections)
collections_chunk_count 0 5 empty_chunks
assert_equal empty_chunks 0

add (formatting)
formatting_bytes 1048576 megabyte_size
assert_equal megabyte_size "1.00 MiB"
