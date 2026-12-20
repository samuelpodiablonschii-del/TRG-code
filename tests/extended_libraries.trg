// Starter regression tests for the 20 extension libraries.
add (speech)
speech_word_count "hello trg language" words
assert_equal words 3
speech_character_count "TRG code" chars
assert_equal chars 8

add (midi)
midi_note_number C4 middle_c
assert_equal middle_c 60
midi_note_name 69 note_name
assert_equal note_name "A4"

add (bluetooth)
bluetooth_address_valid "01:23:45:67:89:AB" valid_mac
assert_equal valid_mac true
bluetooth_name_valid "TRG device" valid_name
assert_equal valid_name true

add (gps)
gps_valid_coordinate 53.35 -6.26 valid_coordinate
assert_equal valid_coordinate true
gps_distance 0 0 0 1 one_degree
if one_degree < 111 (
    say "ERROR gps distance too small"
)
if one_degree > 112 (
    say "ERROR gps distance too large"
)

add (sensors)
sensor_clamp 15 0 10 clamped
assert_equal clamped 10
sensor_in_range 5 0 10 in_range
assert_equal in_range true

add (maps)
map_url 53.35 -6.26 map_link
if map_link = "" (
    say "ERROR map URL was empty"
)

add (email)
email_valid "hello@example.com" valid_email
assert_equal valid_email true
email_domain "hello@example.com" email_host
assert_equal email_host "example.com"

add (websocket)
websocket_valid_url "wss://example.com/socket" valid_socket
assert_equal valid_socket true
websocket_message_size "TRG" message_size
assert_equal message_size 3

add (server)
server_safe_path "assets/images" safe_path
assert_equal safe_path "assets/images"

add (markdown)
markdown_heading "TRG Libraries" 2 heading
assert_equal heading "## TRG Libraries"
markdown_escape "a_b" escaped
assert_equal escaped "a\\_b"

say "TRG_EXTENDED_LIBRARIES_PASSED"
