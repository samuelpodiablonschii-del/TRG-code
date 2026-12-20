// Regression coverage for ten additional commands in each of the 20 expanded libraries.
// Each alias calls the shared implementation and checks its returned value.

add (video)
video_text_capitalize "tRG language" video_capitalize
video_text_title_case "trg language tools" video_title
video_text_reverse_words "one two three" video_reverse
video_text_keep_digits "a1b23" video_digits
video_text_remove_digits "a1b23" video_letters
video_number_clamp01 1.5 video_clamped
video_number_approach 2 8 3 video_approach
video_number_distance -3 5 video_distance
video_number_in_range 5 1 9 video_in_range
video_list_frequency "red,blue,red,green,red" "," "red" video_frequency
assert_equal video_capitalize "TRG language"
assert_equal video_title "Trg Language Tools"
assert_equal video_reverse "three two one"
assert_equal video_digits "123"
assert_equal video_letters "ab"
assert_equal video_clamped 1
assert_equal video_approach 5
assert_equal video_distance 8
assert_equal video_in_range true
assert_equal video_frequency 3

add (camera)
camera_text_capitalize "tRG language" camera_capitalize
camera_text_title_case "trg language tools" camera_title
camera_text_reverse_words "one two three" camera_reverse
camera_text_keep_digits "a1b23" camera_digits
camera_text_remove_digits "a1b23" camera_letters
camera_number_clamp01 1.5 camera_clamped
camera_number_approach 2 8 3 camera_approach
camera_number_distance -3 5 camera_distance
camera_number_in_range 5 1 9 camera_in_range
camera_list_frequency "red,blue,red,green,red" "," "red" camera_frequency
assert_equal camera_capitalize "TRG language"
assert_equal camera_title "Trg Language Tools"
assert_equal camera_reverse "three two one"
assert_equal camera_digits "123"
assert_equal camera_letters "ab"
assert_equal camera_clamped 1
assert_equal camera_approach 5
assert_equal camera_distance 8
assert_equal camera_in_range true
assert_equal camera_frequency 3

add (speech)
speech_text_capitalize "tRG language" speech_capitalize
speech_text_title_case "trg language tools" speech_title
speech_text_reverse_words "one two three" speech_reverse
speech_text_keep_digits "a1b23" speech_digits
speech_text_remove_digits "a1b23" speech_letters
speech_number_clamp01 1.5 speech_clamped
speech_number_approach 2 8 3 speech_approach
speech_number_distance -3 5 speech_distance
speech_number_in_range 5 1 9 speech_in_range
speech_list_frequency "red,blue,red,green,red" "," "red" speech_frequency
assert_equal speech_capitalize "TRG language"
assert_equal speech_title "Trg Language Tools"
assert_equal speech_reverse "three two one"
assert_equal speech_digits "123"
assert_equal speech_letters "ab"
assert_equal speech_clamped 1
assert_equal speech_approach 5
assert_equal speech_distance 8
assert_equal speech_in_range true
assert_equal speech_frequency 3

add (midi)
midi_text_capitalize "tRG language" midi_capitalize
midi_text_title_case "trg language tools" midi_title
midi_text_reverse_words "one two three" midi_reverse
midi_text_keep_digits "a1b23" midi_digits
midi_text_remove_digits "a1b23" midi_letters
midi_number_clamp01 1.5 midi_clamped
midi_number_approach 2 8 3 midi_approach
midi_number_distance -3 5 midi_distance
midi_number_in_range 5 1 9 midi_in_range
midi_list_frequency "red,blue,red,green,red" "," "red" midi_frequency
assert_equal midi_capitalize "TRG language"
assert_equal midi_title "Trg Language Tools"
assert_equal midi_reverse "three two one"
assert_equal midi_digits "123"
assert_equal midi_letters "ab"
assert_equal midi_clamped 1
assert_equal midi_approach 5
assert_equal midi_distance 8
assert_equal midi_in_range true
assert_equal midi_frequency 3

add (microphone)
microphone_text_capitalize "tRG language" microphone_capitalize
microphone_text_title_case "trg language tools" microphone_title
microphone_text_reverse_words "one two three" microphone_reverse
microphone_text_keep_digits "a1b23" microphone_digits
microphone_text_remove_digits "a1b23" microphone_letters
microphone_number_clamp01 1.5 microphone_clamped
microphone_number_approach 2 8 3 microphone_approach
microphone_number_distance -3 5 microphone_distance
microphone_number_in_range 5 1 9 microphone_in_range
microphone_list_frequency "red,blue,red,green,red" "," "red" microphone_frequency
assert_equal microphone_capitalize "TRG language"
assert_equal microphone_title "Trg Language Tools"
assert_equal microphone_reverse "three two one"
assert_equal microphone_digits "123"
assert_equal microphone_letters "ab"
assert_equal microphone_clamped 1
assert_equal microphone_approach 5
assert_equal microphone_distance 8
assert_equal microphone_in_range true
assert_equal microphone_frequency 3

add (bluetooth)
bluetooth_text_capitalize "tRG language" bluetooth_capitalize
bluetooth_text_title_case "trg language tools" bluetooth_title
bluetooth_text_reverse_words "one two three" bluetooth_reverse
bluetooth_text_keep_digits "a1b23" bluetooth_digits
bluetooth_text_remove_digits "a1b23" bluetooth_letters
bluetooth_number_clamp01 1.5 bluetooth_clamped
bluetooth_number_approach 2 8 3 bluetooth_approach
bluetooth_number_distance -3 5 bluetooth_distance
bluetooth_number_in_range 5 1 9 bluetooth_in_range
bluetooth_list_frequency "red,blue,red,green,red" "," "red" bluetooth_frequency
assert_equal bluetooth_capitalize "TRG language"
assert_equal bluetooth_title "Trg Language Tools"
assert_equal bluetooth_reverse "three two one"
assert_equal bluetooth_digits "123"
assert_equal bluetooth_letters "ab"
assert_equal bluetooth_clamped 1
assert_equal bluetooth_approach 5
assert_equal bluetooth_distance 8
assert_equal bluetooth_in_range true
assert_equal bluetooth_frequency 3

add (gps)
gps_text_capitalize "tRG language" gps_capitalize
gps_text_title_case "trg language tools" gps_title
gps_text_reverse_words "one two three" gps_reverse
gps_text_keep_digits "a1b23" gps_digits
gps_text_remove_digits "a1b23" gps_letters
gps_number_clamp01 1.5 gps_clamped
gps_number_approach 2 8 3 gps_approach
gps_number_distance -3 5 gps_distance
gps_number_in_range 5 1 9 gps_in_range
gps_list_frequency "red,blue,red,green,red" "," "red" gps_frequency
assert_equal gps_capitalize "TRG language"
assert_equal gps_title "Trg Language Tools"
assert_equal gps_reverse "three two one"
assert_equal gps_digits "123"
assert_equal gps_letters "ab"
assert_equal gps_clamped 1
assert_equal gps_approach 5
assert_equal gps_distance 8
assert_equal gps_in_range true
assert_equal gps_frequency 3

add (sensors)
sensors_text_capitalize "tRG language" sensors_capitalize
sensors_text_title_case "trg language tools" sensors_title
sensors_text_reverse_words "one two three" sensors_reverse
sensors_text_keep_digits "a1b23" sensors_digits
sensors_text_remove_digits "a1b23" sensors_letters
sensors_number_clamp01 1.5 sensors_clamped
sensors_number_approach 2 8 3 sensors_approach
sensors_number_distance -3 5 sensors_distance
sensors_number_in_range 5 1 9 sensors_in_range
sensors_list_frequency "red,blue,red,green,red" "," "red" sensors_frequency
assert_equal sensors_capitalize "TRG language"
assert_equal sensors_title "Trg Language Tools"
assert_equal sensors_reverse "three two one"
assert_equal sensors_digits "123"
assert_equal sensors_letters "ab"
assert_equal sensors_clamped 1
assert_equal sensors_approach 5
assert_equal sensors_distance 8
assert_equal sensors_in_range true
assert_equal sensors_frequency 3

add (maps)
maps_text_capitalize "tRG language" maps_capitalize
maps_text_title_case "trg language tools" maps_title
maps_text_reverse_words "one two three" maps_reverse
maps_text_keep_digits "a1b23" maps_digits
maps_text_remove_digits "a1b23" maps_letters
maps_number_clamp01 1.5 maps_clamped
maps_number_approach 2 8 3 maps_approach
maps_number_distance -3 5 maps_distance
maps_number_in_range 5 1 9 maps_in_range
maps_list_frequency "red,blue,red,green,red" "," "red" maps_frequency
assert_equal maps_capitalize "TRG language"
assert_equal maps_title "Trg Language Tools"
assert_equal maps_reverse "three two one"
assert_equal maps_digits "123"
assert_equal maps_letters "ab"
assert_equal maps_clamped 1
assert_equal maps_approach 5
assert_equal maps_distance 8
assert_equal maps_in_range true
assert_equal maps_frequency 3

add (pdf)
pdf_text_capitalize "tRG language" pdf_capitalize
pdf_text_title_case "trg language tools" pdf_title
pdf_text_reverse_words "one two three" pdf_reverse
pdf_text_keep_digits "a1b23" pdf_digits
pdf_text_remove_digits "a1b23" pdf_letters
pdf_number_clamp01 1.5 pdf_clamped
pdf_number_approach 2 8 3 pdf_approach
pdf_number_distance -3 5 pdf_distance
pdf_number_in_range 5 1 9 pdf_in_range
pdf_list_frequency "red,blue,red,green,red" "," "red" pdf_frequency
assert_equal pdf_capitalize "TRG language"
assert_equal pdf_title "Trg Language Tools"
assert_equal pdf_reverse "three two one"
assert_equal pdf_digits "123"
assert_equal pdf_letters "ab"
assert_equal pdf_clamped 1
assert_equal pdf_approach 5
assert_equal pdf_distance 8
assert_equal pdf_in_range true
assert_equal pdf_frequency 3

add (email)
email_text_capitalize "tRG language" email_capitalize
email_text_title_case "trg language tools" email_title
email_text_reverse_words "one two three" email_reverse
email_text_keep_digits "a1b23" email_digits
email_text_remove_digits "a1b23" email_letters
email_number_clamp01 1.5 email_clamped
email_number_approach 2 8 3 email_approach
email_number_distance -3 5 email_distance
email_number_in_range 5 1 9 email_in_range
email_list_frequency "red,blue,red,green,red" "," "red" email_frequency
assert_equal email_capitalize "TRG language"
assert_equal email_title "Trg Language Tools"
assert_equal email_reverse "three two one"
assert_equal email_digits "123"
assert_equal email_letters "ab"
assert_equal email_clamped 1
assert_equal email_approach 5
assert_equal email_distance 8
assert_equal email_in_range true
assert_equal email_frequency 3

add (websocket)
websocket_text_capitalize "tRG language" websocket_capitalize
websocket_text_title_case "trg language tools" websocket_title
websocket_text_reverse_words "one two three" websocket_reverse
websocket_text_keep_digits "a1b23" websocket_digits
websocket_text_remove_digits "a1b23" websocket_letters
websocket_number_clamp01 1.5 websocket_clamped
websocket_number_approach 2 8 3 websocket_approach
websocket_number_distance -3 5 websocket_distance
websocket_number_in_range 5 1 9 websocket_in_range
websocket_list_frequency "red,blue,red,green,red" "," "red" websocket_frequency
assert_equal websocket_capitalize "TRG language"
assert_equal websocket_title "Trg Language Tools"
assert_equal websocket_reverse "three two one"
assert_equal websocket_digits "123"
assert_equal websocket_letters "ab"
assert_equal websocket_clamped 1
assert_equal websocket_approach 5
assert_equal websocket_distance 8
assert_equal websocket_in_range true
assert_equal websocket_frequency 3

add (server)
server_text_capitalize "tRG language" server_capitalize
server_text_title_case "trg language tools" server_title
server_text_reverse_words "one two three" server_reverse
server_text_keep_digits "a1b23" server_digits
server_text_remove_digits "a1b23" server_letters
server_number_clamp01 1.5 server_clamped
server_number_approach 2 8 3 server_approach
server_number_distance -3 5 server_distance
server_number_in_range 5 1 9 server_in_range
server_list_frequency "red,blue,red,green,red" "," "red" server_frequency
assert_equal server_capitalize "TRG language"
assert_equal server_title "Trg Language Tools"
assert_equal server_reverse "three two one"
assert_equal server_digits "123"
assert_equal server_letters "ab"
assert_equal server_clamped 1
assert_equal server_approach 5
assert_equal server_distance 8
assert_equal server_in_range true
assert_equal server_frequency 3

add (image)
image_text_capitalize "tRG language" image_capitalize
image_text_title_case "trg language tools" image_title
image_text_reverse_words "one two three" image_reverse
image_text_keep_digits "a1b23" image_digits
image_text_remove_digits "a1b23" image_letters
image_number_clamp01 1.5 image_clamped
image_number_approach 2 8 3 image_approach
image_number_distance -3 5 image_distance
image_number_in_range 5 1 9 image_in_range
image_list_frequency "red,blue,red,green,red" "," "red" image_frequency
assert_equal image_capitalize "TRG language"
assert_equal image_title "Trg Language Tools"
assert_equal image_reverse "three two one"
assert_equal image_digits "123"
assert_equal image_letters "ab"
assert_equal image_clamped 1
assert_equal image_approach 5
assert_equal image_distance 8
assert_equal image_in_range true
assert_equal image_frequency 3

add (spreadsheet)
spreadsheet_text_capitalize "tRG language" spreadsheet_capitalize
spreadsheet_text_title_case "trg language tools" spreadsheet_title
spreadsheet_text_reverse_words "one two three" spreadsheet_reverse
spreadsheet_text_keep_digits "a1b23" spreadsheet_digits
spreadsheet_text_remove_digits "a1b23" spreadsheet_letters
spreadsheet_number_clamp01 1.5 spreadsheet_clamped
spreadsheet_number_approach 2 8 3 spreadsheet_approach
spreadsheet_number_distance -3 5 spreadsheet_distance
spreadsheet_number_in_range 5 1 9 spreadsheet_in_range
spreadsheet_list_frequency "red,blue,red,green,red" "," "red" spreadsheet_frequency
assert_equal spreadsheet_capitalize "TRG language"
assert_equal spreadsheet_title "Trg Language Tools"
assert_equal spreadsheet_reverse "three two one"
assert_equal spreadsheet_digits "123"
assert_equal spreadsheet_letters "ab"
assert_equal spreadsheet_clamped 1
assert_equal spreadsheet_approach 5
assert_equal spreadsheet_distance 8
assert_equal spreadsheet_in_range true
assert_equal spreadsheet_frequency 3

add (markdown)
markdown_text_capitalize "tRG language" markdown_capitalize
markdown_text_title_case "trg language tools" markdown_title
markdown_text_reverse_words "one two three" markdown_reverse
markdown_text_keep_digits "a1b23" markdown_digits
markdown_text_remove_digits "a1b23" markdown_letters
markdown_number_clamp01 1.5 markdown_clamped
markdown_number_approach 2 8 3 markdown_approach
markdown_number_distance -3 5 markdown_distance
markdown_number_in_range 5 1 9 markdown_in_range
markdown_list_frequency "red,blue,red,green,red" "," "red" markdown_frequency
assert_equal markdown_capitalize "TRG language"
assert_equal markdown_title "Trg Language Tools"
assert_equal markdown_reverse "three two one"
assert_equal markdown_digits "123"
assert_equal markdown_letters "ab"
assert_equal markdown_clamped 1
assert_equal markdown_approach 5
assert_equal markdown_distance 8
assert_equal markdown_in_range true
assert_equal markdown_frequency 3

add (fonts)
fonts_text_capitalize "tRG language" fonts_capitalize
fonts_text_title_case "trg language tools" fonts_title
fonts_text_reverse_words "one two three" fonts_reverse
fonts_text_keep_digits "a1b23" fonts_digits
fonts_text_remove_digits "a1b23" fonts_letters
fonts_number_clamp01 1.5 fonts_clamped
fonts_number_approach 2 8 3 fonts_approach
fonts_number_distance -3 5 fonts_distance
fonts_number_in_range 5 1 9 fonts_in_range
fonts_list_frequency "red,blue,red,green,red" "," "red" fonts_frequency
assert_equal fonts_capitalize "TRG language"
assert_equal fonts_title "Trg Language Tools"
assert_equal fonts_reverse "three two one"
assert_equal fonts_digits "123"
assert_equal fonts_letters "ab"
assert_equal fonts_clamped 1
assert_equal fonts_approach 5
assert_equal fonts_distance 8
assert_equal fonts_in_range true
assert_equal fonts_frequency 3

add (clipboard)
clipboard_text_capitalize "tRG language" clipboard_capitalize
clipboard_text_title_case "trg language tools" clipboard_title
clipboard_text_reverse_words "one two three" clipboard_reverse
clipboard_text_keep_digits "a1b23" clipboard_digits
clipboard_text_remove_digits "a1b23" clipboard_letters
clipboard_number_clamp01 1.5 clipboard_clamped
clipboard_number_approach 2 8 3 clipboard_approach
clipboard_number_distance -3 5 clipboard_distance
clipboard_number_in_range 5 1 9 clipboard_in_range
clipboard_list_frequency "red,blue,red,green,red" "," "red" clipboard_frequency
assert_equal clipboard_capitalize "TRG language"
assert_equal clipboard_title "Trg Language Tools"
assert_equal clipboard_reverse "three two one"
assert_equal clipboard_digits "123"
assert_equal clipboard_letters "ab"
assert_equal clipboard_clamped 1
assert_equal clipboard_approach 5
assert_equal clipboard_distance 8
assert_equal clipboard_in_range true
assert_equal clipboard_frequency 3

add (notifications)
notifications_text_capitalize "tRG language" notifications_capitalize
notifications_text_title_case "trg language tools" notifications_title
notifications_text_reverse_words "one two three" notifications_reverse
notifications_text_keep_digits "a1b23" notifications_digits
notifications_text_remove_digits "a1b23" notifications_letters
notifications_number_clamp01 1.5 notifications_clamped
notifications_number_approach 2 8 3 notifications_approach
notifications_number_distance -3 5 notifications_distance
notifications_number_in_range 5 1 9 notifications_in_range
notifications_list_frequency "red,blue,red,green,red" "," "red" notifications_frequency
assert_equal notifications_capitalize "TRG language"
assert_equal notifications_title "Trg Language Tools"
assert_equal notifications_reverse "three two one"
assert_equal notifications_digits "123"
assert_equal notifications_letters "ab"
assert_equal notifications_clamped 1
assert_equal notifications_approach 5
assert_equal notifications_distance 8
assert_equal notifications_in_range true
assert_equal notifications_frequency 3

add (archive)
archive_text_capitalize "tRG language" archive_capitalize
archive_text_title_case "trg language tools" archive_title
archive_text_reverse_words "one two three" archive_reverse
archive_text_keep_digits "a1b23" archive_digits
archive_text_remove_digits "a1b23" archive_letters
archive_number_clamp01 1.5 archive_clamped
archive_number_approach 2 8 3 archive_approach
archive_number_distance -3 5 archive_distance
archive_number_in_range 5 1 9 archive_in_range
archive_list_frequency "red,blue,red,green,red" "," "red" archive_frequency
assert_equal archive_capitalize "TRG language"
assert_equal archive_title "Trg Language Tools"
assert_equal archive_reverse "three two one"
assert_equal archive_digits "123"
assert_equal archive_letters "ab"
assert_equal archive_clamped 1
assert_equal archive_approach 5
assert_equal archive_distance 8
assert_equal archive_in_range true
assert_equal archive_frequency 3

say "TRG_200_EXPANDED_LIBRARY_COMMANDS_PASSED"
