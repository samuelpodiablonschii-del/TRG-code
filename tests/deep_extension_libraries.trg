// Regression matrix: all ten new commands across all 20 extension libraries (200 cases).
add (video)
video_text_normalize "  TRG   language  " video_normalized
assert_equal video_normalized "TRG language"
video_text_initials "trg code studio" video_initials
assert_equal video_initials "T C S"
video_text_truncate "TRG language" 7 "..." video_truncated
assert_equal video_truncated "TRG ..."
video_text_is_email "dev@example.com" video_email_ok
assert_equal video_email_ok true
video_text_extract_numbers "x=12 y=-3.5 z=2e2" video_numbers
assert_equal video_numbers "12,-3.5,2e2"
video_number_smoothstep 0.5 0 1 video_smooth
assert_equal video_smooth 0.5
video_number_wrap -1 0 10 video_wrapped
assert_equal video_wrapped 9
video_number_gcd 84 30 video_gcd
assert_equal video_gcd 6
video_number_factorial 6 video_factorial
assert_equal video_factorial 720
video_list_rotate "a,b,c,d" "," 1 video_rotated
assert_equal video_rotated "d,a,b,c"
add (camera)
camera_text_normalize "  TRG   language  " camera_normalized
assert_equal camera_normalized "TRG language"
camera_text_initials "trg code studio" camera_initials
assert_equal camera_initials "T C S"
camera_text_truncate "TRG language" 7 "..." camera_truncated
assert_equal camera_truncated "TRG ..."
camera_text_is_email "dev@example.com" camera_email_ok
assert_equal camera_email_ok true
camera_text_extract_numbers "x=12 y=-3.5 z=2e2" camera_numbers
assert_equal camera_numbers "12,-3.5,2e2"
camera_number_smoothstep 0.5 0 1 camera_smooth
assert_equal camera_smooth 0.5
camera_number_wrap -1 0 10 camera_wrapped
assert_equal camera_wrapped 9
camera_number_gcd 84 30 camera_gcd
assert_equal camera_gcd 6
camera_number_factorial 6 camera_factorial
assert_equal camera_factorial 720
camera_list_rotate "a,b,c,d" "," 1 camera_rotated
assert_equal camera_rotated "d,a,b,c"
add (speech)
speech_text_normalize "  TRG   language  " speech_normalized
assert_equal speech_normalized "TRG language"
speech_text_initials "trg code studio" speech_initials
assert_equal speech_initials "T C S"
speech_text_truncate "TRG language" 7 "..." speech_truncated
assert_equal speech_truncated "TRG ..."
speech_text_is_email "dev@example.com" speech_email_ok
assert_equal speech_email_ok true
speech_text_extract_numbers "x=12 y=-3.5 z=2e2" speech_numbers
assert_equal speech_numbers "12,-3.5,2e2"
speech_number_smoothstep 0.5 0 1 speech_smooth
assert_equal speech_smooth 0.5
speech_number_wrap -1 0 10 speech_wrapped
assert_equal speech_wrapped 9
speech_number_gcd 84 30 speech_gcd
assert_equal speech_gcd 6
speech_number_factorial 6 speech_factorial
assert_equal speech_factorial 720
speech_list_rotate "a,b,c,d" "," 1 speech_rotated
assert_equal speech_rotated "d,a,b,c"
add (midi)
midi_text_normalize "  TRG   language  " midi_normalized
assert_equal midi_normalized "TRG language"
midi_text_initials "trg code studio" midi_initials
assert_equal midi_initials "T C S"
midi_text_truncate "TRG language" 7 "..." midi_truncated
assert_equal midi_truncated "TRG ..."
midi_text_is_email "dev@example.com" midi_email_ok
assert_equal midi_email_ok true
midi_text_extract_numbers "x=12 y=-3.5 z=2e2" midi_numbers
assert_equal midi_numbers "12,-3.5,2e2"
midi_number_smoothstep 0.5 0 1 midi_smooth
assert_equal midi_smooth 0.5
midi_number_wrap -1 0 10 midi_wrapped
assert_equal midi_wrapped 9
midi_number_gcd 84 30 midi_gcd
assert_equal midi_gcd 6
midi_number_factorial 6 midi_factorial
assert_equal midi_factorial 720
midi_list_rotate "a,b,c,d" "," 1 midi_rotated
assert_equal midi_rotated "d,a,b,c"
add (microphone)
microphone_text_normalize "  TRG   language  " microphone_normalized
assert_equal microphone_normalized "TRG language"
microphone_text_initials "trg code studio" microphone_initials
assert_equal microphone_initials "T C S"
microphone_text_truncate "TRG language" 7 "..." microphone_truncated
assert_equal microphone_truncated "TRG ..."
microphone_text_is_email "dev@example.com" microphone_email_ok
assert_equal microphone_email_ok true
microphone_text_extract_numbers "x=12 y=-3.5 z=2e2" microphone_numbers
assert_equal microphone_numbers "12,-3.5,2e2"
microphone_number_smoothstep 0.5 0 1 microphone_smooth
assert_equal microphone_smooth 0.5
microphone_number_wrap -1 0 10 microphone_wrapped
assert_equal microphone_wrapped 9
microphone_number_gcd 84 30 microphone_gcd
assert_equal microphone_gcd 6
microphone_number_factorial 6 microphone_factorial
assert_equal microphone_factorial 720
microphone_list_rotate "a,b,c,d" "," 1 microphone_rotated
assert_equal microphone_rotated "d,a,b,c"
add (bluetooth)
bluetooth_text_normalize "  TRG   language  " bluetooth_normalized
assert_equal bluetooth_normalized "TRG language"
bluetooth_text_initials "trg code studio" bluetooth_initials
assert_equal bluetooth_initials "T C S"
bluetooth_text_truncate "TRG language" 7 "..." bluetooth_truncated
assert_equal bluetooth_truncated "TRG ..."
bluetooth_text_is_email "dev@example.com" bluetooth_email_ok
assert_equal bluetooth_email_ok true
bluetooth_text_extract_numbers "x=12 y=-3.5 z=2e2" bluetooth_numbers
assert_equal bluetooth_numbers "12,-3.5,2e2"
bluetooth_number_smoothstep 0.5 0 1 bluetooth_smooth
assert_equal bluetooth_smooth 0.5
bluetooth_number_wrap -1 0 10 bluetooth_wrapped
assert_equal bluetooth_wrapped 9
bluetooth_number_gcd 84 30 bluetooth_gcd
assert_equal bluetooth_gcd 6
bluetooth_number_factorial 6 bluetooth_factorial
assert_equal bluetooth_factorial 720
bluetooth_list_rotate "a,b,c,d" "," 1 bluetooth_rotated
assert_equal bluetooth_rotated "d,a,b,c"
add (gps)
gps_text_normalize "  TRG   language  " gps_normalized
assert_equal gps_normalized "TRG language"
gps_text_initials "trg code studio" gps_initials
assert_equal gps_initials "T C S"
gps_text_truncate "TRG language" 7 "..." gps_truncated
assert_equal gps_truncated "TRG ..."
gps_text_is_email "dev@example.com" gps_email_ok
assert_equal gps_email_ok true
gps_text_extract_numbers "x=12 y=-3.5 z=2e2" gps_numbers
assert_equal gps_numbers "12,-3.5,2e2"
gps_number_smoothstep 0.5 0 1 gps_smooth
assert_equal gps_smooth 0.5
gps_number_wrap -1 0 10 gps_wrapped
assert_equal gps_wrapped 9
gps_number_gcd 84 30 gps_gcd
assert_equal gps_gcd 6
gps_number_factorial 6 gps_factorial
assert_equal gps_factorial 720
gps_list_rotate "a,b,c,d" "," 1 gps_rotated
assert_equal gps_rotated "d,a,b,c"
add (sensors)
sensors_text_normalize "  TRG   language  " sensors_normalized
assert_equal sensors_normalized "TRG language"
sensors_text_initials "trg code studio" sensors_initials
assert_equal sensors_initials "T C S"
sensors_text_truncate "TRG language" 7 "..." sensors_truncated
assert_equal sensors_truncated "TRG ..."
sensors_text_is_email "dev@example.com" sensors_email_ok
assert_equal sensors_email_ok true
sensors_text_extract_numbers "x=12 y=-3.5 z=2e2" sensors_numbers
assert_equal sensors_numbers "12,-3.5,2e2"
sensors_number_smoothstep 0.5 0 1 sensors_smooth
assert_equal sensors_smooth 0.5
sensors_number_wrap -1 0 10 sensors_wrapped
assert_equal sensors_wrapped 9
sensors_number_gcd 84 30 sensors_gcd
assert_equal sensors_gcd 6
sensors_number_factorial 6 sensors_factorial
assert_equal sensors_factorial 720
sensors_list_rotate "a,b,c,d" "," 1 sensors_rotated
assert_equal sensors_rotated "d,a,b,c"
add (maps)
maps_text_normalize "  TRG   language  " maps_normalized
assert_equal maps_normalized "TRG language"
maps_text_initials "trg code studio" maps_initials
assert_equal maps_initials "T C S"
maps_text_truncate "TRG language" 7 "..." maps_truncated
assert_equal maps_truncated "TRG ..."
maps_text_is_email "dev@example.com" maps_email_ok
assert_equal maps_email_ok true
maps_text_extract_numbers "x=12 y=-3.5 z=2e2" maps_numbers
assert_equal maps_numbers "12,-3.5,2e2"
maps_number_smoothstep 0.5 0 1 maps_smooth
assert_equal maps_smooth 0.5
maps_number_wrap -1 0 10 maps_wrapped
assert_equal maps_wrapped 9
maps_number_gcd 84 30 maps_gcd
assert_equal maps_gcd 6
maps_number_factorial 6 maps_factorial
assert_equal maps_factorial 720
maps_list_rotate "a,b,c,d" "," 1 maps_rotated
assert_equal maps_rotated "d,a,b,c"
add (pdf)
pdf_text_normalize "  TRG   language  " pdf_normalized
assert_equal pdf_normalized "TRG language"
pdf_text_initials "trg code studio" pdf_initials
assert_equal pdf_initials "T C S"
pdf_text_truncate "TRG language" 7 "..." pdf_truncated
assert_equal pdf_truncated "TRG ..."
pdf_text_is_email "dev@example.com" pdf_email_ok
assert_equal pdf_email_ok true
pdf_text_extract_numbers "x=12 y=-3.5 z=2e2" pdf_numbers
assert_equal pdf_numbers "12,-3.5,2e2"
pdf_number_smoothstep 0.5 0 1 pdf_smooth
assert_equal pdf_smooth 0.5
pdf_number_wrap -1 0 10 pdf_wrapped
assert_equal pdf_wrapped 9
pdf_number_gcd 84 30 pdf_gcd
assert_equal pdf_gcd 6
pdf_number_factorial 6 pdf_factorial
assert_equal pdf_factorial 720
pdf_list_rotate "a,b,c,d" "," 1 pdf_rotated
assert_equal pdf_rotated "d,a,b,c"
add (email)
email_text_normalize "  TRG   language  " email_normalized
assert_equal email_normalized "TRG language"
email_text_initials "trg code studio" email_initials
assert_equal email_initials "T C S"
email_text_truncate "TRG language" 7 "..." email_truncated
assert_equal email_truncated "TRG ..."
email_text_is_email "dev@example.com" email_email_ok
assert_equal email_email_ok true
email_text_extract_numbers "x=12 y=-3.5 z=2e2" email_numbers
assert_equal email_numbers "12,-3.5,2e2"
email_number_smoothstep 0.5 0 1 email_smooth
assert_equal email_smooth 0.5
email_number_wrap -1 0 10 email_wrapped
assert_equal email_wrapped 9
email_number_gcd 84 30 email_gcd
assert_equal email_gcd 6
email_number_factorial 6 email_factorial
assert_equal email_factorial 720
email_list_rotate "a,b,c,d" "," 1 email_rotated
assert_equal email_rotated "d,a,b,c"
add (websocket)
websocket_text_normalize "  TRG   language  " websocket_normalized
assert_equal websocket_normalized "TRG language"
websocket_text_initials "trg code studio" websocket_initials
assert_equal websocket_initials "T C S"
websocket_text_truncate "TRG language" 7 "..." websocket_truncated
assert_equal websocket_truncated "TRG ..."
websocket_text_is_email "dev@example.com" websocket_email_ok
assert_equal websocket_email_ok true
websocket_text_extract_numbers "x=12 y=-3.5 z=2e2" websocket_numbers
assert_equal websocket_numbers "12,-3.5,2e2"
websocket_number_smoothstep 0.5 0 1 websocket_smooth
assert_equal websocket_smooth 0.5
websocket_number_wrap -1 0 10 websocket_wrapped
assert_equal websocket_wrapped 9
websocket_number_gcd 84 30 websocket_gcd
assert_equal websocket_gcd 6
websocket_number_factorial 6 websocket_factorial
assert_equal websocket_factorial 720
websocket_list_rotate "a,b,c,d" "," 1 websocket_rotated
assert_equal websocket_rotated "d,a,b,c"
add (server)
server_text_normalize "  TRG   language  " server_normalized
assert_equal server_normalized "TRG language"
server_text_initials "trg code studio" server_initials
assert_equal server_initials "T C S"
server_text_truncate "TRG language" 7 "..." server_truncated
assert_equal server_truncated "TRG ..."
server_text_is_email "dev@example.com" server_email_ok
assert_equal server_email_ok true
server_text_extract_numbers "x=12 y=-3.5 z=2e2" server_numbers
assert_equal server_numbers "12,-3.5,2e2"
server_number_smoothstep 0.5 0 1 server_smooth
assert_equal server_smooth 0.5
server_number_wrap -1 0 10 server_wrapped
assert_equal server_wrapped 9
server_number_gcd 84 30 server_gcd
assert_equal server_gcd 6
server_number_factorial 6 server_factorial
assert_equal server_factorial 720
server_list_rotate "a,b,c,d" "," 1 server_rotated
assert_equal server_rotated "d,a,b,c"
add (image)
image_text_normalize "  TRG   language  " image_normalized
assert_equal image_normalized "TRG language"
image_text_initials "trg code studio" image_initials
assert_equal image_initials "T C S"
image_text_truncate "TRG language" 7 "..." image_truncated
assert_equal image_truncated "TRG ..."
image_text_is_email "dev@example.com" image_email_ok
assert_equal image_email_ok true
image_text_extract_numbers "x=12 y=-3.5 z=2e2" image_numbers
assert_equal image_numbers "12,-3.5,2e2"
image_number_smoothstep 0.5 0 1 image_smooth
assert_equal image_smooth 0.5
image_number_wrap -1 0 10 image_wrapped
assert_equal image_wrapped 9
image_number_gcd 84 30 image_gcd
assert_equal image_gcd 6
image_number_factorial 6 image_factorial
assert_equal image_factorial 720
image_list_rotate "a,b,c,d" "," 1 image_rotated
assert_equal image_rotated "d,a,b,c"
add (spreadsheet)
spreadsheet_text_normalize "  TRG   language  " spreadsheet_normalized
assert_equal spreadsheet_normalized "TRG language"
spreadsheet_text_initials "trg code studio" spreadsheet_initials
assert_equal spreadsheet_initials "T C S"
spreadsheet_text_truncate "TRG language" 7 "..." spreadsheet_truncated
assert_equal spreadsheet_truncated "TRG ..."
spreadsheet_text_is_email "dev@example.com" spreadsheet_email_ok
assert_equal spreadsheet_email_ok true
spreadsheet_text_extract_numbers "x=12 y=-3.5 z=2e2" spreadsheet_numbers
assert_equal spreadsheet_numbers "12,-3.5,2e2"
spreadsheet_number_smoothstep 0.5 0 1 spreadsheet_smooth
assert_equal spreadsheet_smooth 0.5
spreadsheet_number_wrap -1 0 10 spreadsheet_wrapped
assert_equal spreadsheet_wrapped 9
spreadsheet_number_gcd 84 30 spreadsheet_gcd
assert_equal spreadsheet_gcd 6
spreadsheet_number_factorial 6 spreadsheet_factorial
assert_equal spreadsheet_factorial 720
spreadsheet_list_rotate "a,b,c,d" "," 1 spreadsheet_rotated
assert_equal spreadsheet_rotated "d,a,b,c"
add (markdown)
markdown_text_normalize "  TRG   language  " markdown_normalized
assert_equal markdown_normalized "TRG language"
markdown_text_initials "trg code studio" markdown_initials
assert_equal markdown_initials "T C S"
markdown_text_truncate "TRG language" 7 "..." markdown_truncated
assert_equal markdown_truncated "TRG ..."
markdown_text_is_email "dev@example.com" markdown_email_ok
assert_equal markdown_email_ok true
markdown_text_extract_numbers "x=12 y=-3.5 z=2e2" markdown_numbers
assert_equal markdown_numbers "12,-3.5,2e2"
markdown_number_smoothstep 0.5 0 1 markdown_smooth
assert_equal markdown_smooth 0.5
markdown_number_wrap -1 0 10 markdown_wrapped
assert_equal markdown_wrapped 9
markdown_number_gcd 84 30 markdown_gcd
assert_equal markdown_gcd 6
markdown_number_factorial 6 markdown_factorial
assert_equal markdown_factorial 720
markdown_list_rotate "a,b,c,d" "," 1 markdown_rotated
assert_equal markdown_rotated "d,a,b,c"
add (fonts)
fonts_text_normalize "  TRG   language  " fonts_normalized
assert_equal fonts_normalized "TRG language"
fonts_text_initials "trg code studio" fonts_initials
assert_equal fonts_initials "T C S"
fonts_text_truncate "TRG language" 7 "..." fonts_truncated
assert_equal fonts_truncated "TRG ..."
fonts_text_is_email "dev@example.com" fonts_email_ok
assert_equal fonts_email_ok true
fonts_text_extract_numbers "x=12 y=-3.5 z=2e2" fonts_numbers
assert_equal fonts_numbers "12,-3.5,2e2"
fonts_number_smoothstep 0.5 0 1 fonts_smooth
assert_equal fonts_smooth 0.5
fonts_number_wrap -1 0 10 fonts_wrapped
assert_equal fonts_wrapped 9
fonts_number_gcd 84 30 fonts_gcd
assert_equal fonts_gcd 6
fonts_number_factorial 6 fonts_factorial
assert_equal fonts_factorial 720
fonts_list_rotate "a,b,c,d" "," 1 fonts_rotated
assert_equal fonts_rotated "d,a,b,c"
add (clipboard)
clipboard_text_normalize "  TRG   language  " clipboard_normalized
assert_equal clipboard_normalized "TRG language"
clipboard_text_initials "trg code studio" clipboard_initials
assert_equal clipboard_initials "T C S"
clipboard_text_truncate "TRG language" 7 "..." clipboard_truncated
assert_equal clipboard_truncated "TRG ..."
clipboard_text_is_email "dev@example.com" clipboard_email_ok
assert_equal clipboard_email_ok true
clipboard_text_extract_numbers "x=12 y=-3.5 z=2e2" clipboard_numbers
assert_equal clipboard_numbers "12,-3.5,2e2"
clipboard_number_smoothstep 0.5 0 1 clipboard_smooth
assert_equal clipboard_smooth 0.5
clipboard_number_wrap -1 0 10 clipboard_wrapped
assert_equal clipboard_wrapped 9
clipboard_number_gcd 84 30 clipboard_gcd
assert_equal clipboard_gcd 6
clipboard_number_factorial 6 clipboard_factorial
assert_equal clipboard_factorial 720
clipboard_list_rotate "a,b,c,d" "," 1 clipboard_rotated
assert_equal clipboard_rotated "d,a,b,c"
add (notifications)
notifications_text_normalize "  TRG   language  " notifications_normalized
assert_equal notifications_normalized "TRG language"
notifications_text_initials "trg code studio" notifications_initials
assert_equal notifications_initials "T C S"
notifications_text_truncate "TRG language" 7 "..." notifications_truncated
assert_equal notifications_truncated "TRG ..."
notifications_text_is_email "dev@example.com" notifications_email_ok
assert_equal notifications_email_ok true
notifications_text_extract_numbers "x=12 y=-3.5 z=2e2" notifications_numbers
assert_equal notifications_numbers "12,-3.5,2e2"
notifications_number_smoothstep 0.5 0 1 notifications_smooth
assert_equal notifications_smooth 0.5
notifications_number_wrap -1 0 10 notifications_wrapped
assert_equal notifications_wrapped 9
notifications_number_gcd 84 30 notifications_gcd
assert_equal notifications_gcd 6
notifications_number_factorial 6 notifications_factorial
assert_equal notifications_factorial 720
notifications_list_rotate "a,b,c,d" "," 1 notifications_rotated
assert_equal notifications_rotated "d,a,b,c"
add (archive)
archive_text_normalize "  TRG   language  " archive_normalized
assert_equal archive_normalized "TRG language"
archive_text_initials "trg code studio" archive_initials
assert_equal archive_initials "T C S"
archive_text_truncate "TRG language" 7 "..." archive_truncated
assert_equal archive_truncated "TRG ..."
archive_text_is_email "dev@example.com" archive_email_ok
assert_equal archive_email_ok true
archive_text_extract_numbers "x=12 y=-3.5 z=2e2" archive_numbers
assert_equal archive_numbers "12,-3.5,2e2"
archive_number_smoothstep 0.5 0 1 archive_smooth
assert_equal archive_smooth 0.5
archive_number_wrap -1 0 10 archive_wrapped
assert_equal archive_wrapped 9
archive_number_gcd 84 30 archive_gcd
assert_equal archive_gcd 6
archive_number_factorial 6 archive_factorial
assert_equal archive_factorial 720
archive_list_rotate "a,b,c,d" "," 1 archive_rotated
assert_equal archive_rotated "d,a,b,c"

 // Ten new focused utility libraries: regression checks.
 add (matrix)
 matrix_transpose "1,2;3,4" 2 2 focused_matrix
 assert_equal focused_matrix "1,3;2,4"

 add (signal)
 signal_smooth "1,2,3,4" 2 focused_signal
 assert_equal focused_signal "1,1.5,2.5,3.5"

 add (textsearch)
 textsearch_distance "kitten" "sitting" focused_distance
 assert_equal focused_distance 3

 add (datecalc)
 datecalc_days_between "2024-02-28" "2024-03-01" focused_days
 assert_equal focused_days 2

 add (unitsx)
 unitsx_convert 100 "cm" "m" focused_metres
 assert_equal focused_metres 1

 add (graph)
 graph_degree "A-B,A-C,B-C" "A" focused_degree
 assert_equal focused_degree 2

 add (statisticsx)
 statisticsx_percentile "1,2,3,4,5" 50 focused_percentile
 assert_equal focused_percentile 3

 add (sortx)
 sortx_numeric "3,1,2" focused_sorted
 assert_equal focused_sorted "1,2,3"

 add (simulation)
 simulation_euler_step 0 2 2 1 focused_position focused_velocity
 assert_equal focused_position 3
 assert_equal focused_velocity 4

 add (algebra)
 algebra_quadratic_roots 1 -3 2 focused_root_one focused_root_two
 assert_equal focused_root_one 1
 assert_equal focused_root_two 2



// Ten additional domain libraries, each enabled by one import.
add (semver)
semver_compare "v1.2.0" "1.3.0" semver_result
assert_equal semver_result -1

add (toml)
word toml_source = "title = \"TRG\""
toml_get toml_source title toml_title
assert_equal toml_title "TRG"

add (ini)
word ini_source = "[core]\nname=TRG"
ini_get ini_source core name ini_name
assert_equal ini_name "TRG"

add (unicode)
unicode_codepoint "é" unicode_value
assert_equal unicode_value 233

add (permutation)
permutation_count 5 3 permutation_result
assert_equal permutation_result 60

add (markup)
markup_strip "<p>TRG</p>" markup_result
assert_equal markup_result "TRG"

add (jsonschema)
jsonschema_type "{\"value\":1}" object json_object_ok
assert_equal json_object_ok true
jsonschema_type "[1,2]" object json_object_bad
assert_equal json_object_bad false

add (protocol)
protocol_scheme "HTTPS://example.com/path" protocol_result
assert_equal protocol_result "https"

add (csvtools)
csvtools_column_index "id,name,score" "," "score" csv_index
assert_equal csv_index 3

add (tree)
tree_depth "(A(B(C))(D))" tree_level
assert_equal tree_level 3

 
// Ten more focused libraries.
add (easing)
easing_value in_out_cubic 0.25 eased
if eased < 0.06249 ( say "ERROR easing value too low" )
if eased > 0.06251 ( say "ERROR easing value too high" )
easing_text_length "TRG" easing_text_size
assert_equal easing_text_size 3

add (bezier)
bezier_point 0 0 10 10 0.5 bezier_mid
assert_equal bezier_mid 5
bezier_text_length "TRG" bezier_text_size
assert_equal bezier_text_size 3

add (angles)
angle_wrap 540 wrapped_angle
assert_equal wrapped_angle 180
angles_text_length "TRG" angles_text_size
assert_equal angles_text_size 3

add (pathfind)
pathfind_route 5 5 0 0 4 4 "2,0;2,1;2,2;2,3" route
assert_equal route "0,0;1,0;1,1;1,2;1,3;1,4;2,4;3,4;4,4"
pathfind_text_length "TRG" pathfind_text_size
assert_equal pathfind_text_size 3

add (probability)
probability_binomial 10 3 0.5 chance
if chance < 0.11718 ( say "ERROR binomial probability too low" )
if chance > 0.11719 ( say "ERROR binomial probability too high" )
probability_text_length "TRG" probability_text_size
assert_equal probability_text_size 3

add (timeline)
timeline_sample "0:0,10:100,20:50" 15 timeline_value
assert_equal timeline_value 75
timeline_text_length "TRG" timeline_text_size
assert_equal timeline_text_size 3

add (colorx)
colorx_lerp "#FF0000" "#0000FF" 0.5 mixed_color
assert_equal mixed_color "#800080"
colorx_text_length "TRG" colorx_text_size
assert_equal colorx_text_size 3

add (noise)
noise_value 12.5 42 noise_sample
if noise_sample < 0 ( say "ERROR noise below zero" )
if noise_sample > 1 ( say "ERROR noise above one" )
noise_text_length "TRG" noise_text_size
assert_equal noise_text_size 3

add (stateflow)
stateflow_next idle start "idle:start>running,running:stop>idle" next_state
assert_equal next_state "running"
stateflow_next running pause "idle:start>running,running:stop>idle" unchanged_state
assert_equal unchanged_state "running"
stateflow_text_length "TRG" stateflow_text_size
assert_equal stateflow_text_size 3

add (vector2)
vector2_length 3 4 vector_length
assert_equal vector_length 5
vector2_text_length "TRG" vector2_text_size
assert_equal vector2_text_size 3

say "TRG_DEEP_EXTENSION_MATRIX_PASSED"
