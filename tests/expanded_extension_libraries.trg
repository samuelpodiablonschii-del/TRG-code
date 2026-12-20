// Generated regression matrix: executes all 90 expanded utility commands in all 20 libraries.
// Each output variable is unique so failures can be located in the interpreter output.

add (video)
video_text_empty "TRG" video_text_empty_result
video_text_is_number "42" video_text_is_number_result
video_text_is_integer "42" video_text_is_integer_result
video_text_is_alpha "TRG" video_text_is_alpha_result
video_text_is_alphanumeric "TRG42" video_text_is_alphanumeric_result
video_text_is_digits "42" video_text_is_digits_result
video_text_is_lowercase "trg" video_text_is_lowercase_result
video_text_is_uppercase "TRG" video_text_is_uppercase_result
video_text_has_whitespace "TRG code" video_text_has_whitespace_result
video_text_first "TRG" video_text_first_result
video_text_last "TRG" video_text_last_result
video_text_before "TRG-code" "-" video_text_before_result
video_text_after "TRG-code" "-" video_text_after_result
video_text_slice "TRG language" 0 3 video_text_slice_result
video_text_pad_left "7" 3 "0" video_text_pad_left_result
video_text_pad_right "7" 3 "0" video_text_pad_right_result
video_text_repeat "go" 2 " " video_text_repeat_result
video_text_count "banana" "a" video_text_count_result
video_text_remove "banana" "a" video_text_remove_result
video_text_replace_first "banana" "a" "o" video_text_replace_first_result
video_text_trim_left "  TRG" video_text_trim_left_result
video_text_trim_right "TRG  " video_text_trim_right_result
video_text_collapse_spaces "a  b" video_text_collapse_spaces_result
video_text_line_count "TRG" video_text_line_count_result
video_text_get_line "one\ntwo" 2 video_text_get_line_result
video_text_split_count "a,b,c" "," video_text_split_count_result
video_text_first_word "TRG code" video_text_first_word_result
video_text_last_word "TRG code" video_text_last_word_result
video_text_remove_prefix "TRG-code" "TRG-" video_text_remove_prefix_result
video_text_remove_suffix "TRG-code" "-code" video_text_remove_suffix_result
video_number_abs -4 video_number_abs_result
video_number_round 2.6 video_number_round_result
video_number_floor 2.9 video_number_floor_result
video_number_ceil 2.1 video_number_ceil_result
video_number_sqrt 9 video_number_sqrt_result
video_number_log 1 video_number_log_result
video_number_log10 10 video_number_log10_result
video_number_sin 0 video_number_sin_result
video_number_cos 0 video_number_cos_result
video_number_tan 0 video_number_tan_result
video_number_min 3 2 video_number_min_result
video_number_max 3 2 video_number_max_result
video_number_clamp 15 0 10 video_number_clamp_result
video_number_lerp 0 10 0.5 video_number_lerp_result
video_number_map 5 0 10 0 100 video_number_map_result
video_number_percent 25 100 video_number_percent_result
video_number_sign -5 video_number_sign_result
video_number_even 4 video_number_even_result
video_number_odd 3 video_number_odd_result
video_number_is_finite 3 video_number_is_finite_result
video_path_normalize "tests/extended_libraries.trg" video_path_normalize_result
video_path_stem "tests/extended_libraries.trg" video_path_stem_result
video_path_parent "tests/extended_libraries.trg" video_path_parent_result
video_path_is_absolute "tests/extended_libraries.trg" video_path_is_absolute_result
video_path_is_file "tests/extended_libraries.trg" video_path_is_file_result
video_path_is_directory "tests" video_path_is_directory_result
video_path_exists "tests/extended_libraries.trg" video_path_exists_result
video_path_size "tests/extended_libraries.trg" video_path_size_result
video_path_depth "tests/extended_libraries.trg" video_path_depth_result
video_path_with_extension "tests/extended_libraries.trg" ".txt" video_path_with_extension_result
video_path_join "tests" "extended_libraries.trg" video_path_join_result
video_path_relative "tests" "tests/extended_libraries.trg" video_path_relative_result
video_path_extension_is "tests/extended_libraries.trg" ".trg" video_path_extension_is_result
video_path_filename_no_ext "tests/extended_libraries.trg" video_path_filename_no_ext_result
video_path_is_within_project "tests/extended_libraries.trg" video_path_is_within_project_result
video_list_count "a,b,a" "," video_list_count_result
video_list_first "a,b,a" "," video_list_first_result
video_list_last "a,b,a" "," video_list_last_result
video_list_contains "a,b,a" "," "b" video_list_contains_result
video_list_index "a,b,a" "," "b" video_list_index_result
video_list_item "a,b,a" "," 2 video_list_item_result
video_list_reverse "a,b,a" "," video_list_reverse_result
video_list_sort "c,a,b" "," video_list_sort_result
video_list_unique "a,b,a" "," video_list_unique_result
video_list_join "a,b,a" "," video_list_join_result
video_list_split "a,b,a" "," video_list_split_result
video_list_append "a,b" "," "c" video_list_append_result
video_list_prepend "a,b" "," "c" video_list_prepend_result
video_list_remove "a,b,a" "," "b" video_list_remove_result
video_list_sum "1,2,3" "," video_list_sum_result
video_hex_encode "TRG" video_hex_encode_result
video_hex_decode "545247" video_hex_decode_result
video_url_encode "TRG code" video_url_encode_result
video_url_decode "TRG+code" video_url_decode_result
video_html_escape "<tag>" video_html_escape_result
video_html_unescape "&lt;tag&gt;" video_html_unescape_result
video_json_escape "TRG" video_json_escape_result
video_csv_escape "a,b" video_csv_escape_result
video_slugify "TRG Code Language" video_slugify_result
video_uri_valid "https://example.com" video_uri_valid_result

add (camera)
camera_text_empty "TRG" camera_text_empty_result
camera_text_is_number "42" camera_text_is_number_result
camera_text_is_integer "42" camera_text_is_integer_result
camera_text_is_alpha "TRG" camera_text_is_alpha_result
camera_text_is_alphanumeric "TRG42" camera_text_is_alphanumeric_result
camera_text_is_digits "42" camera_text_is_digits_result
camera_text_is_lowercase "trg" camera_text_is_lowercase_result
camera_text_is_uppercase "TRG" camera_text_is_uppercase_result
camera_text_has_whitespace "TRG code" camera_text_has_whitespace_result
camera_text_first "TRG" camera_text_first_result
camera_text_last "TRG" camera_text_last_result
camera_text_before "TRG-code" "-" camera_text_before_result
camera_text_after "TRG-code" "-" camera_text_after_result
camera_text_slice "TRG language" 0 3 camera_text_slice_result
camera_text_pad_left "7" 3 "0" camera_text_pad_left_result
camera_text_pad_right "7" 3 "0" camera_text_pad_right_result
camera_text_repeat "go" 2 " " camera_text_repeat_result
camera_text_count "banana" "a" camera_text_count_result
camera_text_remove "banana" "a" camera_text_remove_result
camera_text_replace_first "banana" "a" "o" camera_text_replace_first_result
camera_text_trim_left "  TRG" camera_text_trim_left_result
camera_text_trim_right "TRG  " camera_text_trim_right_result
camera_text_collapse_spaces "a  b" camera_text_collapse_spaces_result
camera_text_line_count "TRG" camera_text_line_count_result
camera_text_get_line "one\ntwo" 2 camera_text_get_line_result
camera_text_split_count "a,b,c" "," camera_text_split_count_result
camera_text_first_word "TRG code" camera_text_first_word_result
camera_text_last_word "TRG code" camera_text_last_word_result
camera_text_remove_prefix "TRG-code" "TRG-" camera_text_remove_prefix_result
camera_text_remove_suffix "TRG-code" "-code" camera_text_remove_suffix_result
camera_number_abs -4 camera_number_abs_result
camera_number_round 2.6 camera_number_round_result
camera_number_floor 2.9 camera_number_floor_result
camera_number_ceil 2.1 camera_number_ceil_result
camera_number_sqrt 9 camera_number_sqrt_result
camera_number_log 1 camera_number_log_result
camera_number_log10 10 camera_number_log10_result
camera_number_sin 0 camera_number_sin_result
camera_number_cos 0 camera_number_cos_result
camera_number_tan 0 camera_number_tan_result
camera_number_min 3 2 camera_number_min_result
camera_number_max 3 2 camera_number_max_result
camera_number_clamp 15 0 10 camera_number_clamp_result
camera_number_lerp 0 10 0.5 camera_number_lerp_result
camera_number_map 5 0 10 0 100 camera_number_map_result
camera_number_percent 25 100 camera_number_percent_result
camera_number_sign -5 camera_number_sign_result
camera_number_even 4 camera_number_even_result
camera_number_odd 3 camera_number_odd_result
camera_number_is_finite 3 camera_number_is_finite_result
camera_path_normalize "tests/extended_libraries.trg" camera_path_normalize_result
camera_path_stem "tests/extended_libraries.trg" camera_path_stem_result
camera_path_parent "tests/extended_libraries.trg" camera_path_parent_result
camera_path_is_absolute "tests/extended_libraries.trg" camera_path_is_absolute_result
camera_path_is_file "tests/extended_libraries.trg" camera_path_is_file_result
camera_path_is_directory "tests" camera_path_is_directory_result
camera_path_exists "tests/extended_libraries.trg" camera_path_exists_result
camera_path_size "tests/extended_libraries.trg" camera_path_size_result
camera_path_depth "tests/extended_libraries.trg" camera_path_depth_result
camera_path_with_extension "tests/extended_libraries.trg" ".txt" camera_path_with_extension_result
camera_path_join "tests" "extended_libraries.trg" camera_path_join_result
camera_path_relative "tests" "tests/extended_libraries.trg" camera_path_relative_result
camera_path_extension_is "tests/extended_libraries.trg" ".trg" camera_path_extension_is_result
camera_path_filename_no_ext "tests/extended_libraries.trg" camera_path_filename_no_ext_result
camera_path_is_within_project "tests/extended_libraries.trg" camera_path_is_within_project_result
camera_list_count "a,b,a" "," camera_list_count_result
camera_list_first "a,b,a" "," camera_list_first_result
camera_list_last "a,b,a" "," camera_list_last_result
camera_list_contains "a,b,a" "," "b" camera_list_contains_result
camera_list_index "a,b,a" "," "b" camera_list_index_result
camera_list_item "a,b,a" "," 2 camera_list_item_result
camera_list_reverse "a,b,a" "," camera_list_reverse_result
camera_list_sort "c,a,b" "," camera_list_sort_result
camera_list_unique "a,b,a" "," camera_list_unique_result
camera_list_join "a,b,a" "," camera_list_join_result
camera_list_split "a,b,a" "," camera_list_split_result
camera_list_append "a,b" "," "c" camera_list_append_result
camera_list_prepend "a,b" "," "c" camera_list_prepend_result
camera_list_remove "a,b,a" "," "b" camera_list_remove_result
camera_list_sum "1,2,3" "," camera_list_sum_result
camera_hex_encode "TRG" camera_hex_encode_result
camera_hex_decode "545247" camera_hex_decode_result
camera_url_encode "TRG code" camera_url_encode_result
camera_url_decode "TRG+code" camera_url_decode_result
camera_html_escape "<tag>" camera_html_escape_result
camera_html_unescape "&lt;tag&gt;" camera_html_unescape_result
camera_json_escape "TRG" camera_json_escape_result
camera_csv_escape "a,b" camera_csv_escape_result
camera_slugify "TRG Code Language" camera_slugify_result
camera_uri_valid "https://example.com" camera_uri_valid_result

add (speech)
speech_text_empty "TRG" speech_text_empty_result
speech_text_is_number "42" speech_text_is_number_result
speech_text_is_integer "42" speech_text_is_integer_result
speech_text_is_alpha "TRG" speech_text_is_alpha_result
speech_text_is_alphanumeric "TRG42" speech_text_is_alphanumeric_result
speech_text_is_digits "42" speech_text_is_digits_result
speech_text_is_lowercase "trg" speech_text_is_lowercase_result
speech_text_is_uppercase "TRG" speech_text_is_uppercase_result
speech_text_has_whitespace "TRG code" speech_text_has_whitespace_result
speech_text_first "TRG" speech_text_first_result
speech_text_last "TRG" speech_text_last_result
speech_text_before "TRG-code" "-" speech_text_before_result
speech_text_after "TRG-code" "-" speech_text_after_result
speech_text_slice "TRG language" 0 3 speech_text_slice_result
speech_text_pad_left "7" 3 "0" speech_text_pad_left_result
speech_text_pad_right "7" 3 "0" speech_text_pad_right_result
speech_text_repeat "go" 2 " " speech_text_repeat_result
speech_text_count "banana" "a" speech_text_count_result
speech_text_remove "banana" "a" speech_text_remove_result
speech_text_replace_first "banana" "a" "o" speech_text_replace_first_result
speech_text_trim_left "  TRG" speech_text_trim_left_result
speech_text_trim_right "TRG  " speech_text_trim_right_result
speech_text_collapse_spaces "a  b" speech_text_collapse_spaces_result
speech_text_line_count "TRG" speech_text_line_count_result
speech_text_get_line "one\ntwo" 2 speech_text_get_line_result
speech_text_split_count "a,b,c" "," speech_text_split_count_result
speech_text_first_word "TRG code" speech_text_first_word_result
speech_text_last_word "TRG code" speech_text_last_word_result
speech_text_remove_prefix "TRG-code" "TRG-" speech_text_remove_prefix_result
speech_text_remove_suffix "TRG-code" "-code" speech_text_remove_suffix_result
speech_number_abs -4 speech_number_abs_result
speech_number_round 2.6 speech_number_round_result
speech_number_floor 2.9 speech_number_floor_result
speech_number_ceil 2.1 speech_number_ceil_result
speech_number_sqrt 9 speech_number_sqrt_result
speech_number_log 1 speech_number_log_result
speech_number_log10 10 speech_number_log10_result
speech_number_sin 0 speech_number_sin_result
speech_number_cos 0 speech_number_cos_result
speech_number_tan 0 speech_number_tan_result
speech_number_min 3 2 speech_number_min_result
speech_number_max 3 2 speech_number_max_result
speech_number_clamp 15 0 10 speech_number_clamp_result
speech_number_lerp 0 10 0.5 speech_number_lerp_result
speech_number_map 5 0 10 0 100 speech_number_map_result
speech_number_percent 25 100 speech_number_percent_result
speech_number_sign -5 speech_number_sign_result
speech_number_even 4 speech_number_even_result
speech_number_odd 3 speech_number_odd_result
speech_number_is_finite 3 speech_number_is_finite_result
speech_path_normalize "tests/extended_libraries.trg" speech_path_normalize_result
speech_path_stem "tests/extended_libraries.trg" speech_path_stem_result
speech_path_parent "tests/extended_libraries.trg" speech_path_parent_result
speech_path_is_absolute "tests/extended_libraries.trg" speech_path_is_absolute_result
speech_path_is_file "tests/extended_libraries.trg" speech_path_is_file_result
speech_path_is_directory "tests" speech_path_is_directory_result
speech_path_exists "tests/extended_libraries.trg" speech_path_exists_result
speech_path_size "tests/extended_libraries.trg" speech_path_size_result
speech_path_depth "tests/extended_libraries.trg" speech_path_depth_result
speech_path_with_extension "tests/extended_libraries.trg" ".txt" speech_path_with_extension_result
speech_path_join "tests" "extended_libraries.trg" speech_path_join_result
speech_path_relative "tests" "tests/extended_libraries.trg" speech_path_relative_result
speech_path_extension_is "tests/extended_libraries.trg" ".trg" speech_path_extension_is_result
speech_path_filename_no_ext "tests/extended_libraries.trg" speech_path_filename_no_ext_result
speech_path_is_within_project "tests/extended_libraries.trg" speech_path_is_within_project_result
speech_list_count "a,b,a" "," speech_list_count_result
speech_list_first "a,b,a" "," speech_list_first_result
speech_list_last "a,b,a" "," speech_list_last_result
speech_list_contains "a,b,a" "," "b" speech_list_contains_result
speech_list_index "a,b,a" "," "b" speech_list_index_result
speech_list_item "a,b,a" "," 2 speech_list_item_result
speech_list_reverse "a,b,a" "," speech_list_reverse_result
speech_list_sort "c,a,b" "," speech_list_sort_result
speech_list_unique "a,b,a" "," speech_list_unique_result
speech_list_join "a,b,a" "," speech_list_join_result
speech_list_split "a,b,a" "," speech_list_split_result
speech_list_append "a,b" "," "c" speech_list_append_result
speech_list_prepend "a,b" "," "c" speech_list_prepend_result
speech_list_remove "a,b,a" "," "b" speech_list_remove_result
speech_list_sum "1,2,3" "," speech_list_sum_result
speech_hex_encode "TRG" speech_hex_encode_result
speech_hex_decode "545247" speech_hex_decode_result
speech_url_encode "TRG code" speech_url_encode_result
speech_url_decode "TRG+code" speech_url_decode_result
speech_html_escape "<tag>" speech_html_escape_result
speech_html_unescape "&lt;tag&gt;" speech_html_unescape_result
speech_json_escape "TRG" speech_json_escape_result
speech_csv_escape "a,b" speech_csv_escape_result
speech_slugify "TRG Code Language" speech_slugify_result
speech_uri_valid "https://example.com" speech_uri_valid_result

add (midi)
midi_text_empty "TRG" midi_text_empty_result
midi_text_is_number "42" midi_text_is_number_result
midi_text_is_integer "42" midi_text_is_integer_result
midi_text_is_alpha "TRG" midi_text_is_alpha_result
midi_text_is_alphanumeric "TRG42" midi_text_is_alphanumeric_result
midi_text_is_digits "42" midi_text_is_digits_result
midi_text_is_lowercase "trg" midi_text_is_lowercase_result
midi_text_is_uppercase "TRG" midi_text_is_uppercase_result
midi_text_has_whitespace "TRG code" midi_text_has_whitespace_result
midi_text_first "TRG" midi_text_first_result
midi_text_last "TRG" midi_text_last_result
midi_text_before "TRG-code" "-" midi_text_before_result
midi_text_after "TRG-code" "-" midi_text_after_result
midi_text_slice "TRG language" 0 3 midi_text_slice_result
midi_text_pad_left "7" 3 "0" midi_text_pad_left_result
midi_text_pad_right "7" 3 "0" midi_text_pad_right_result
midi_text_repeat "go" 2 " " midi_text_repeat_result
midi_text_count "banana" "a" midi_text_count_result
midi_text_remove "banana" "a" midi_text_remove_result
midi_text_replace_first "banana" "a" "o" midi_text_replace_first_result
midi_text_trim_left "  TRG" midi_text_trim_left_result
midi_text_trim_right "TRG  " midi_text_trim_right_result
midi_text_collapse_spaces "a  b" midi_text_collapse_spaces_result
midi_text_line_count "TRG" midi_text_line_count_result
midi_text_get_line "one\ntwo" 2 midi_text_get_line_result
midi_text_split_count "a,b,c" "," midi_text_split_count_result
midi_text_first_word "TRG code" midi_text_first_word_result
midi_text_last_word "TRG code" midi_text_last_word_result
midi_text_remove_prefix "TRG-code" "TRG-" midi_text_remove_prefix_result
midi_text_remove_suffix "TRG-code" "-code" midi_text_remove_suffix_result
midi_number_abs -4 midi_number_abs_result
midi_number_round 2.6 midi_number_round_result
midi_number_floor 2.9 midi_number_floor_result
midi_number_ceil 2.1 midi_number_ceil_result
midi_number_sqrt 9 midi_number_sqrt_result
midi_number_log 1 midi_number_log_result
midi_number_log10 10 midi_number_log10_result
midi_number_sin 0 midi_number_sin_result
midi_number_cos 0 midi_number_cos_result
midi_number_tan 0 midi_number_tan_result
midi_number_min 3 2 midi_number_min_result
midi_number_max 3 2 midi_number_max_result
midi_number_clamp 15 0 10 midi_number_clamp_result
midi_number_lerp 0 10 0.5 midi_number_lerp_result
midi_number_map 5 0 10 0 100 midi_number_map_result
midi_number_percent 25 100 midi_number_percent_result
midi_number_sign -5 midi_number_sign_result
midi_number_even 4 midi_number_even_result
midi_number_odd 3 midi_number_odd_result
midi_number_is_finite 3 midi_number_is_finite_result
midi_path_normalize "tests/extended_libraries.trg" midi_path_normalize_result
midi_path_stem "tests/extended_libraries.trg" midi_path_stem_result
midi_path_parent "tests/extended_libraries.trg" midi_path_parent_result
midi_path_is_absolute "tests/extended_libraries.trg" midi_path_is_absolute_result
midi_path_is_file "tests/extended_libraries.trg" midi_path_is_file_result
midi_path_is_directory "tests" midi_path_is_directory_result
midi_path_exists "tests/extended_libraries.trg" midi_path_exists_result
midi_path_size "tests/extended_libraries.trg" midi_path_size_result
midi_path_depth "tests/extended_libraries.trg" midi_path_depth_result
midi_path_with_extension "tests/extended_libraries.trg" ".txt" midi_path_with_extension_result
midi_path_join "tests" "extended_libraries.trg" midi_path_join_result
midi_path_relative "tests" "tests/extended_libraries.trg" midi_path_relative_result
midi_path_extension_is "tests/extended_libraries.trg" ".trg" midi_path_extension_is_result
midi_path_filename_no_ext "tests/extended_libraries.trg" midi_path_filename_no_ext_result
midi_path_is_within_project "tests/extended_libraries.trg" midi_path_is_within_project_result
midi_list_count "a,b,a" "," midi_list_count_result
midi_list_first "a,b,a" "," midi_list_first_result
midi_list_last "a,b,a" "," midi_list_last_result
midi_list_contains "a,b,a" "," "b" midi_list_contains_result
midi_list_index "a,b,a" "," "b" midi_list_index_result
midi_list_item "a,b,a" "," 2 midi_list_item_result
midi_list_reverse "a,b,a" "," midi_list_reverse_result
midi_list_sort "c,a,b" "," midi_list_sort_result
midi_list_unique "a,b,a" "," midi_list_unique_result
midi_list_join "a,b,a" "," midi_list_join_result
midi_list_split "a,b,a" "," midi_list_split_result
midi_list_append "a,b" "," "c" midi_list_append_result
midi_list_prepend "a,b" "," "c" midi_list_prepend_result
midi_list_remove "a,b,a" "," "b" midi_list_remove_result
midi_list_sum "1,2,3" "," midi_list_sum_result
midi_hex_encode "TRG" midi_hex_encode_result
midi_hex_decode "545247" midi_hex_decode_result
midi_url_encode "TRG code" midi_url_encode_result
midi_url_decode "TRG+code" midi_url_decode_result
midi_html_escape "<tag>" midi_html_escape_result
midi_html_unescape "&lt;tag&gt;" midi_html_unescape_result
midi_json_escape "TRG" midi_json_escape_result
midi_csv_escape "a,b" midi_csv_escape_result
midi_slugify "TRG Code Language" midi_slugify_result
midi_uri_valid "https://example.com" midi_uri_valid_result

add (microphone)
microphone_text_empty "TRG" microphone_text_empty_result
microphone_text_is_number "42" microphone_text_is_number_result
microphone_text_is_integer "42" microphone_text_is_integer_result
microphone_text_is_alpha "TRG" microphone_text_is_alpha_result
microphone_text_is_alphanumeric "TRG42" microphone_text_is_alphanumeric_result
microphone_text_is_digits "42" microphone_text_is_digits_result
microphone_text_is_lowercase "trg" microphone_text_is_lowercase_result
microphone_text_is_uppercase "TRG" microphone_text_is_uppercase_result
microphone_text_has_whitespace "TRG code" microphone_text_has_whitespace_result
microphone_text_first "TRG" microphone_text_first_result
microphone_text_last "TRG" microphone_text_last_result
microphone_text_before "TRG-code" "-" microphone_text_before_result
microphone_text_after "TRG-code" "-" microphone_text_after_result
microphone_text_slice "TRG language" 0 3 microphone_text_slice_result
microphone_text_pad_left "7" 3 "0" microphone_text_pad_left_result
microphone_text_pad_right "7" 3 "0" microphone_text_pad_right_result
microphone_text_repeat "go" 2 " " microphone_text_repeat_result
microphone_text_count "banana" "a" microphone_text_count_result
microphone_text_remove "banana" "a" microphone_text_remove_result
microphone_text_replace_first "banana" "a" "o" microphone_text_replace_first_result
microphone_text_trim_left "  TRG" microphone_text_trim_left_result
microphone_text_trim_right "TRG  " microphone_text_trim_right_result
microphone_text_collapse_spaces "a  b" microphone_text_collapse_spaces_result
microphone_text_line_count "TRG" microphone_text_line_count_result
microphone_text_get_line "one\ntwo" 2 microphone_text_get_line_result
microphone_text_split_count "a,b,c" "," microphone_text_split_count_result
microphone_text_first_word "TRG code" microphone_text_first_word_result
microphone_text_last_word "TRG code" microphone_text_last_word_result
microphone_text_remove_prefix "TRG-code" "TRG-" microphone_text_remove_prefix_result
microphone_text_remove_suffix "TRG-code" "-code" microphone_text_remove_suffix_result
microphone_number_abs -4 microphone_number_abs_result
microphone_number_round 2.6 microphone_number_round_result
microphone_number_floor 2.9 microphone_number_floor_result
microphone_number_ceil 2.1 microphone_number_ceil_result
microphone_number_sqrt 9 microphone_number_sqrt_result
microphone_number_log 1 microphone_number_log_result
microphone_number_log10 10 microphone_number_log10_result
microphone_number_sin 0 microphone_number_sin_result
microphone_number_cos 0 microphone_number_cos_result
microphone_number_tan 0 microphone_number_tan_result
microphone_number_min 3 2 microphone_number_min_result
microphone_number_max 3 2 microphone_number_max_result
microphone_number_clamp 15 0 10 microphone_number_clamp_result
microphone_number_lerp 0 10 0.5 microphone_number_lerp_result
microphone_number_map 5 0 10 0 100 microphone_number_map_result
microphone_number_percent 25 100 microphone_number_percent_result
microphone_number_sign -5 microphone_number_sign_result
microphone_number_even 4 microphone_number_even_result
microphone_number_odd 3 microphone_number_odd_result
microphone_number_is_finite 3 microphone_number_is_finite_result
microphone_path_normalize "tests/extended_libraries.trg" microphone_path_normalize_result
microphone_path_stem "tests/extended_libraries.trg" microphone_path_stem_result
microphone_path_parent "tests/extended_libraries.trg" microphone_path_parent_result
microphone_path_is_absolute "tests/extended_libraries.trg" microphone_path_is_absolute_result
microphone_path_is_file "tests/extended_libraries.trg" microphone_path_is_file_result
microphone_path_is_directory "tests" microphone_path_is_directory_result
microphone_path_exists "tests/extended_libraries.trg" microphone_path_exists_result
microphone_path_size "tests/extended_libraries.trg" microphone_path_size_result
microphone_path_depth "tests/extended_libraries.trg" microphone_path_depth_result
microphone_path_with_extension "tests/extended_libraries.trg" ".txt" microphone_path_with_extension_result
microphone_path_join "tests" "extended_libraries.trg" microphone_path_join_result
microphone_path_relative "tests" "tests/extended_libraries.trg" microphone_path_relative_result
microphone_path_extension_is "tests/extended_libraries.trg" ".trg" microphone_path_extension_is_result
microphone_path_filename_no_ext "tests/extended_libraries.trg" microphone_path_filename_no_ext_result
microphone_path_is_within_project "tests/extended_libraries.trg" microphone_path_is_within_project_result
microphone_list_count "a,b,a" "," microphone_list_count_result
microphone_list_first "a,b,a" "," microphone_list_first_result
microphone_list_last "a,b,a" "," microphone_list_last_result
microphone_list_contains "a,b,a" "," "b" microphone_list_contains_result
microphone_list_index "a,b,a" "," "b" microphone_list_index_result
microphone_list_item "a,b,a" "," 2 microphone_list_item_result
microphone_list_reverse "a,b,a" "," microphone_list_reverse_result
microphone_list_sort "c,a,b" "," microphone_list_sort_result
microphone_list_unique "a,b,a" "," microphone_list_unique_result
microphone_list_join "a,b,a" "," microphone_list_join_result
microphone_list_split "a,b,a" "," microphone_list_split_result
microphone_list_append "a,b" "," "c" microphone_list_append_result
microphone_list_prepend "a,b" "," "c" microphone_list_prepend_result
microphone_list_remove "a,b,a" "," "b" microphone_list_remove_result
microphone_list_sum "1,2,3" "," microphone_list_sum_result
microphone_hex_encode "TRG" microphone_hex_encode_result
microphone_hex_decode "545247" microphone_hex_decode_result
microphone_url_encode "TRG code" microphone_url_encode_result
microphone_url_decode "TRG+code" microphone_url_decode_result
microphone_html_escape "<tag>" microphone_html_escape_result
microphone_html_unescape "&lt;tag&gt;" microphone_html_unescape_result
microphone_json_escape "TRG" microphone_json_escape_result
microphone_csv_escape "a,b" microphone_csv_escape_result
microphone_slugify "TRG Code Language" microphone_slugify_result
microphone_uri_valid "https://example.com" microphone_uri_valid_result

add (bluetooth)
bluetooth_text_empty "TRG" bluetooth_text_empty_result
bluetooth_text_is_number "42" bluetooth_text_is_number_result
bluetooth_text_is_integer "42" bluetooth_text_is_integer_result
bluetooth_text_is_alpha "TRG" bluetooth_text_is_alpha_result
bluetooth_text_is_alphanumeric "TRG42" bluetooth_text_is_alphanumeric_result
bluetooth_text_is_digits "42" bluetooth_text_is_digits_result
bluetooth_text_is_lowercase "trg" bluetooth_text_is_lowercase_result
bluetooth_text_is_uppercase "TRG" bluetooth_text_is_uppercase_result
bluetooth_text_has_whitespace "TRG code" bluetooth_text_has_whitespace_result
bluetooth_text_first "TRG" bluetooth_text_first_result
bluetooth_text_last "TRG" bluetooth_text_last_result
bluetooth_text_before "TRG-code" "-" bluetooth_text_before_result
bluetooth_text_after "TRG-code" "-" bluetooth_text_after_result
bluetooth_text_slice "TRG language" 0 3 bluetooth_text_slice_result
bluetooth_text_pad_left "7" 3 "0" bluetooth_text_pad_left_result
bluetooth_text_pad_right "7" 3 "0" bluetooth_text_pad_right_result
bluetooth_text_repeat "go" 2 " " bluetooth_text_repeat_result
bluetooth_text_count "banana" "a" bluetooth_text_count_result
bluetooth_text_remove "banana" "a" bluetooth_text_remove_result
bluetooth_text_replace_first "banana" "a" "o" bluetooth_text_replace_first_result
bluetooth_text_trim_left "  TRG" bluetooth_text_trim_left_result
bluetooth_text_trim_right "TRG  " bluetooth_text_trim_right_result
bluetooth_text_collapse_spaces "a  b" bluetooth_text_collapse_spaces_result
bluetooth_text_line_count "TRG" bluetooth_text_line_count_result
bluetooth_text_get_line "one\ntwo" 2 bluetooth_text_get_line_result
bluetooth_text_split_count "a,b,c" "," bluetooth_text_split_count_result
bluetooth_text_first_word "TRG code" bluetooth_text_first_word_result
bluetooth_text_last_word "TRG code" bluetooth_text_last_word_result
bluetooth_text_remove_prefix "TRG-code" "TRG-" bluetooth_text_remove_prefix_result
bluetooth_text_remove_suffix "TRG-code" "-code" bluetooth_text_remove_suffix_result
bluetooth_number_abs -4 bluetooth_number_abs_result
bluetooth_number_round 2.6 bluetooth_number_round_result
bluetooth_number_floor 2.9 bluetooth_number_floor_result
bluetooth_number_ceil 2.1 bluetooth_number_ceil_result
bluetooth_number_sqrt 9 bluetooth_number_sqrt_result
bluetooth_number_log 1 bluetooth_number_log_result
bluetooth_number_log10 10 bluetooth_number_log10_result
bluetooth_number_sin 0 bluetooth_number_sin_result
bluetooth_number_cos 0 bluetooth_number_cos_result
bluetooth_number_tan 0 bluetooth_number_tan_result
bluetooth_number_min 3 2 bluetooth_number_min_result
bluetooth_number_max 3 2 bluetooth_number_max_result
bluetooth_number_clamp 15 0 10 bluetooth_number_clamp_result
bluetooth_number_lerp 0 10 0.5 bluetooth_number_lerp_result
bluetooth_number_map 5 0 10 0 100 bluetooth_number_map_result
bluetooth_number_percent 25 100 bluetooth_number_percent_result
bluetooth_number_sign -5 bluetooth_number_sign_result
bluetooth_number_even 4 bluetooth_number_even_result
bluetooth_number_odd 3 bluetooth_number_odd_result
bluetooth_number_is_finite 3 bluetooth_number_is_finite_result
bluetooth_path_normalize "tests/extended_libraries.trg" bluetooth_path_normalize_result
bluetooth_path_stem "tests/extended_libraries.trg" bluetooth_path_stem_result
bluetooth_path_parent "tests/extended_libraries.trg" bluetooth_path_parent_result
bluetooth_path_is_absolute "tests/extended_libraries.trg" bluetooth_path_is_absolute_result
bluetooth_path_is_file "tests/extended_libraries.trg" bluetooth_path_is_file_result
bluetooth_path_is_directory "tests" bluetooth_path_is_directory_result
bluetooth_path_exists "tests/extended_libraries.trg" bluetooth_path_exists_result
bluetooth_path_size "tests/extended_libraries.trg" bluetooth_path_size_result
bluetooth_path_depth "tests/extended_libraries.trg" bluetooth_path_depth_result
bluetooth_path_with_extension "tests/extended_libraries.trg" ".txt" bluetooth_path_with_extension_result
bluetooth_path_join "tests" "extended_libraries.trg" bluetooth_path_join_result
bluetooth_path_relative "tests" "tests/extended_libraries.trg" bluetooth_path_relative_result
bluetooth_path_extension_is "tests/extended_libraries.trg" ".trg" bluetooth_path_extension_is_result
bluetooth_path_filename_no_ext "tests/extended_libraries.trg" bluetooth_path_filename_no_ext_result
bluetooth_path_is_within_project "tests/extended_libraries.trg" bluetooth_path_is_within_project_result
bluetooth_list_count "a,b,a" "," bluetooth_list_count_result
bluetooth_list_first "a,b,a" "," bluetooth_list_first_result
bluetooth_list_last "a,b,a" "," bluetooth_list_last_result
bluetooth_list_contains "a,b,a" "," "b" bluetooth_list_contains_result
bluetooth_list_index "a,b,a" "," "b" bluetooth_list_index_result
bluetooth_list_item "a,b,a" "," 2 bluetooth_list_item_result
bluetooth_list_reverse "a,b,a" "," bluetooth_list_reverse_result
bluetooth_list_sort "c,a,b" "," bluetooth_list_sort_result
bluetooth_list_unique "a,b,a" "," bluetooth_list_unique_result
bluetooth_list_join "a,b,a" "," bluetooth_list_join_result
bluetooth_list_split "a,b,a" "," bluetooth_list_split_result
bluetooth_list_append "a,b" "," "c" bluetooth_list_append_result
bluetooth_list_prepend "a,b" "," "c" bluetooth_list_prepend_result
bluetooth_list_remove "a,b,a" "," "b" bluetooth_list_remove_result
bluetooth_list_sum "1,2,3" "," bluetooth_list_sum_result
bluetooth_hex_encode "TRG" bluetooth_hex_encode_result
bluetooth_hex_decode "545247" bluetooth_hex_decode_result
bluetooth_url_encode "TRG code" bluetooth_url_encode_result
bluetooth_url_decode "TRG+code" bluetooth_url_decode_result
bluetooth_html_escape "<tag>" bluetooth_html_escape_result
bluetooth_html_unescape "&lt;tag&gt;" bluetooth_html_unescape_result
bluetooth_json_escape "TRG" bluetooth_json_escape_result
bluetooth_csv_escape "a,b" bluetooth_csv_escape_result
bluetooth_slugify "TRG Code Language" bluetooth_slugify_result
bluetooth_uri_valid "https://example.com" bluetooth_uri_valid_result

add (gps)
gps_text_empty "TRG" gps_text_empty_result
gps_text_is_number "42" gps_text_is_number_result
gps_text_is_integer "42" gps_text_is_integer_result
gps_text_is_alpha "TRG" gps_text_is_alpha_result
gps_text_is_alphanumeric "TRG42" gps_text_is_alphanumeric_result
gps_text_is_digits "42" gps_text_is_digits_result
gps_text_is_lowercase "trg" gps_text_is_lowercase_result
gps_text_is_uppercase "TRG" gps_text_is_uppercase_result
gps_text_has_whitespace "TRG code" gps_text_has_whitespace_result
gps_text_first "TRG" gps_text_first_result
gps_text_last "TRG" gps_text_last_result
gps_text_before "TRG-code" "-" gps_text_before_result
gps_text_after "TRG-code" "-" gps_text_after_result
gps_text_slice "TRG language" 0 3 gps_text_slice_result
gps_text_pad_left "7" 3 "0" gps_text_pad_left_result
gps_text_pad_right "7" 3 "0" gps_text_pad_right_result
gps_text_repeat "go" 2 " " gps_text_repeat_result
gps_text_count "banana" "a" gps_text_count_result
gps_text_remove "banana" "a" gps_text_remove_result
gps_text_replace_first "banana" "a" "o" gps_text_replace_first_result
gps_text_trim_left "  TRG" gps_text_trim_left_result
gps_text_trim_right "TRG  " gps_text_trim_right_result
gps_text_collapse_spaces "a  b" gps_text_collapse_spaces_result
gps_text_line_count "TRG" gps_text_line_count_result
gps_text_get_line "one\ntwo" 2 gps_text_get_line_result
gps_text_split_count "a,b,c" "," gps_text_split_count_result
gps_text_first_word "TRG code" gps_text_first_word_result
gps_text_last_word "TRG code" gps_text_last_word_result
gps_text_remove_prefix "TRG-code" "TRG-" gps_text_remove_prefix_result
gps_text_remove_suffix "TRG-code" "-code" gps_text_remove_suffix_result
gps_number_abs -4 gps_number_abs_result
gps_number_round 2.6 gps_number_round_result
gps_number_floor 2.9 gps_number_floor_result
gps_number_ceil 2.1 gps_number_ceil_result
gps_number_sqrt 9 gps_number_sqrt_result
gps_number_log 1 gps_number_log_result
gps_number_log10 10 gps_number_log10_result
gps_number_sin 0 gps_number_sin_result
gps_number_cos 0 gps_number_cos_result
gps_number_tan 0 gps_number_tan_result
gps_number_min 3 2 gps_number_min_result
gps_number_max 3 2 gps_number_max_result
gps_number_clamp 15 0 10 gps_number_clamp_result
gps_number_lerp 0 10 0.5 gps_number_lerp_result
gps_number_map 5 0 10 0 100 gps_number_map_result
gps_number_percent 25 100 gps_number_percent_result
gps_number_sign -5 gps_number_sign_result
gps_number_even 4 gps_number_even_result
gps_number_odd 3 gps_number_odd_result
gps_number_is_finite 3 gps_number_is_finite_result
gps_path_normalize "tests/extended_libraries.trg" gps_path_normalize_result
gps_path_stem "tests/extended_libraries.trg" gps_path_stem_result
gps_path_parent "tests/extended_libraries.trg" gps_path_parent_result
gps_path_is_absolute "tests/extended_libraries.trg" gps_path_is_absolute_result
gps_path_is_file "tests/extended_libraries.trg" gps_path_is_file_result
gps_path_is_directory "tests" gps_path_is_directory_result
gps_path_exists "tests/extended_libraries.trg" gps_path_exists_result
gps_path_size "tests/extended_libraries.trg" gps_path_size_result
gps_path_depth "tests/extended_libraries.trg" gps_path_depth_result
gps_path_with_extension "tests/extended_libraries.trg" ".txt" gps_path_with_extension_result
gps_path_join "tests" "extended_libraries.trg" gps_path_join_result
gps_path_relative "tests" "tests/extended_libraries.trg" gps_path_relative_result
gps_path_extension_is "tests/extended_libraries.trg" ".trg" gps_path_extension_is_result
gps_path_filename_no_ext "tests/extended_libraries.trg" gps_path_filename_no_ext_result
gps_path_is_within_project "tests/extended_libraries.trg" gps_path_is_within_project_result
gps_list_count "a,b,a" "," gps_list_count_result
gps_list_first "a,b,a" "," gps_list_first_result
gps_list_last "a,b,a" "," gps_list_last_result
gps_list_contains "a,b,a" "," "b" gps_list_contains_result
gps_list_index "a,b,a" "," "b" gps_list_index_result
gps_list_item "a,b,a" "," 2 gps_list_item_result
gps_list_reverse "a,b,a" "," gps_list_reverse_result
gps_list_sort "c,a,b" "," gps_list_sort_result
gps_list_unique "a,b,a" "," gps_list_unique_result
gps_list_join "a,b,a" "," gps_list_join_result
gps_list_split "a,b,a" "," gps_list_split_result
gps_list_append "a,b" "," "c" gps_list_append_result
gps_list_prepend "a,b" "," "c" gps_list_prepend_result
gps_list_remove "a,b,a" "," "b" gps_list_remove_result
gps_list_sum "1,2,3" "," gps_list_sum_result
gps_hex_encode "TRG" gps_hex_encode_result
gps_hex_decode "545247" gps_hex_decode_result
gps_url_encode "TRG code" gps_url_encode_result
gps_url_decode "TRG+code" gps_url_decode_result
gps_html_escape "<tag>" gps_html_escape_result
gps_html_unescape "&lt;tag&gt;" gps_html_unescape_result
gps_json_escape "TRG" gps_json_escape_result
gps_csv_escape "a,b" gps_csv_escape_result
gps_slugify "TRG Code Language" gps_slugify_result
gps_uri_valid "https://example.com" gps_uri_valid_result

add (sensors)
sensors_text_empty "TRG" sensors_text_empty_result
sensors_text_is_number "42" sensors_text_is_number_result
sensors_text_is_integer "42" sensors_text_is_integer_result
sensors_text_is_alpha "TRG" sensors_text_is_alpha_result
sensors_text_is_alphanumeric "TRG42" sensors_text_is_alphanumeric_result
sensors_text_is_digits "42" sensors_text_is_digits_result
sensors_text_is_lowercase "trg" sensors_text_is_lowercase_result
sensors_text_is_uppercase "TRG" sensors_text_is_uppercase_result
sensors_text_has_whitespace "TRG code" sensors_text_has_whitespace_result
sensors_text_first "TRG" sensors_text_first_result
sensors_text_last "TRG" sensors_text_last_result
sensors_text_before "TRG-code" "-" sensors_text_before_result
sensors_text_after "TRG-code" "-" sensors_text_after_result
sensors_text_slice "TRG language" 0 3 sensors_text_slice_result
sensors_text_pad_left "7" 3 "0" sensors_text_pad_left_result
sensors_text_pad_right "7" 3 "0" sensors_text_pad_right_result
sensors_text_repeat "go" 2 " " sensors_text_repeat_result
sensors_text_count "banana" "a" sensors_text_count_result
sensors_text_remove "banana" "a" sensors_text_remove_result
sensors_text_replace_first "banana" "a" "o" sensors_text_replace_first_result
sensors_text_trim_left "  TRG" sensors_text_trim_left_result
sensors_text_trim_right "TRG  " sensors_text_trim_right_result
sensors_text_collapse_spaces "a  b" sensors_text_collapse_spaces_result
sensors_text_line_count "TRG" sensors_text_line_count_result
sensors_text_get_line "one\ntwo" 2 sensors_text_get_line_result
sensors_text_split_count "a,b,c" "," sensors_text_split_count_result
sensors_text_first_word "TRG code" sensors_text_first_word_result
sensors_text_last_word "TRG code" sensors_text_last_word_result
sensors_text_remove_prefix "TRG-code" "TRG-" sensors_text_remove_prefix_result
sensors_text_remove_suffix "TRG-code" "-code" sensors_text_remove_suffix_result
sensors_number_abs -4 sensors_number_abs_result
sensors_number_round 2.6 sensors_number_round_result
sensors_number_floor 2.9 sensors_number_floor_result
sensors_number_ceil 2.1 sensors_number_ceil_result
sensors_number_sqrt 9 sensors_number_sqrt_result
sensors_number_log 1 sensors_number_log_result
sensors_number_log10 10 sensors_number_log10_result
sensors_number_sin 0 sensors_number_sin_result
sensors_number_cos 0 sensors_number_cos_result
sensors_number_tan 0 sensors_number_tan_result
sensors_number_min 3 2 sensors_number_min_result
sensors_number_max 3 2 sensors_number_max_result
sensors_number_clamp 15 0 10 sensors_number_clamp_result
sensors_number_lerp 0 10 0.5 sensors_number_lerp_result
sensors_number_map 5 0 10 0 100 sensors_number_map_result
sensors_number_percent 25 100 sensors_number_percent_result
sensors_number_sign -5 sensors_number_sign_result
sensors_number_even 4 sensors_number_even_result
sensors_number_odd 3 sensors_number_odd_result
sensors_number_is_finite 3 sensors_number_is_finite_result
sensors_path_normalize "tests/extended_libraries.trg" sensors_path_normalize_result
sensors_path_stem "tests/extended_libraries.trg" sensors_path_stem_result
sensors_path_parent "tests/extended_libraries.trg" sensors_path_parent_result
sensors_path_is_absolute "tests/extended_libraries.trg" sensors_path_is_absolute_result
sensors_path_is_file "tests/extended_libraries.trg" sensors_path_is_file_result
sensors_path_is_directory "tests" sensors_path_is_directory_result
sensors_path_exists "tests/extended_libraries.trg" sensors_path_exists_result
sensors_path_size "tests/extended_libraries.trg" sensors_path_size_result
sensors_path_depth "tests/extended_libraries.trg" sensors_path_depth_result
sensors_path_with_extension "tests/extended_libraries.trg" ".txt" sensors_path_with_extension_result
sensors_path_join "tests" "extended_libraries.trg" sensors_path_join_result
sensors_path_relative "tests" "tests/extended_libraries.trg" sensors_path_relative_result
sensors_path_extension_is "tests/extended_libraries.trg" ".trg" sensors_path_extension_is_result
sensors_path_filename_no_ext "tests/extended_libraries.trg" sensors_path_filename_no_ext_result
sensors_path_is_within_project "tests/extended_libraries.trg" sensors_path_is_within_project_result
sensors_list_count "a,b,a" "," sensors_list_count_result
sensors_list_first "a,b,a" "," sensors_list_first_result
sensors_list_last "a,b,a" "," sensors_list_last_result
sensors_list_contains "a,b,a" "," "b" sensors_list_contains_result
sensors_list_index "a,b,a" "," "b" sensors_list_index_result
sensors_list_item "a,b,a" "," 2 sensors_list_item_result
sensors_list_reverse "a,b,a" "," sensors_list_reverse_result
sensors_list_sort "c,a,b" "," sensors_list_sort_result
sensors_list_unique "a,b,a" "," sensors_list_unique_result
sensors_list_join "a,b,a" "," sensors_list_join_result
sensors_list_split "a,b,a" "," sensors_list_split_result
sensors_list_append "a,b" "," "c" sensors_list_append_result
sensors_list_prepend "a,b" "," "c" sensors_list_prepend_result
sensors_list_remove "a,b,a" "," "b" sensors_list_remove_result
sensors_list_sum "1,2,3" "," sensors_list_sum_result
sensors_hex_encode "TRG" sensors_hex_encode_result
sensors_hex_decode "545247" sensors_hex_decode_result
sensors_url_encode "TRG code" sensors_url_encode_result
sensors_url_decode "TRG+code" sensors_url_decode_result
sensors_html_escape "<tag>" sensors_html_escape_result
sensors_html_unescape "&lt;tag&gt;" sensors_html_unescape_result
sensors_json_escape "TRG" sensors_json_escape_result
sensors_csv_escape "a,b" sensors_csv_escape_result
sensors_slugify "TRG Code Language" sensors_slugify_result
sensors_uri_valid "https://example.com" sensors_uri_valid_result

add (maps)
maps_text_empty "TRG" maps_text_empty_result
maps_text_is_number "42" maps_text_is_number_result
maps_text_is_integer "42" maps_text_is_integer_result
maps_text_is_alpha "TRG" maps_text_is_alpha_result
maps_text_is_alphanumeric "TRG42" maps_text_is_alphanumeric_result
maps_text_is_digits "42" maps_text_is_digits_result
maps_text_is_lowercase "trg" maps_text_is_lowercase_result
maps_text_is_uppercase "TRG" maps_text_is_uppercase_result
maps_text_has_whitespace "TRG code" maps_text_has_whitespace_result
maps_text_first "TRG" maps_text_first_result
maps_text_last "TRG" maps_text_last_result
maps_text_before "TRG-code" "-" maps_text_before_result
maps_text_after "TRG-code" "-" maps_text_after_result
maps_text_slice "TRG language" 0 3 maps_text_slice_result
maps_text_pad_left "7" 3 "0" maps_text_pad_left_result
maps_text_pad_right "7" 3 "0" maps_text_pad_right_result
maps_text_repeat "go" 2 " " maps_text_repeat_result
maps_text_count "banana" "a" maps_text_count_result
maps_text_remove "banana" "a" maps_text_remove_result
maps_text_replace_first "banana" "a" "o" maps_text_replace_first_result
maps_text_trim_left "  TRG" maps_text_trim_left_result
maps_text_trim_right "TRG  " maps_text_trim_right_result
maps_text_collapse_spaces "a  b" maps_text_collapse_spaces_result
maps_text_line_count "TRG" maps_text_line_count_result
maps_text_get_line "one\ntwo" 2 maps_text_get_line_result
maps_text_split_count "a,b,c" "," maps_text_split_count_result
maps_text_first_word "TRG code" maps_text_first_word_result
maps_text_last_word "TRG code" maps_text_last_word_result
maps_text_remove_prefix "TRG-code" "TRG-" maps_text_remove_prefix_result
maps_text_remove_suffix "TRG-code" "-code" maps_text_remove_suffix_result
maps_number_abs -4 maps_number_abs_result
maps_number_round 2.6 maps_number_round_result
maps_number_floor 2.9 maps_number_floor_result
maps_number_ceil 2.1 maps_number_ceil_result
maps_number_sqrt 9 maps_number_sqrt_result
maps_number_log 1 maps_number_log_result
maps_number_log10 10 maps_number_log10_result
maps_number_sin 0 maps_number_sin_result
maps_number_cos 0 maps_number_cos_result
maps_number_tan 0 maps_number_tan_result
maps_number_min 3 2 maps_number_min_result
maps_number_max 3 2 maps_number_max_result
maps_number_clamp 15 0 10 maps_number_clamp_result
maps_number_lerp 0 10 0.5 maps_number_lerp_result
maps_number_map 5 0 10 0 100 maps_number_map_result
maps_number_percent 25 100 maps_number_percent_result
maps_number_sign -5 maps_number_sign_result
maps_number_even 4 maps_number_even_result
maps_number_odd 3 maps_number_odd_result
maps_number_is_finite 3 maps_number_is_finite_result
maps_path_normalize "tests/extended_libraries.trg" maps_path_normalize_result
maps_path_stem "tests/extended_libraries.trg" maps_path_stem_result
maps_path_parent "tests/extended_libraries.trg" maps_path_parent_result
maps_path_is_absolute "tests/extended_libraries.trg" maps_path_is_absolute_result
maps_path_is_file "tests/extended_libraries.trg" maps_path_is_file_result
maps_path_is_directory "tests" maps_path_is_directory_result
maps_path_exists "tests/extended_libraries.trg" maps_path_exists_result
maps_path_size "tests/extended_libraries.trg" maps_path_size_result
maps_path_depth "tests/extended_libraries.trg" maps_path_depth_result
maps_path_with_extension "tests/extended_libraries.trg" ".txt" maps_path_with_extension_result
maps_path_join "tests" "extended_libraries.trg" maps_path_join_result
maps_path_relative "tests" "tests/extended_libraries.trg" maps_path_relative_result
maps_path_extension_is "tests/extended_libraries.trg" ".trg" maps_path_extension_is_result
maps_path_filename_no_ext "tests/extended_libraries.trg" maps_path_filename_no_ext_result
maps_path_is_within_project "tests/extended_libraries.trg" maps_path_is_within_project_result
maps_list_count "a,b,a" "," maps_list_count_result
maps_list_first "a,b,a" "," maps_list_first_result
maps_list_last "a,b,a" "," maps_list_last_result
maps_list_contains "a,b,a" "," "b" maps_list_contains_result
maps_list_index "a,b,a" "," "b" maps_list_index_result
maps_list_item "a,b,a" "," 2 maps_list_item_result
maps_list_reverse "a,b,a" "," maps_list_reverse_result
maps_list_sort "c,a,b" "," maps_list_sort_result
maps_list_unique "a,b,a" "," maps_list_unique_result
maps_list_join "a,b,a" "," maps_list_join_result
maps_list_split "a,b,a" "," maps_list_split_result
maps_list_append "a,b" "," "c" maps_list_append_result
maps_list_prepend "a,b" "," "c" maps_list_prepend_result
maps_list_remove "a,b,a" "," "b" maps_list_remove_result
maps_list_sum "1,2,3" "," maps_list_sum_result
maps_hex_encode "TRG" maps_hex_encode_result
maps_hex_decode "545247" maps_hex_decode_result
maps_url_encode "TRG code" maps_url_encode_result
maps_url_decode "TRG+code" maps_url_decode_result
maps_html_escape "<tag>" maps_html_escape_result
maps_html_unescape "&lt;tag&gt;" maps_html_unescape_result
maps_json_escape "TRG" maps_json_escape_result
maps_csv_escape "a,b" maps_csv_escape_result
maps_slugify "TRG Code Language" maps_slugify_result
maps_uri_valid "https://example.com" maps_uri_valid_result

add (pdf)
pdf_text_empty "TRG" pdf_text_empty_result
pdf_text_is_number "42" pdf_text_is_number_result
pdf_text_is_integer "42" pdf_text_is_integer_result
pdf_text_is_alpha "TRG" pdf_text_is_alpha_result
pdf_text_is_alphanumeric "TRG42" pdf_text_is_alphanumeric_result
pdf_text_is_digits "42" pdf_text_is_digits_result
pdf_text_is_lowercase "trg" pdf_text_is_lowercase_result
pdf_text_is_uppercase "TRG" pdf_text_is_uppercase_result
pdf_text_has_whitespace "TRG code" pdf_text_has_whitespace_result
pdf_text_first "TRG" pdf_text_first_result
pdf_text_last "TRG" pdf_text_last_result
pdf_text_before "TRG-code" "-" pdf_text_before_result
pdf_text_after "TRG-code" "-" pdf_text_after_result
pdf_text_slice "TRG language" 0 3 pdf_text_slice_result
pdf_text_pad_left "7" 3 "0" pdf_text_pad_left_result
pdf_text_pad_right "7" 3 "0" pdf_text_pad_right_result
pdf_text_repeat "go" 2 " " pdf_text_repeat_result
pdf_text_count "banana" "a" pdf_text_count_result
pdf_text_remove "banana" "a" pdf_text_remove_result
pdf_text_replace_first "banana" "a" "o" pdf_text_replace_first_result
pdf_text_trim_left "  TRG" pdf_text_trim_left_result
pdf_text_trim_right "TRG  " pdf_text_trim_right_result
pdf_text_collapse_spaces "a  b" pdf_text_collapse_spaces_result
pdf_text_line_count "TRG" pdf_text_line_count_result
pdf_text_get_line "one\ntwo" 2 pdf_text_get_line_result
pdf_text_split_count "a,b,c" "," pdf_text_split_count_result
pdf_text_first_word "TRG code" pdf_text_first_word_result
pdf_text_last_word "TRG code" pdf_text_last_word_result
pdf_text_remove_prefix "TRG-code" "TRG-" pdf_text_remove_prefix_result
pdf_text_remove_suffix "TRG-code" "-code" pdf_text_remove_suffix_result
pdf_number_abs -4 pdf_number_abs_result
pdf_number_round 2.6 pdf_number_round_result
pdf_number_floor 2.9 pdf_number_floor_result
pdf_number_ceil 2.1 pdf_number_ceil_result
pdf_number_sqrt 9 pdf_number_sqrt_result
pdf_number_log 1 pdf_number_log_result
pdf_number_log10 10 pdf_number_log10_result
pdf_number_sin 0 pdf_number_sin_result
pdf_number_cos 0 pdf_number_cos_result
pdf_number_tan 0 pdf_number_tan_result
pdf_number_min 3 2 pdf_number_min_result
pdf_number_max 3 2 pdf_number_max_result
pdf_number_clamp 15 0 10 pdf_number_clamp_result
pdf_number_lerp 0 10 0.5 pdf_number_lerp_result
pdf_number_map 5 0 10 0 100 pdf_number_map_result
pdf_number_percent 25 100 pdf_number_percent_result
pdf_number_sign -5 pdf_number_sign_result
pdf_number_even 4 pdf_number_even_result
pdf_number_odd 3 pdf_number_odd_result
pdf_number_is_finite 3 pdf_number_is_finite_result
pdf_path_normalize "tests/extended_libraries.trg" pdf_path_normalize_result
pdf_path_stem "tests/extended_libraries.trg" pdf_path_stem_result
pdf_path_parent "tests/extended_libraries.trg" pdf_path_parent_result
pdf_path_is_absolute "tests/extended_libraries.trg" pdf_path_is_absolute_result
pdf_path_is_file "tests/extended_libraries.trg" pdf_path_is_file_result
pdf_path_is_directory "tests" pdf_path_is_directory_result
pdf_path_exists "tests/extended_libraries.trg" pdf_path_exists_result
pdf_path_size "tests/extended_libraries.trg" pdf_path_size_result
pdf_path_depth "tests/extended_libraries.trg" pdf_path_depth_result
pdf_path_with_extension "tests/extended_libraries.trg" ".txt" pdf_path_with_extension_result
pdf_path_join "tests" "extended_libraries.trg" pdf_path_join_result
pdf_path_relative "tests" "tests/extended_libraries.trg" pdf_path_relative_result
pdf_path_extension_is "tests/extended_libraries.trg" ".trg" pdf_path_extension_is_result
pdf_path_filename_no_ext "tests/extended_libraries.trg" pdf_path_filename_no_ext_result
pdf_path_is_within_project "tests/extended_libraries.trg" pdf_path_is_within_project_result
pdf_list_count "a,b,a" "," pdf_list_count_result
pdf_list_first "a,b,a" "," pdf_list_first_result
pdf_list_last "a,b,a" "," pdf_list_last_result
pdf_list_contains "a,b,a" "," "b" pdf_list_contains_result
pdf_list_index "a,b,a" "," "b" pdf_list_index_result
pdf_list_item "a,b,a" "," 2 pdf_list_item_result
pdf_list_reverse "a,b,a" "," pdf_list_reverse_result
pdf_list_sort "c,a,b" "," pdf_list_sort_result
pdf_list_unique "a,b,a" "," pdf_list_unique_result
pdf_list_join "a,b,a" "," pdf_list_join_result
pdf_list_split "a,b,a" "," pdf_list_split_result
pdf_list_append "a,b" "," "c" pdf_list_append_result
pdf_list_prepend "a,b" "," "c" pdf_list_prepend_result
pdf_list_remove "a,b,a" "," "b" pdf_list_remove_result
pdf_list_sum "1,2,3" "," pdf_list_sum_result
pdf_hex_encode "TRG" pdf_hex_encode_result
pdf_hex_decode "545247" pdf_hex_decode_result
pdf_url_encode "TRG code" pdf_url_encode_result
pdf_url_decode "TRG+code" pdf_url_decode_result
pdf_html_escape "<tag>" pdf_html_escape_result
pdf_html_unescape "&lt;tag&gt;" pdf_html_unescape_result
pdf_json_escape "TRG" pdf_json_escape_result
pdf_csv_escape "a,b" pdf_csv_escape_result
pdf_slugify "TRG Code Language" pdf_slugify_result
pdf_uri_valid "https://example.com" pdf_uri_valid_result

add (email)
email_text_empty "TRG" email_text_empty_result
email_text_is_number "42" email_text_is_number_result
email_text_is_integer "42" email_text_is_integer_result
email_text_is_alpha "TRG" email_text_is_alpha_result
email_text_is_alphanumeric "TRG42" email_text_is_alphanumeric_result
email_text_is_digits "42" email_text_is_digits_result
email_text_is_lowercase "trg" email_text_is_lowercase_result
email_text_is_uppercase "TRG" email_text_is_uppercase_result
email_text_has_whitespace "TRG code" email_text_has_whitespace_result
email_text_first "TRG" email_text_first_result
email_text_last "TRG" email_text_last_result
email_text_before "TRG-code" "-" email_text_before_result
email_text_after "TRG-code" "-" email_text_after_result
email_text_slice "TRG language" 0 3 email_text_slice_result
email_text_pad_left "7" 3 "0" email_text_pad_left_result
email_text_pad_right "7" 3 "0" email_text_pad_right_result
email_text_repeat "go" 2 " " email_text_repeat_result
email_text_count "banana" "a" email_text_count_result
email_text_remove "banana" "a" email_text_remove_result
email_text_replace_first "banana" "a" "o" email_text_replace_first_result
email_text_trim_left "  TRG" email_text_trim_left_result
email_text_trim_right "TRG  " email_text_trim_right_result
email_text_collapse_spaces "a  b" email_text_collapse_spaces_result
email_text_line_count "TRG" email_text_line_count_result
email_text_get_line "one\ntwo" 2 email_text_get_line_result
email_text_split_count "a,b,c" "," email_text_split_count_result
email_text_first_word "TRG code" email_text_first_word_result
email_text_last_word "TRG code" email_text_last_word_result
email_text_remove_prefix "TRG-code" "TRG-" email_text_remove_prefix_result
email_text_remove_suffix "TRG-code" "-code" email_text_remove_suffix_result
email_number_abs -4 email_number_abs_result
email_number_round 2.6 email_number_round_result
email_number_floor 2.9 email_number_floor_result
email_number_ceil 2.1 email_number_ceil_result
email_number_sqrt 9 email_number_sqrt_result
email_number_log 1 email_number_log_result
email_number_log10 10 email_number_log10_result
email_number_sin 0 email_number_sin_result
email_number_cos 0 email_number_cos_result
email_number_tan 0 email_number_tan_result
email_number_min 3 2 email_number_min_result
email_number_max 3 2 email_number_max_result
email_number_clamp 15 0 10 email_number_clamp_result
email_number_lerp 0 10 0.5 email_number_lerp_result
email_number_map 5 0 10 0 100 email_number_map_result
email_number_percent 25 100 email_number_percent_result
email_number_sign -5 email_number_sign_result
email_number_even 4 email_number_even_result
email_number_odd 3 email_number_odd_result
email_number_is_finite 3 email_number_is_finite_result
email_path_normalize "tests/extended_libraries.trg" email_path_normalize_result
email_path_stem "tests/extended_libraries.trg" email_path_stem_result
email_path_parent "tests/extended_libraries.trg" email_path_parent_result
email_path_is_absolute "tests/extended_libraries.trg" email_path_is_absolute_result
email_path_is_file "tests/extended_libraries.trg" email_path_is_file_result
email_path_is_directory "tests" email_path_is_directory_result
email_path_exists "tests/extended_libraries.trg" email_path_exists_result
email_path_size "tests/extended_libraries.trg" email_path_size_result
email_path_depth "tests/extended_libraries.trg" email_path_depth_result
email_path_with_extension "tests/extended_libraries.trg" ".txt" email_path_with_extension_result
email_path_join "tests" "extended_libraries.trg" email_path_join_result
email_path_relative "tests" "tests/extended_libraries.trg" email_path_relative_result
email_path_extension_is "tests/extended_libraries.trg" ".trg" email_path_extension_is_result
email_path_filename_no_ext "tests/extended_libraries.trg" email_path_filename_no_ext_result
email_path_is_within_project "tests/extended_libraries.trg" email_path_is_within_project_result
email_list_count "a,b,a" "," email_list_count_result
email_list_first "a,b,a" "," email_list_first_result
email_list_last "a,b,a" "," email_list_last_result
email_list_contains "a,b,a" "," "b" email_list_contains_result
email_list_index "a,b,a" "," "b" email_list_index_result
email_list_item "a,b,a" "," 2 email_list_item_result
email_list_reverse "a,b,a" "," email_list_reverse_result
email_list_sort "c,a,b" "," email_list_sort_result
email_list_unique "a,b,a" "," email_list_unique_result
email_list_join "a,b,a" "," email_list_join_result
email_list_split "a,b,a" "," email_list_split_result
email_list_append "a,b" "," "c" email_list_append_result
email_list_prepend "a,b" "," "c" email_list_prepend_result
email_list_remove "a,b,a" "," "b" email_list_remove_result
email_list_sum "1,2,3" "," email_list_sum_result
email_hex_encode "TRG" email_hex_encode_result
email_hex_decode "545247" email_hex_decode_result
email_url_encode "TRG code" email_url_encode_result
email_url_decode "TRG+code" email_url_decode_result
email_html_escape "<tag>" email_html_escape_result
email_html_unescape "&lt;tag&gt;" email_html_unescape_result
email_json_escape "TRG" email_json_escape_result
email_csv_escape "a,b" email_csv_escape_result
email_slugify "TRG Code Language" email_slugify_result
email_uri_valid "https://example.com" email_uri_valid_result

add (websocket)
websocket_text_empty "TRG" websocket_text_empty_result
websocket_text_is_number "42" websocket_text_is_number_result
websocket_text_is_integer "42" websocket_text_is_integer_result
websocket_text_is_alpha "TRG" websocket_text_is_alpha_result
websocket_text_is_alphanumeric "TRG42" websocket_text_is_alphanumeric_result
websocket_text_is_digits "42" websocket_text_is_digits_result
websocket_text_is_lowercase "trg" websocket_text_is_lowercase_result
websocket_text_is_uppercase "TRG" websocket_text_is_uppercase_result
websocket_text_has_whitespace "TRG code" websocket_text_has_whitespace_result
websocket_text_first "TRG" websocket_text_first_result
websocket_text_last "TRG" websocket_text_last_result
websocket_text_before "TRG-code" "-" websocket_text_before_result
websocket_text_after "TRG-code" "-" websocket_text_after_result
websocket_text_slice "TRG language" 0 3 websocket_text_slice_result
websocket_text_pad_left "7" 3 "0" websocket_text_pad_left_result
websocket_text_pad_right "7" 3 "0" websocket_text_pad_right_result
websocket_text_repeat "go" 2 " " websocket_text_repeat_result
websocket_text_count "banana" "a" websocket_text_count_result
websocket_text_remove "banana" "a" websocket_text_remove_result
websocket_text_replace_first "banana" "a" "o" websocket_text_replace_first_result
websocket_text_trim_left "  TRG" websocket_text_trim_left_result
websocket_text_trim_right "TRG  " websocket_text_trim_right_result
websocket_text_collapse_spaces "a  b" websocket_text_collapse_spaces_result
websocket_text_line_count "TRG" websocket_text_line_count_result
websocket_text_get_line "one\ntwo" 2 websocket_text_get_line_result
websocket_text_split_count "a,b,c" "," websocket_text_split_count_result
websocket_text_first_word "TRG code" websocket_text_first_word_result
websocket_text_last_word "TRG code" websocket_text_last_word_result
websocket_text_remove_prefix "TRG-code" "TRG-" websocket_text_remove_prefix_result
websocket_text_remove_suffix "TRG-code" "-code" websocket_text_remove_suffix_result
websocket_number_abs -4 websocket_number_abs_result
websocket_number_round 2.6 websocket_number_round_result
websocket_number_floor 2.9 websocket_number_floor_result
websocket_number_ceil 2.1 websocket_number_ceil_result
websocket_number_sqrt 9 websocket_number_sqrt_result
websocket_number_log 1 websocket_number_log_result
websocket_number_log10 10 websocket_number_log10_result
websocket_number_sin 0 websocket_number_sin_result
websocket_number_cos 0 websocket_number_cos_result
websocket_number_tan 0 websocket_number_tan_result
websocket_number_min 3 2 websocket_number_min_result
websocket_number_max 3 2 websocket_number_max_result
websocket_number_clamp 15 0 10 websocket_number_clamp_result
websocket_number_lerp 0 10 0.5 websocket_number_lerp_result
websocket_number_map 5 0 10 0 100 websocket_number_map_result
websocket_number_percent 25 100 websocket_number_percent_result
websocket_number_sign -5 websocket_number_sign_result
websocket_number_even 4 websocket_number_even_result
websocket_number_odd 3 websocket_number_odd_result
websocket_number_is_finite 3 websocket_number_is_finite_result
websocket_path_normalize "tests/extended_libraries.trg" websocket_path_normalize_result
websocket_path_stem "tests/extended_libraries.trg" websocket_path_stem_result
websocket_path_parent "tests/extended_libraries.trg" websocket_path_parent_result
websocket_path_is_absolute "tests/extended_libraries.trg" websocket_path_is_absolute_result
websocket_path_is_file "tests/extended_libraries.trg" websocket_path_is_file_result
websocket_path_is_directory "tests" websocket_path_is_directory_result
websocket_path_exists "tests/extended_libraries.trg" websocket_path_exists_result
websocket_path_size "tests/extended_libraries.trg" websocket_path_size_result
websocket_path_depth "tests/extended_libraries.trg" websocket_path_depth_result
websocket_path_with_extension "tests/extended_libraries.trg" ".txt" websocket_path_with_extension_result
websocket_path_join "tests" "extended_libraries.trg" websocket_path_join_result
websocket_path_relative "tests" "tests/extended_libraries.trg" websocket_path_relative_result
websocket_path_extension_is "tests/extended_libraries.trg" ".trg" websocket_path_extension_is_result
websocket_path_filename_no_ext "tests/extended_libraries.trg" websocket_path_filename_no_ext_result
websocket_path_is_within_project "tests/extended_libraries.trg" websocket_path_is_within_project_result
websocket_list_count "a,b,a" "," websocket_list_count_result
websocket_list_first "a,b,a" "," websocket_list_first_result
websocket_list_last "a,b,a" "," websocket_list_last_result
websocket_list_contains "a,b,a" "," "b" websocket_list_contains_result
websocket_list_index "a,b,a" "," "b" websocket_list_index_result
websocket_list_item "a,b,a" "," 2 websocket_list_item_result
websocket_list_reverse "a,b,a" "," websocket_list_reverse_result
websocket_list_sort "c,a,b" "," websocket_list_sort_result
websocket_list_unique "a,b,a" "," websocket_list_unique_result
websocket_list_join "a,b,a" "," websocket_list_join_result
websocket_list_split "a,b,a" "," websocket_list_split_result
websocket_list_append "a,b" "," "c" websocket_list_append_result
websocket_list_prepend "a,b" "," "c" websocket_list_prepend_result
websocket_list_remove "a,b,a" "," "b" websocket_list_remove_result
websocket_list_sum "1,2,3" "," websocket_list_sum_result
websocket_hex_encode "TRG" websocket_hex_encode_result
websocket_hex_decode "545247" websocket_hex_decode_result
websocket_url_encode "TRG code" websocket_url_encode_result
websocket_url_decode "TRG+code" websocket_url_decode_result
websocket_html_escape "<tag>" websocket_html_escape_result
websocket_html_unescape "&lt;tag&gt;" websocket_html_unescape_result
websocket_json_escape "TRG" websocket_json_escape_result
websocket_csv_escape "a,b" websocket_csv_escape_result
websocket_slugify "TRG Code Language" websocket_slugify_result
websocket_uri_valid "https://example.com" websocket_uri_valid_result

add (server)
server_text_empty "TRG" server_text_empty_result
server_text_is_number "42" server_text_is_number_result
server_text_is_integer "42" server_text_is_integer_result
server_text_is_alpha "TRG" server_text_is_alpha_result
server_text_is_alphanumeric "TRG42" server_text_is_alphanumeric_result
server_text_is_digits "42" server_text_is_digits_result
server_text_is_lowercase "trg" server_text_is_lowercase_result
server_text_is_uppercase "TRG" server_text_is_uppercase_result
server_text_has_whitespace "TRG code" server_text_has_whitespace_result
server_text_first "TRG" server_text_first_result
server_text_last "TRG" server_text_last_result
server_text_before "TRG-code" "-" server_text_before_result
server_text_after "TRG-code" "-" server_text_after_result
server_text_slice "TRG language" 0 3 server_text_slice_result
server_text_pad_left "7" 3 "0" server_text_pad_left_result
server_text_pad_right "7" 3 "0" server_text_pad_right_result
server_text_repeat "go" 2 " " server_text_repeat_result
server_text_count "banana" "a" server_text_count_result
server_text_remove "banana" "a" server_text_remove_result
server_text_replace_first "banana" "a" "o" server_text_replace_first_result
server_text_trim_left "  TRG" server_text_trim_left_result
server_text_trim_right "TRG  " server_text_trim_right_result
server_text_collapse_spaces "a  b" server_text_collapse_spaces_result
server_text_line_count "TRG" server_text_line_count_result
server_text_get_line "one\ntwo" 2 server_text_get_line_result
server_text_split_count "a,b,c" "," server_text_split_count_result
server_text_first_word "TRG code" server_text_first_word_result
server_text_last_word "TRG code" server_text_last_word_result
server_text_remove_prefix "TRG-code" "TRG-" server_text_remove_prefix_result
server_text_remove_suffix "TRG-code" "-code" server_text_remove_suffix_result
server_number_abs -4 server_number_abs_result
server_number_round 2.6 server_number_round_result
server_number_floor 2.9 server_number_floor_result
server_number_ceil 2.1 server_number_ceil_result
server_number_sqrt 9 server_number_sqrt_result
server_number_log 1 server_number_log_result
server_number_log10 10 server_number_log10_result
server_number_sin 0 server_number_sin_result
server_number_cos 0 server_number_cos_result
server_number_tan 0 server_number_tan_result
server_number_min 3 2 server_number_min_result
server_number_max 3 2 server_number_max_result
server_number_clamp 15 0 10 server_number_clamp_result
server_number_lerp 0 10 0.5 server_number_lerp_result
server_number_map 5 0 10 0 100 server_number_map_result
server_number_percent 25 100 server_number_percent_result
server_number_sign -5 server_number_sign_result
server_number_even 4 server_number_even_result
server_number_odd 3 server_number_odd_result
server_number_is_finite 3 server_number_is_finite_result
server_path_normalize "tests/extended_libraries.trg" server_path_normalize_result
server_path_stem "tests/extended_libraries.trg" server_path_stem_result
server_path_parent "tests/extended_libraries.trg" server_path_parent_result
server_path_is_absolute "tests/extended_libraries.trg" server_path_is_absolute_result
server_path_is_file "tests/extended_libraries.trg" server_path_is_file_result
server_path_is_directory "tests" server_path_is_directory_result
server_path_exists "tests/extended_libraries.trg" server_path_exists_result
server_path_size "tests/extended_libraries.trg" server_path_size_result
server_path_depth "tests/extended_libraries.trg" server_path_depth_result
server_path_with_extension "tests/extended_libraries.trg" ".txt" server_path_with_extension_result
server_path_join "tests" "extended_libraries.trg" server_path_join_result
server_path_relative "tests" "tests/extended_libraries.trg" server_path_relative_result
server_path_extension_is "tests/extended_libraries.trg" ".trg" server_path_extension_is_result
server_path_filename_no_ext "tests/extended_libraries.trg" server_path_filename_no_ext_result
server_path_is_within_project "tests/extended_libraries.trg" server_path_is_within_project_result
server_list_count "a,b,a" "," server_list_count_result
server_list_first "a,b,a" "," server_list_first_result
server_list_last "a,b,a" "," server_list_last_result
server_list_contains "a,b,a" "," "b" server_list_contains_result
server_list_index "a,b,a" "," "b" server_list_index_result
server_list_item "a,b,a" "," 2 server_list_item_result
server_list_reverse "a,b,a" "," server_list_reverse_result
server_list_sort "c,a,b" "," server_list_sort_result
server_list_unique "a,b,a" "," server_list_unique_result
server_list_join "a,b,a" "," server_list_join_result
server_list_split "a,b,a" "," server_list_split_result
server_list_append "a,b" "," "c" server_list_append_result
server_list_prepend "a,b" "," "c" server_list_prepend_result
server_list_remove "a,b,a" "," "b" server_list_remove_result
server_list_sum "1,2,3" "," server_list_sum_result
server_hex_encode "TRG" server_hex_encode_result
server_hex_decode "545247" server_hex_decode_result
server_url_encode "TRG code" server_url_encode_result
server_url_decode "TRG+code" server_url_decode_result
server_html_escape "<tag>" server_html_escape_result
server_html_unescape "&lt;tag&gt;" server_html_unescape_result
server_json_escape "TRG" server_json_escape_result
server_csv_escape "a,b" server_csv_escape_result
server_slugify "TRG Code Language" server_slugify_result
server_uri_valid "https://example.com" server_uri_valid_result

add (image)
image_text_empty "TRG" image_text_empty_result
image_text_is_number "42" image_text_is_number_result
image_text_is_integer "42" image_text_is_integer_result
image_text_is_alpha "TRG" image_text_is_alpha_result
image_text_is_alphanumeric "TRG42" image_text_is_alphanumeric_result
image_text_is_digits "42" image_text_is_digits_result
image_text_is_lowercase "trg" image_text_is_lowercase_result
image_text_is_uppercase "TRG" image_text_is_uppercase_result
image_text_has_whitespace "TRG code" image_text_has_whitespace_result
image_text_first "TRG" image_text_first_result
image_text_last "TRG" image_text_last_result
image_text_before "TRG-code" "-" image_text_before_result
image_text_after "TRG-code" "-" image_text_after_result
image_text_slice "TRG language" 0 3 image_text_slice_result
image_text_pad_left "7" 3 "0" image_text_pad_left_result
image_text_pad_right "7" 3 "0" image_text_pad_right_result
image_text_repeat "go" 2 " " image_text_repeat_result
image_text_count "banana" "a" image_text_count_result
image_text_remove "banana" "a" image_text_remove_result
image_text_replace_first "banana" "a" "o" image_text_replace_first_result
image_text_trim_left "  TRG" image_text_trim_left_result
image_text_trim_right "TRG  " image_text_trim_right_result
image_text_collapse_spaces "a  b" image_text_collapse_spaces_result
image_text_line_count "TRG" image_text_line_count_result
image_text_get_line "one\ntwo" 2 image_text_get_line_result
image_text_split_count "a,b,c" "," image_text_split_count_result
image_text_first_word "TRG code" image_text_first_word_result
image_text_last_word "TRG code" image_text_last_word_result
image_text_remove_prefix "TRG-code" "TRG-" image_text_remove_prefix_result
image_text_remove_suffix "TRG-code" "-code" image_text_remove_suffix_result
image_number_abs -4 image_number_abs_result
image_number_round 2.6 image_number_round_result
image_number_floor 2.9 image_number_floor_result
image_number_ceil 2.1 image_number_ceil_result
image_number_sqrt 9 image_number_sqrt_result
image_number_log 1 image_number_log_result
image_number_log10 10 image_number_log10_result
image_number_sin 0 image_number_sin_result
image_number_cos 0 image_number_cos_result
image_number_tan 0 image_number_tan_result
image_number_min 3 2 image_number_min_result
image_number_max 3 2 image_number_max_result
image_number_clamp 15 0 10 image_number_clamp_result
image_number_lerp 0 10 0.5 image_number_lerp_result
image_number_map 5 0 10 0 100 image_number_map_result
image_number_percent 25 100 image_number_percent_result
image_number_sign -5 image_number_sign_result
image_number_even 4 image_number_even_result
image_number_odd 3 image_number_odd_result
image_number_is_finite 3 image_number_is_finite_result
image_path_normalize "tests/extended_libraries.trg" image_path_normalize_result
image_path_stem "tests/extended_libraries.trg" image_path_stem_result
image_path_parent "tests/extended_libraries.trg" image_path_parent_result
image_path_is_absolute "tests/extended_libraries.trg" image_path_is_absolute_result
image_path_is_file "tests/extended_libraries.trg" image_path_is_file_result
image_path_is_directory "tests" image_path_is_directory_result
image_path_exists "tests/extended_libraries.trg" image_path_exists_result
image_path_size "tests/extended_libraries.trg" image_path_size_result
image_path_depth "tests/extended_libraries.trg" image_path_depth_result
image_path_with_extension "tests/extended_libraries.trg" ".txt" image_path_with_extension_result
image_path_join "tests" "extended_libraries.trg" image_path_join_result
image_path_relative "tests" "tests/extended_libraries.trg" image_path_relative_result
image_path_extension_is "tests/extended_libraries.trg" ".trg" image_path_extension_is_result
image_path_filename_no_ext "tests/extended_libraries.trg" image_path_filename_no_ext_result
image_path_is_within_project "tests/extended_libraries.trg" image_path_is_within_project_result
image_list_count "a,b,a" "," image_list_count_result
image_list_first "a,b,a" "," image_list_first_result
image_list_last "a,b,a" "," image_list_last_result
image_list_contains "a,b,a" "," "b" image_list_contains_result
image_list_index "a,b,a" "," "b" image_list_index_result
image_list_item "a,b,a" "," 2 image_list_item_result
image_list_reverse "a,b,a" "," image_list_reverse_result
image_list_sort "c,a,b" "," image_list_sort_result
image_list_unique "a,b,a" "," image_list_unique_result
image_list_join "a,b,a" "," image_list_join_result
image_list_split "a,b,a" "," image_list_split_result
image_list_append "a,b" "," "c" image_list_append_result
image_list_prepend "a,b" "," "c" image_list_prepend_result
image_list_remove "a,b,a" "," "b" image_list_remove_result
image_list_sum "1,2,3" "," image_list_sum_result
image_hex_encode "TRG" image_hex_encode_result
image_hex_decode "545247" image_hex_decode_result
image_url_encode "TRG code" image_url_encode_result
image_url_decode "TRG+code" image_url_decode_result
image_html_escape "<tag>" image_html_escape_result
image_html_unescape "&lt;tag&gt;" image_html_unescape_result
image_json_escape "TRG" image_json_escape_result
image_csv_escape "a,b" image_csv_escape_result
image_slugify "TRG Code Language" image_slugify_result
image_uri_valid "https://example.com" image_uri_valid_result

add (spreadsheet)
spreadsheet_text_empty "TRG" spreadsheet_text_empty_result
spreadsheet_text_is_number "42" spreadsheet_text_is_number_result
spreadsheet_text_is_integer "42" spreadsheet_text_is_integer_result
spreadsheet_text_is_alpha "TRG" spreadsheet_text_is_alpha_result
spreadsheet_text_is_alphanumeric "TRG42" spreadsheet_text_is_alphanumeric_result
spreadsheet_text_is_digits "42" spreadsheet_text_is_digits_result
spreadsheet_text_is_lowercase "trg" spreadsheet_text_is_lowercase_result
spreadsheet_text_is_uppercase "TRG" spreadsheet_text_is_uppercase_result
spreadsheet_text_has_whitespace "TRG code" spreadsheet_text_has_whitespace_result
spreadsheet_text_first "TRG" spreadsheet_text_first_result
spreadsheet_text_last "TRG" spreadsheet_text_last_result
spreadsheet_text_before "TRG-code" "-" spreadsheet_text_before_result
spreadsheet_text_after "TRG-code" "-" spreadsheet_text_after_result
spreadsheet_text_slice "TRG language" 0 3 spreadsheet_text_slice_result
spreadsheet_text_pad_left "7" 3 "0" spreadsheet_text_pad_left_result
spreadsheet_text_pad_right "7" 3 "0" spreadsheet_text_pad_right_result
spreadsheet_text_repeat "go" 2 " " spreadsheet_text_repeat_result
spreadsheet_text_count "banana" "a" spreadsheet_text_count_result
spreadsheet_text_remove "banana" "a" spreadsheet_text_remove_result
spreadsheet_text_replace_first "banana" "a" "o" spreadsheet_text_replace_first_result
spreadsheet_text_trim_left "  TRG" spreadsheet_text_trim_left_result
spreadsheet_text_trim_right "TRG  " spreadsheet_text_trim_right_result
spreadsheet_text_collapse_spaces "a  b" spreadsheet_text_collapse_spaces_result
spreadsheet_text_line_count "TRG" spreadsheet_text_line_count_result
spreadsheet_text_get_line "one\ntwo" 2 spreadsheet_text_get_line_result
spreadsheet_text_split_count "a,b,c" "," spreadsheet_text_split_count_result
spreadsheet_text_first_word "TRG code" spreadsheet_text_first_word_result
spreadsheet_text_last_word "TRG code" spreadsheet_text_last_word_result
spreadsheet_text_remove_prefix "TRG-code" "TRG-" spreadsheet_text_remove_prefix_result
spreadsheet_text_remove_suffix "TRG-code" "-code" spreadsheet_text_remove_suffix_result
spreadsheet_number_abs -4 spreadsheet_number_abs_result
spreadsheet_number_round 2.6 spreadsheet_number_round_result
spreadsheet_number_floor 2.9 spreadsheet_number_floor_result
spreadsheet_number_ceil 2.1 spreadsheet_number_ceil_result
spreadsheet_number_sqrt 9 spreadsheet_number_sqrt_result
spreadsheet_number_log 1 spreadsheet_number_log_result
spreadsheet_number_log10 10 spreadsheet_number_log10_result
spreadsheet_number_sin 0 spreadsheet_number_sin_result
spreadsheet_number_cos 0 spreadsheet_number_cos_result
spreadsheet_number_tan 0 spreadsheet_number_tan_result
spreadsheet_number_min 3 2 spreadsheet_number_min_result
spreadsheet_number_max 3 2 spreadsheet_number_max_result
spreadsheet_number_clamp 15 0 10 spreadsheet_number_clamp_result
spreadsheet_number_lerp 0 10 0.5 spreadsheet_number_lerp_result
spreadsheet_number_map 5 0 10 0 100 spreadsheet_number_map_result
spreadsheet_number_percent 25 100 spreadsheet_number_percent_result
spreadsheet_number_sign -5 spreadsheet_number_sign_result
spreadsheet_number_even 4 spreadsheet_number_even_result
spreadsheet_number_odd 3 spreadsheet_number_odd_result
spreadsheet_number_is_finite 3 spreadsheet_number_is_finite_result
spreadsheet_path_normalize "tests/extended_libraries.trg" spreadsheet_path_normalize_result
spreadsheet_path_stem "tests/extended_libraries.trg" spreadsheet_path_stem_result
spreadsheet_path_parent "tests/extended_libraries.trg" spreadsheet_path_parent_result
spreadsheet_path_is_absolute "tests/extended_libraries.trg" spreadsheet_path_is_absolute_result
spreadsheet_path_is_file "tests/extended_libraries.trg" spreadsheet_path_is_file_result
spreadsheet_path_is_directory "tests" spreadsheet_path_is_directory_result
spreadsheet_path_exists "tests/extended_libraries.trg" spreadsheet_path_exists_result
spreadsheet_path_size "tests/extended_libraries.trg" spreadsheet_path_size_result
spreadsheet_path_depth "tests/extended_libraries.trg" spreadsheet_path_depth_result
spreadsheet_path_with_extension "tests/extended_libraries.trg" ".txt" spreadsheet_path_with_extension_result
spreadsheet_path_join "tests" "extended_libraries.trg" spreadsheet_path_join_result
spreadsheet_path_relative "tests" "tests/extended_libraries.trg" spreadsheet_path_relative_result
spreadsheet_path_extension_is "tests/extended_libraries.trg" ".trg" spreadsheet_path_extension_is_result
spreadsheet_path_filename_no_ext "tests/extended_libraries.trg" spreadsheet_path_filename_no_ext_result
spreadsheet_path_is_within_project "tests/extended_libraries.trg" spreadsheet_path_is_within_project_result
spreadsheet_list_count "a,b,a" "," spreadsheet_list_count_result
spreadsheet_list_first "a,b,a" "," spreadsheet_list_first_result
spreadsheet_list_last "a,b,a" "," spreadsheet_list_last_result
spreadsheet_list_contains "a,b,a" "," "b" spreadsheet_list_contains_result
spreadsheet_list_index "a,b,a" "," "b" spreadsheet_list_index_result
spreadsheet_list_item "a,b,a" "," 2 spreadsheet_list_item_result
spreadsheet_list_reverse "a,b,a" "," spreadsheet_list_reverse_result
spreadsheet_list_sort "c,a,b" "," spreadsheet_list_sort_result
spreadsheet_list_unique "a,b,a" "," spreadsheet_list_unique_result
spreadsheet_list_join "a,b,a" "," spreadsheet_list_join_result
spreadsheet_list_split "a,b,a" "," spreadsheet_list_split_result
spreadsheet_list_append "a,b" "," "c" spreadsheet_list_append_result
spreadsheet_list_prepend "a,b" "," "c" spreadsheet_list_prepend_result
spreadsheet_list_remove "a,b,a" "," "b" spreadsheet_list_remove_result
spreadsheet_list_sum "1,2,3" "," spreadsheet_list_sum_result
spreadsheet_hex_encode "TRG" spreadsheet_hex_encode_result
spreadsheet_hex_decode "545247" spreadsheet_hex_decode_result
spreadsheet_url_encode "TRG code" spreadsheet_url_encode_result
spreadsheet_url_decode "TRG+code" spreadsheet_url_decode_result
spreadsheet_html_escape "<tag>" spreadsheet_html_escape_result
spreadsheet_html_unescape "&lt;tag&gt;" spreadsheet_html_unescape_result
spreadsheet_json_escape "TRG" spreadsheet_json_escape_result
spreadsheet_csv_escape "a,b" spreadsheet_csv_escape_result
spreadsheet_slugify "TRG Code Language" spreadsheet_slugify_result
spreadsheet_uri_valid "https://example.com" spreadsheet_uri_valid_result

add (markdown)
markdown_text_empty "TRG" markdown_text_empty_result
markdown_text_is_number "42" markdown_text_is_number_result
markdown_text_is_integer "42" markdown_text_is_integer_result
markdown_text_is_alpha "TRG" markdown_text_is_alpha_result
markdown_text_is_alphanumeric "TRG42" markdown_text_is_alphanumeric_result
markdown_text_is_digits "42" markdown_text_is_digits_result
markdown_text_is_lowercase "trg" markdown_text_is_lowercase_result
markdown_text_is_uppercase "TRG" markdown_text_is_uppercase_result
markdown_text_has_whitespace "TRG code" markdown_text_has_whitespace_result
markdown_text_first "TRG" markdown_text_first_result
markdown_text_last "TRG" markdown_text_last_result
markdown_text_before "TRG-code" "-" markdown_text_before_result
markdown_text_after "TRG-code" "-" markdown_text_after_result
markdown_text_slice "TRG language" 0 3 markdown_text_slice_result
markdown_text_pad_left "7" 3 "0" markdown_text_pad_left_result
markdown_text_pad_right "7" 3 "0" markdown_text_pad_right_result
markdown_text_repeat "go" 2 " " markdown_text_repeat_result
markdown_text_count "banana" "a" markdown_text_count_result
markdown_text_remove "banana" "a" markdown_text_remove_result
markdown_text_replace_first "banana" "a" "o" markdown_text_replace_first_result
markdown_text_trim_left "  TRG" markdown_text_trim_left_result
markdown_text_trim_right "TRG  " markdown_text_trim_right_result
markdown_text_collapse_spaces "a  b" markdown_text_collapse_spaces_result
markdown_text_line_count "TRG" markdown_text_line_count_result
markdown_text_get_line "one\ntwo" 2 markdown_text_get_line_result
markdown_text_split_count "a,b,c" "," markdown_text_split_count_result
markdown_text_first_word "TRG code" markdown_text_first_word_result
markdown_text_last_word "TRG code" markdown_text_last_word_result
markdown_text_remove_prefix "TRG-code" "TRG-" markdown_text_remove_prefix_result
markdown_text_remove_suffix "TRG-code" "-code" markdown_text_remove_suffix_result
markdown_number_abs -4 markdown_number_abs_result
markdown_number_round 2.6 markdown_number_round_result
markdown_number_floor 2.9 markdown_number_floor_result
markdown_number_ceil 2.1 markdown_number_ceil_result
markdown_number_sqrt 9 markdown_number_sqrt_result
markdown_number_log 1 markdown_number_log_result
markdown_number_log10 10 markdown_number_log10_result
markdown_number_sin 0 markdown_number_sin_result
markdown_number_cos 0 markdown_number_cos_result
markdown_number_tan 0 markdown_number_tan_result
markdown_number_min 3 2 markdown_number_min_result
markdown_number_max 3 2 markdown_number_max_result
markdown_number_clamp 15 0 10 markdown_number_clamp_result
markdown_number_lerp 0 10 0.5 markdown_number_lerp_result
markdown_number_map 5 0 10 0 100 markdown_number_map_result
markdown_number_percent 25 100 markdown_number_percent_result
markdown_number_sign -5 markdown_number_sign_result
markdown_number_even 4 markdown_number_even_result
markdown_number_odd 3 markdown_number_odd_result
markdown_number_is_finite 3 markdown_number_is_finite_result
markdown_path_normalize "tests/extended_libraries.trg" markdown_path_normalize_result
markdown_path_stem "tests/extended_libraries.trg" markdown_path_stem_result
markdown_path_parent "tests/extended_libraries.trg" markdown_path_parent_result
markdown_path_is_absolute "tests/extended_libraries.trg" markdown_path_is_absolute_result
markdown_path_is_file "tests/extended_libraries.trg" markdown_path_is_file_result
markdown_path_is_directory "tests" markdown_path_is_directory_result
markdown_path_exists "tests/extended_libraries.trg" markdown_path_exists_result
markdown_path_size "tests/extended_libraries.trg" markdown_path_size_result
markdown_path_depth "tests/extended_libraries.trg" markdown_path_depth_result
markdown_path_with_extension "tests/extended_libraries.trg" ".txt" markdown_path_with_extension_result
markdown_path_join "tests" "extended_libraries.trg" markdown_path_join_result
markdown_path_relative "tests" "tests/extended_libraries.trg" markdown_path_relative_result
markdown_path_extension_is "tests/extended_libraries.trg" ".trg" markdown_path_extension_is_result
markdown_path_filename_no_ext "tests/extended_libraries.trg" markdown_path_filename_no_ext_result
markdown_path_is_within_project "tests/extended_libraries.trg" markdown_path_is_within_project_result
markdown_list_count "a,b,a" "," markdown_list_count_result
markdown_list_first "a,b,a" "," markdown_list_first_result
markdown_list_last "a,b,a" "," markdown_list_last_result
markdown_list_contains "a,b,a" "," "b" markdown_list_contains_result
markdown_list_index "a,b,a" "," "b" markdown_list_index_result
markdown_list_item "a,b,a" "," 2 markdown_list_item_result
markdown_list_reverse "a,b,a" "," markdown_list_reverse_result
markdown_list_sort "c,a,b" "," markdown_list_sort_result
markdown_list_unique "a,b,a" "," markdown_list_unique_result
markdown_list_join "a,b,a" "," markdown_list_join_result
markdown_list_split "a,b,a" "," markdown_list_split_result
markdown_list_append "a,b" "," "c" markdown_list_append_result
markdown_list_prepend "a,b" "," "c" markdown_list_prepend_result
markdown_list_remove "a,b,a" "," "b" markdown_list_remove_result
markdown_list_sum "1,2,3" "," markdown_list_sum_result
markdown_hex_encode "TRG" markdown_hex_encode_result
markdown_hex_decode "545247" markdown_hex_decode_result
markdown_url_encode "TRG code" markdown_url_encode_result
markdown_url_decode "TRG+code" markdown_url_decode_result
markdown_html_escape "<tag>" markdown_html_escape_result
markdown_html_unescape "&lt;tag&gt;" markdown_html_unescape_result
markdown_json_escape "TRG" markdown_json_escape_result
markdown_csv_escape "a,b" markdown_csv_escape_result
markdown_slugify "TRG Code Language" markdown_slugify_result
markdown_uri_valid "https://example.com" markdown_uri_valid_result

add (fonts)
fonts_text_empty "TRG" fonts_text_empty_result
fonts_text_is_number "42" fonts_text_is_number_result
fonts_text_is_integer "42" fonts_text_is_integer_result
fonts_text_is_alpha "TRG" fonts_text_is_alpha_result
fonts_text_is_alphanumeric "TRG42" fonts_text_is_alphanumeric_result
fonts_text_is_digits "42" fonts_text_is_digits_result
fonts_text_is_lowercase "trg" fonts_text_is_lowercase_result
fonts_text_is_uppercase "TRG" fonts_text_is_uppercase_result
fonts_text_has_whitespace "TRG code" fonts_text_has_whitespace_result
fonts_text_first "TRG" fonts_text_first_result
fonts_text_last "TRG" fonts_text_last_result
fonts_text_before "TRG-code" "-" fonts_text_before_result
fonts_text_after "TRG-code" "-" fonts_text_after_result
fonts_text_slice "TRG language" 0 3 fonts_text_slice_result
fonts_text_pad_left "7" 3 "0" fonts_text_pad_left_result
fonts_text_pad_right "7" 3 "0" fonts_text_pad_right_result
fonts_text_repeat "go" 2 " " fonts_text_repeat_result
fonts_text_count "banana" "a" fonts_text_count_result
fonts_text_remove "banana" "a" fonts_text_remove_result
fonts_text_replace_first "banana" "a" "o" fonts_text_replace_first_result
fonts_text_trim_left "  TRG" fonts_text_trim_left_result
fonts_text_trim_right "TRG  " fonts_text_trim_right_result
fonts_text_collapse_spaces "a  b" fonts_text_collapse_spaces_result
fonts_text_line_count "TRG" fonts_text_line_count_result
fonts_text_get_line "one\ntwo" 2 fonts_text_get_line_result
fonts_text_split_count "a,b,c" "," fonts_text_split_count_result
fonts_text_first_word "TRG code" fonts_text_first_word_result
fonts_text_last_word "TRG code" fonts_text_last_word_result
fonts_text_remove_prefix "TRG-code" "TRG-" fonts_text_remove_prefix_result
fonts_text_remove_suffix "TRG-code" "-code" fonts_text_remove_suffix_result
fonts_number_abs -4 fonts_number_abs_result
fonts_number_round 2.6 fonts_number_round_result
fonts_number_floor 2.9 fonts_number_floor_result
fonts_number_ceil 2.1 fonts_number_ceil_result
fonts_number_sqrt 9 fonts_number_sqrt_result
fonts_number_log 1 fonts_number_log_result
fonts_number_log10 10 fonts_number_log10_result
fonts_number_sin 0 fonts_number_sin_result
fonts_number_cos 0 fonts_number_cos_result
fonts_number_tan 0 fonts_number_tan_result
fonts_number_min 3 2 fonts_number_min_result
fonts_number_max 3 2 fonts_number_max_result
fonts_number_clamp 15 0 10 fonts_number_clamp_result
fonts_number_lerp 0 10 0.5 fonts_number_lerp_result
fonts_number_map 5 0 10 0 100 fonts_number_map_result
fonts_number_percent 25 100 fonts_number_percent_result
fonts_number_sign -5 fonts_number_sign_result
fonts_number_even 4 fonts_number_even_result
fonts_number_odd 3 fonts_number_odd_result
fonts_number_is_finite 3 fonts_number_is_finite_result
fonts_path_normalize "tests/extended_libraries.trg" fonts_path_normalize_result
fonts_path_stem "tests/extended_libraries.trg" fonts_path_stem_result
fonts_path_parent "tests/extended_libraries.trg" fonts_path_parent_result
fonts_path_is_absolute "tests/extended_libraries.trg" fonts_path_is_absolute_result
fonts_path_is_file "tests/extended_libraries.trg" fonts_path_is_file_result
fonts_path_is_directory "tests" fonts_path_is_directory_result
fonts_path_exists "tests/extended_libraries.trg" fonts_path_exists_result
fonts_path_size "tests/extended_libraries.trg" fonts_path_size_result
fonts_path_depth "tests/extended_libraries.trg" fonts_path_depth_result
fonts_path_with_extension "tests/extended_libraries.trg" ".txt" fonts_path_with_extension_result
fonts_path_join "tests" "extended_libraries.trg" fonts_path_join_result
fonts_path_relative "tests" "tests/extended_libraries.trg" fonts_path_relative_result
fonts_path_extension_is "tests/extended_libraries.trg" ".trg" fonts_path_extension_is_result
fonts_path_filename_no_ext "tests/extended_libraries.trg" fonts_path_filename_no_ext_result
fonts_path_is_within_project "tests/extended_libraries.trg" fonts_path_is_within_project_result
fonts_list_count "a,b,a" "," fonts_list_count_result
fonts_list_first "a,b,a" "," fonts_list_first_result
fonts_list_last "a,b,a" "," fonts_list_last_result
fonts_list_contains "a,b,a" "," "b" fonts_list_contains_result
fonts_list_index "a,b,a" "," "b" fonts_list_index_result
fonts_list_item "a,b,a" "," 2 fonts_list_item_result
fonts_list_reverse "a,b,a" "," fonts_list_reverse_result
fonts_list_sort "c,a,b" "," fonts_list_sort_result
fonts_list_unique "a,b,a" "," fonts_list_unique_result
fonts_list_join "a,b,a" "," fonts_list_join_result
fonts_list_split "a,b,a" "," fonts_list_split_result
fonts_list_append "a,b" "," "c" fonts_list_append_result
fonts_list_prepend "a,b" "," "c" fonts_list_prepend_result
fonts_list_remove "a,b,a" "," "b" fonts_list_remove_result
fonts_list_sum "1,2,3" "," fonts_list_sum_result
fonts_hex_encode "TRG" fonts_hex_encode_result
fonts_hex_decode "545247" fonts_hex_decode_result
fonts_url_encode "TRG code" fonts_url_encode_result
fonts_url_decode "TRG+code" fonts_url_decode_result
fonts_html_escape "<tag>" fonts_html_escape_result
fonts_html_unescape "&lt;tag&gt;" fonts_html_unescape_result
fonts_json_escape "TRG" fonts_json_escape_result
fonts_csv_escape "a,b" fonts_csv_escape_result
fonts_slugify "TRG Code Language" fonts_slugify_result
fonts_uri_valid "https://example.com" fonts_uri_valid_result

add (clipboard)
clipboard_text_empty "TRG" clipboard_text_empty_result
clipboard_text_is_number "42" clipboard_text_is_number_result
clipboard_text_is_integer "42" clipboard_text_is_integer_result
clipboard_text_is_alpha "TRG" clipboard_text_is_alpha_result
clipboard_text_is_alphanumeric "TRG42" clipboard_text_is_alphanumeric_result
clipboard_text_is_digits "42" clipboard_text_is_digits_result
clipboard_text_is_lowercase "trg" clipboard_text_is_lowercase_result
clipboard_text_is_uppercase "TRG" clipboard_text_is_uppercase_result
clipboard_text_has_whitespace "TRG code" clipboard_text_has_whitespace_result
clipboard_text_first "TRG" clipboard_text_first_result
clipboard_text_last "TRG" clipboard_text_last_result
clipboard_text_before "TRG-code" "-" clipboard_text_before_result
clipboard_text_after "TRG-code" "-" clipboard_text_after_result
clipboard_text_slice "TRG language" 0 3 clipboard_text_slice_result
clipboard_text_pad_left "7" 3 "0" clipboard_text_pad_left_result
clipboard_text_pad_right "7" 3 "0" clipboard_text_pad_right_result
clipboard_text_repeat "go" 2 " " clipboard_text_repeat_result
clipboard_text_count "banana" "a" clipboard_text_count_result
clipboard_text_remove "banana" "a" clipboard_text_remove_result
clipboard_text_replace_first "banana" "a" "o" clipboard_text_replace_first_result
clipboard_text_trim_left "  TRG" clipboard_text_trim_left_result
clipboard_text_trim_right "TRG  " clipboard_text_trim_right_result
clipboard_text_collapse_spaces "a  b" clipboard_text_collapse_spaces_result
clipboard_text_line_count "TRG" clipboard_text_line_count_result
clipboard_text_get_line "one\ntwo" 2 clipboard_text_get_line_result
clipboard_text_split_count "a,b,c" "," clipboard_text_split_count_result
clipboard_text_first_word "TRG code" clipboard_text_first_word_result
clipboard_text_last_word "TRG code" clipboard_text_last_word_result
clipboard_text_remove_prefix "TRG-code" "TRG-" clipboard_text_remove_prefix_result
clipboard_text_remove_suffix "TRG-code" "-code" clipboard_text_remove_suffix_result
clipboard_number_abs -4 clipboard_number_abs_result
clipboard_number_round 2.6 clipboard_number_round_result
clipboard_number_floor 2.9 clipboard_number_floor_result
clipboard_number_ceil 2.1 clipboard_number_ceil_result
clipboard_number_sqrt 9 clipboard_number_sqrt_result
clipboard_number_log 1 clipboard_number_log_result
clipboard_number_log10 10 clipboard_number_log10_result
clipboard_number_sin 0 clipboard_number_sin_result
clipboard_number_cos 0 clipboard_number_cos_result
clipboard_number_tan 0 clipboard_number_tan_result
clipboard_number_min 3 2 clipboard_number_min_result
clipboard_number_max 3 2 clipboard_number_max_result
clipboard_number_clamp 15 0 10 clipboard_number_clamp_result
clipboard_number_lerp 0 10 0.5 clipboard_number_lerp_result
clipboard_number_map 5 0 10 0 100 clipboard_number_map_result
clipboard_number_percent 25 100 clipboard_number_percent_result
clipboard_number_sign -5 clipboard_number_sign_result
clipboard_number_even 4 clipboard_number_even_result
clipboard_number_odd 3 clipboard_number_odd_result
clipboard_number_is_finite 3 clipboard_number_is_finite_result
clipboard_path_normalize "tests/extended_libraries.trg" clipboard_path_normalize_result
clipboard_path_stem "tests/extended_libraries.trg" clipboard_path_stem_result
clipboard_path_parent "tests/extended_libraries.trg" clipboard_path_parent_result
clipboard_path_is_absolute "tests/extended_libraries.trg" clipboard_path_is_absolute_result
clipboard_path_is_file "tests/extended_libraries.trg" clipboard_path_is_file_result
clipboard_path_is_directory "tests" clipboard_path_is_directory_result
clipboard_path_exists "tests/extended_libraries.trg" clipboard_path_exists_result
clipboard_path_size "tests/extended_libraries.trg" clipboard_path_size_result
clipboard_path_depth "tests/extended_libraries.trg" clipboard_path_depth_result
clipboard_path_with_extension "tests/extended_libraries.trg" ".txt" clipboard_path_with_extension_result
clipboard_path_join "tests" "extended_libraries.trg" clipboard_path_join_result
clipboard_path_relative "tests" "tests/extended_libraries.trg" clipboard_path_relative_result
clipboard_path_extension_is "tests/extended_libraries.trg" ".trg" clipboard_path_extension_is_result
clipboard_path_filename_no_ext "tests/extended_libraries.trg" clipboard_path_filename_no_ext_result
clipboard_path_is_within_project "tests/extended_libraries.trg" clipboard_path_is_within_project_result
clipboard_list_count "a,b,a" "," clipboard_list_count_result
clipboard_list_first "a,b,a" "," clipboard_list_first_result
clipboard_list_last "a,b,a" "," clipboard_list_last_result
clipboard_list_contains "a,b,a" "," "b" clipboard_list_contains_result
clipboard_list_index "a,b,a" "," "b" clipboard_list_index_result
clipboard_list_item "a,b,a" "," 2 clipboard_list_item_result
clipboard_list_reverse "a,b,a" "," clipboard_list_reverse_result
clipboard_list_sort "c,a,b" "," clipboard_list_sort_result
clipboard_list_unique "a,b,a" "," clipboard_list_unique_result
clipboard_list_join "a,b,a" "," clipboard_list_join_result
clipboard_list_split "a,b,a" "," clipboard_list_split_result
clipboard_list_append "a,b" "," "c" clipboard_list_append_result
clipboard_list_prepend "a,b" "," "c" clipboard_list_prepend_result
clipboard_list_remove "a,b,a" "," "b" clipboard_list_remove_result
clipboard_list_sum "1,2,3" "," clipboard_list_sum_result
clipboard_hex_encode "TRG" clipboard_hex_encode_result
clipboard_hex_decode "545247" clipboard_hex_decode_result
clipboard_url_encode "TRG code" clipboard_url_encode_result
clipboard_url_decode "TRG+code" clipboard_url_decode_result
clipboard_html_escape "<tag>" clipboard_html_escape_result
clipboard_html_unescape "&lt;tag&gt;" clipboard_html_unescape_result
clipboard_json_escape "TRG" clipboard_json_escape_result
clipboard_csv_escape "a,b" clipboard_csv_escape_result
clipboard_slugify "TRG Code Language" clipboard_slugify_result
clipboard_uri_valid "https://example.com" clipboard_uri_valid_result

add (notifications)
notifications_text_empty "TRG" notifications_text_empty_result
notifications_text_is_number "42" notifications_text_is_number_result
notifications_text_is_integer "42" notifications_text_is_integer_result
notifications_text_is_alpha "TRG" notifications_text_is_alpha_result
notifications_text_is_alphanumeric "TRG42" notifications_text_is_alphanumeric_result
notifications_text_is_digits "42" notifications_text_is_digits_result
notifications_text_is_lowercase "trg" notifications_text_is_lowercase_result
notifications_text_is_uppercase "TRG" notifications_text_is_uppercase_result
notifications_text_has_whitespace "TRG code" notifications_text_has_whitespace_result
notifications_text_first "TRG" notifications_text_first_result
notifications_text_last "TRG" notifications_text_last_result
notifications_text_before "TRG-code" "-" notifications_text_before_result
notifications_text_after "TRG-code" "-" notifications_text_after_result
notifications_text_slice "TRG language" 0 3 notifications_text_slice_result
notifications_text_pad_left "7" 3 "0" notifications_text_pad_left_result
notifications_text_pad_right "7" 3 "0" notifications_text_pad_right_result
notifications_text_repeat "go" 2 " " notifications_text_repeat_result
notifications_text_count "banana" "a" notifications_text_count_result
notifications_text_remove "banana" "a" notifications_text_remove_result
notifications_text_replace_first "banana" "a" "o" notifications_text_replace_first_result
notifications_text_trim_left "  TRG" notifications_text_trim_left_result
notifications_text_trim_right "TRG  " notifications_text_trim_right_result
notifications_text_collapse_spaces "a  b" notifications_text_collapse_spaces_result
notifications_text_line_count "TRG" notifications_text_line_count_result
notifications_text_get_line "one\ntwo" 2 notifications_text_get_line_result
notifications_text_split_count "a,b,c" "," notifications_text_split_count_result
notifications_text_first_word "TRG code" notifications_text_first_word_result
notifications_text_last_word "TRG code" notifications_text_last_word_result
notifications_text_remove_prefix "TRG-code" "TRG-" notifications_text_remove_prefix_result
notifications_text_remove_suffix "TRG-code" "-code" notifications_text_remove_suffix_result
notifications_number_abs -4 notifications_number_abs_result
notifications_number_round 2.6 notifications_number_round_result
notifications_number_floor 2.9 notifications_number_floor_result
notifications_number_ceil 2.1 notifications_number_ceil_result
notifications_number_sqrt 9 notifications_number_sqrt_result
notifications_number_log 1 notifications_number_log_result
notifications_number_log10 10 notifications_number_log10_result
notifications_number_sin 0 notifications_number_sin_result
notifications_number_cos 0 notifications_number_cos_result
notifications_number_tan 0 notifications_number_tan_result
notifications_number_min 3 2 notifications_number_min_result
notifications_number_max 3 2 notifications_number_max_result
notifications_number_clamp 15 0 10 notifications_number_clamp_result
notifications_number_lerp 0 10 0.5 notifications_number_lerp_result
notifications_number_map 5 0 10 0 100 notifications_number_map_result
notifications_number_percent 25 100 notifications_number_percent_result
notifications_number_sign -5 notifications_number_sign_result
notifications_number_even 4 notifications_number_even_result
notifications_number_odd 3 notifications_number_odd_result
notifications_number_is_finite 3 notifications_number_is_finite_result
notifications_path_normalize "tests/extended_libraries.trg" notifications_path_normalize_result
notifications_path_stem "tests/extended_libraries.trg" notifications_path_stem_result
notifications_path_parent "tests/extended_libraries.trg" notifications_path_parent_result
notifications_path_is_absolute "tests/extended_libraries.trg" notifications_path_is_absolute_result
notifications_path_is_file "tests/extended_libraries.trg" notifications_path_is_file_result
notifications_path_is_directory "tests" notifications_path_is_directory_result
notifications_path_exists "tests/extended_libraries.trg" notifications_path_exists_result
notifications_path_size "tests/extended_libraries.trg" notifications_path_size_result
notifications_path_depth "tests/extended_libraries.trg" notifications_path_depth_result
notifications_path_with_extension "tests/extended_libraries.trg" ".txt" notifications_path_with_extension_result
notifications_path_join "tests" "extended_libraries.trg" notifications_path_join_result
notifications_path_relative "tests" "tests/extended_libraries.trg" notifications_path_relative_result
notifications_path_extension_is "tests/extended_libraries.trg" ".trg" notifications_path_extension_is_result
notifications_path_filename_no_ext "tests/extended_libraries.trg" notifications_path_filename_no_ext_result
notifications_path_is_within_project "tests/extended_libraries.trg" notifications_path_is_within_project_result
notifications_list_count "a,b,a" "," notifications_list_count_result
notifications_list_first "a,b,a" "," notifications_list_first_result
notifications_list_last "a,b,a" "," notifications_list_last_result
notifications_list_contains "a,b,a" "," "b" notifications_list_contains_result
notifications_list_index "a,b,a" "," "b" notifications_list_index_result
notifications_list_item "a,b,a" "," 2 notifications_list_item_result
notifications_list_reverse "a,b,a" "," notifications_list_reverse_result
notifications_list_sort "c,a,b" "," notifications_list_sort_result
notifications_list_unique "a,b,a" "," notifications_list_unique_result
notifications_list_join "a,b,a" "," notifications_list_join_result
notifications_list_split "a,b,a" "," notifications_list_split_result
notifications_list_append "a,b" "," "c" notifications_list_append_result
notifications_list_prepend "a,b" "," "c" notifications_list_prepend_result
notifications_list_remove "a,b,a" "," "b" notifications_list_remove_result
notifications_list_sum "1,2,3" "," notifications_list_sum_result
notifications_hex_encode "TRG" notifications_hex_encode_result
notifications_hex_decode "545247" notifications_hex_decode_result
notifications_url_encode "TRG code" notifications_url_encode_result
notifications_url_decode "TRG+code" notifications_url_decode_result
notifications_html_escape "<tag>" notifications_html_escape_result
notifications_html_unescape "&lt;tag&gt;" notifications_html_unescape_result
notifications_json_escape "TRG" notifications_json_escape_result
notifications_csv_escape "a,b" notifications_csv_escape_result
notifications_slugify "TRG Code Language" notifications_slugify_result
notifications_uri_valid "https://example.com" notifications_uri_valid_result

add (archive)
archive_text_empty "TRG" archive_text_empty_result
archive_text_is_number "42" archive_text_is_number_result
archive_text_is_integer "42" archive_text_is_integer_result
archive_text_is_alpha "TRG" archive_text_is_alpha_result
archive_text_is_alphanumeric "TRG42" archive_text_is_alphanumeric_result
archive_text_is_digits "42" archive_text_is_digits_result
archive_text_is_lowercase "trg" archive_text_is_lowercase_result
archive_text_is_uppercase "TRG" archive_text_is_uppercase_result
archive_text_has_whitespace "TRG code" archive_text_has_whitespace_result
archive_text_first "TRG" archive_text_first_result
archive_text_last "TRG" archive_text_last_result
archive_text_before "TRG-code" "-" archive_text_before_result
archive_text_after "TRG-code" "-" archive_text_after_result
archive_text_slice "TRG language" 0 3 archive_text_slice_result
archive_text_pad_left "7" 3 "0" archive_text_pad_left_result
archive_text_pad_right "7" 3 "0" archive_text_pad_right_result
archive_text_repeat "go" 2 " " archive_text_repeat_result
archive_text_count "banana" "a" archive_text_count_result
archive_text_remove "banana" "a" archive_text_remove_result
archive_text_replace_first "banana" "a" "o" archive_text_replace_first_result
archive_text_trim_left "  TRG" archive_text_trim_left_result
archive_text_trim_right "TRG  " archive_text_trim_right_result
archive_text_collapse_spaces "a  b" archive_text_collapse_spaces_result
archive_text_line_count "TRG" archive_text_line_count_result
archive_text_get_line "one\ntwo" 2 archive_text_get_line_result
archive_text_split_count "a,b,c" "," archive_text_split_count_result
archive_text_first_word "TRG code" archive_text_first_word_result
archive_text_last_word "TRG code" archive_text_last_word_result
archive_text_remove_prefix "TRG-code" "TRG-" archive_text_remove_prefix_result
archive_text_remove_suffix "TRG-code" "-code" archive_text_remove_suffix_result
archive_number_abs -4 archive_number_abs_result
archive_number_round 2.6 archive_number_round_result
archive_number_floor 2.9 archive_number_floor_result
archive_number_ceil 2.1 archive_number_ceil_result
archive_number_sqrt 9 archive_number_sqrt_result
archive_number_log 1 archive_number_log_result
archive_number_log10 10 archive_number_log10_result
archive_number_sin 0 archive_number_sin_result
archive_number_cos 0 archive_number_cos_result
archive_number_tan 0 archive_number_tan_result
archive_number_min 3 2 archive_number_min_result
archive_number_max 3 2 archive_number_max_result
archive_number_clamp 15 0 10 archive_number_clamp_result
archive_number_lerp 0 10 0.5 archive_number_lerp_result
archive_number_map 5 0 10 0 100 archive_number_map_result
archive_number_percent 25 100 archive_number_percent_result
archive_number_sign -5 archive_number_sign_result
archive_number_even 4 archive_number_even_result
archive_number_odd 3 archive_number_odd_result
archive_number_is_finite 3 archive_number_is_finite_result
archive_path_normalize "tests/extended_libraries.trg" archive_path_normalize_result
archive_path_stem "tests/extended_libraries.trg" archive_path_stem_result
archive_path_parent "tests/extended_libraries.trg" archive_path_parent_result
archive_path_is_absolute "tests/extended_libraries.trg" archive_path_is_absolute_result
archive_path_is_file "tests/extended_libraries.trg" archive_path_is_file_result
archive_path_is_directory "tests" archive_path_is_directory_result
archive_path_exists "tests/extended_libraries.trg" archive_path_exists_result
archive_path_size "tests/extended_libraries.trg" archive_path_size_result
archive_path_depth "tests/extended_libraries.trg" archive_path_depth_result
archive_path_with_extension "tests/extended_libraries.trg" ".txt" archive_path_with_extension_result
archive_path_join "tests" "extended_libraries.trg" archive_path_join_result
archive_path_relative "tests" "tests/extended_libraries.trg" archive_path_relative_result
archive_path_extension_is "tests/extended_libraries.trg" ".trg" archive_path_extension_is_result
archive_path_filename_no_ext "tests/extended_libraries.trg" archive_path_filename_no_ext_result
archive_path_is_within_project "tests/extended_libraries.trg" archive_path_is_within_project_result
archive_list_count "a,b,a" "," archive_list_count_result
archive_list_first "a,b,a" "," archive_list_first_result
archive_list_last "a,b,a" "," archive_list_last_result
archive_list_contains "a,b,a" "," "b" archive_list_contains_result
archive_list_index "a,b,a" "," "b" archive_list_index_result
archive_list_item "a,b,a" "," 2 archive_list_item_result
archive_list_reverse "a,b,a" "," archive_list_reverse_result
archive_list_sort "c,a,b" "," archive_list_sort_result
archive_list_unique "a,b,a" "," archive_list_unique_result
archive_list_join "a,b,a" "," archive_list_join_result
archive_list_split "a,b,a" "," archive_list_split_result
archive_list_append "a,b" "," "c" archive_list_append_result
archive_list_prepend "a,b" "," "c" archive_list_prepend_result
archive_list_remove "a,b,a" "," "b" archive_list_remove_result
archive_list_sum "1,2,3" "," archive_list_sum_result
archive_hex_encode "TRG" archive_hex_encode_result
archive_hex_decode "545247" archive_hex_decode_result
archive_url_encode "TRG code" archive_url_encode_result
archive_url_decode "TRG+code" archive_url_decode_result
archive_html_escape "<tag>" archive_html_escape_result
archive_html_unescape "&lt;tag&gt;" archive_html_unescape_result
archive_json_escape "TRG" archive_json_escape_result
archive_csv_escape "a,b" archive_csv_escape_result
archive_slugify "TRG Code Language" archive_slugify_result
archive_uri_valid "https://example.com" archive_uri_valid_result

assert_equal video_text_empty_result false
assert_equal video_number_lerp_result 5
assert_equal video_number_percent_result 25
assert_equal video_hex_decode_result "TRG"
assert_equal video_path_is_within_project_result true
assert_equal camera_text_empty_result false
assert_equal camera_number_lerp_result 5
assert_equal camera_number_percent_result 25
assert_equal camera_hex_decode_result "TRG"
assert_equal camera_path_is_within_project_result true
assert_equal speech_text_empty_result false
assert_equal speech_number_lerp_result 5
assert_equal speech_number_percent_result 25
assert_equal speech_hex_decode_result "TRG"
assert_equal speech_path_is_within_project_result true
assert_equal midi_text_empty_result false
assert_equal midi_number_lerp_result 5
assert_equal midi_number_percent_result 25
assert_equal midi_hex_decode_result "TRG"
assert_equal midi_path_is_within_project_result true
assert_equal microphone_text_empty_result false
assert_equal microphone_number_lerp_result 5
assert_equal microphone_number_percent_result 25
assert_equal microphone_hex_decode_result "TRG"
assert_equal microphone_path_is_within_project_result true
assert_equal bluetooth_text_empty_result false
assert_equal bluetooth_number_lerp_result 5
assert_equal bluetooth_number_percent_result 25
assert_equal bluetooth_hex_decode_result "TRG"
assert_equal bluetooth_path_is_within_project_result true
assert_equal gps_text_empty_result false
assert_equal gps_number_lerp_result 5
assert_equal gps_number_percent_result 25
assert_equal gps_hex_decode_result "TRG"
assert_equal gps_path_is_within_project_result true
assert_equal sensors_text_empty_result false
assert_equal sensors_number_lerp_result 5
assert_equal sensors_number_percent_result 25
assert_equal sensors_hex_decode_result "TRG"
assert_equal sensors_path_is_within_project_result true
assert_equal maps_text_empty_result false
assert_equal maps_number_lerp_result 5
assert_equal maps_number_percent_result 25
assert_equal maps_hex_decode_result "TRG"
assert_equal maps_path_is_within_project_result true
assert_equal pdf_text_empty_result false
assert_equal pdf_number_lerp_result 5
assert_equal pdf_number_percent_result 25
assert_equal pdf_hex_decode_result "TRG"
assert_equal pdf_path_is_within_project_result true
assert_equal email_text_empty_result false
assert_equal email_number_lerp_result 5
assert_equal email_number_percent_result 25
assert_equal email_hex_decode_result "TRG"
assert_equal email_path_is_within_project_result true
assert_equal websocket_text_empty_result false
assert_equal websocket_number_lerp_result 5
assert_equal websocket_number_percent_result 25
assert_equal websocket_hex_decode_result "TRG"
assert_equal websocket_path_is_within_project_result true
assert_equal server_text_empty_result false
assert_equal server_number_lerp_result 5
assert_equal server_number_percent_result 25
assert_equal server_hex_decode_result "TRG"
assert_equal server_path_is_within_project_result true
assert_equal image_text_empty_result false
assert_equal image_number_lerp_result 5
assert_equal image_number_percent_result 25
assert_equal image_hex_decode_result "TRG"
assert_equal image_path_is_within_project_result true
assert_equal spreadsheet_text_empty_result false
assert_equal spreadsheet_number_lerp_result 5
assert_equal spreadsheet_number_percent_result 25
assert_equal spreadsheet_hex_decode_result "TRG"
assert_equal spreadsheet_path_is_within_project_result true
assert_equal markdown_text_empty_result false
assert_equal markdown_number_lerp_result 5
assert_equal markdown_number_percent_result 25
assert_equal markdown_hex_decode_result "TRG"
assert_equal markdown_path_is_within_project_result true
assert_equal fonts_text_empty_result false
assert_equal fonts_number_lerp_result 5
assert_equal fonts_number_percent_result 25
assert_equal fonts_hex_decode_result "TRG"
assert_equal fonts_path_is_within_project_result true
assert_equal clipboard_text_empty_result false
assert_equal clipboard_number_lerp_result 5
assert_equal clipboard_number_percent_result 25
assert_equal clipboard_hex_decode_result "TRG"
assert_equal clipboard_path_is_within_project_result true
assert_equal notifications_text_empty_result false
assert_equal notifications_number_lerp_result 5
assert_equal notifications_number_percent_result 25
assert_equal notifications_hex_decode_result "TRG"
assert_equal notifications_path_is_within_project_result true
assert_equal archive_text_empty_result false
assert_equal archive_number_lerp_result 5
assert_equal archive_number_percent_result 25
assert_equal archive_hex_decode_result "TRG"
assert_equal archive_path_is_within_project_result true

say "TRG_EXPANDED_EXTENSION_MATRIX_FINISHED"


// Ten additional commands: video
add (video)
video_text_capitalize "tRG language" video_extra_1
assert_equal video_extra_1 "Trg language"
video_text_title_case "trg code language" video_extra_2
assert_equal video_extra_2 "Trg Code Language"
video_text_reverse_words "TRG code works" video_extra_3
assert_equal video_extra_3 "works code TRG"
video_text_keep_digits "TRG-2026-code" video_extra_4
assert_equal video_extra_4 "2026"
video_text_remove_digits "TRG-2026-code" video_extra_5
assert_equal video_extra_5 "TRG--code"
video_number_clamp01 1.7 video_extra_6
assert_equal video_extra_6 1
video_number_approach 2 10 3 video_extra_7
assert_equal video_extra_7 5
video_number_distance 12 7 video_extra_8
assert_equal video_extra_8 5
video_number_in_range 5 1 9 video_extra_9
assert_equal video_extra_9 true
video_list_frequency "red,blue,red" "," "red" video_extra_10
assert_equal video_extra_10 2

// Ten additional commands: camera
add (camera)
camera_text_capitalize "tRG language" camera_extra_1
assert_equal camera_extra_1 "Trg language"
camera_text_title_case "trg code language" camera_extra_2
assert_equal camera_extra_2 "Trg Code Language"
camera_text_reverse_words "TRG code works" camera_extra_3
assert_equal camera_extra_3 "works code TRG"
camera_text_keep_digits "TRG-2026-code" camera_extra_4
assert_equal camera_extra_4 "2026"
camera_text_remove_digits "TRG-2026-code" camera_extra_5
assert_equal camera_extra_5 "TRG--code"
camera_number_clamp01 1.7 camera_extra_6
assert_equal camera_extra_6 1
camera_number_approach 2 10 3 camera_extra_7
assert_equal camera_extra_7 5
camera_number_distance 12 7 camera_extra_8
assert_equal camera_extra_8 5
camera_number_in_range 5 1 9 camera_extra_9
assert_equal camera_extra_9 true
camera_list_frequency "red,blue,red" "," "red" camera_extra_10
assert_equal camera_extra_10 2

// Ten additional commands: speech
add (speech)
speech_text_capitalize "tRG language" speech_extra_1
assert_equal speech_extra_1 "Trg language"
speech_text_title_case "trg code language" speech_extra_2
assert_equal speech_extra_2 "Trg Code Language"
speech_text_reverse_words "TRG code works" speech_extra_3
assert_equal speech_extra_3 "works code TRG"
speech_text_keep_digits "TRG-2026-code" speech_extra_4
assert_equal speech_extra_4 "2026"
speech_text_remove_digits "TRG-2026-code" speech_extra_5
assert_equal speech_extra_5 "TRG--code"
speech_number_clamp01 1.7 speech_extra_6
assert_equal speech_extra_6 1
speech_number_approach 2 10 3 speech_extra_7
assert_equal speech_extra_7 5
speech_number_distance 12 7 speech_extra_8
assert_equal speech_extra_8 5
speech_number_in_range 5 1 9 speech_extra_9
assert_equal speech_extra_9 true
speech_list_frequency "red,blue,red" "," "red" speech_extra_10
assert_equal speech_extra_10 2

// Ten additional commands: midi
add (midi)
midi_text_capitalize "tRG language" midi_extra_1
assert_equal midi_extra_1 "Trg language"
midi_text_title_case "trg code language" midi_extra_2
assert_equal midi_extra_2 "Trg Code Language"
midi_text_reverse_words "TRG code works" midi_extra_3
assert_equal midi_extra_3 "works code TRG"
midi_text_keep_digits "TRG-2026-code" midi_extra_4
assert_equal midi_extra_4 "2026"
midi_text_remove_digits "TRG-2026-code" midi_extra_5
assert_equal midi_extra_5 "TRG--code"
midi_number_clamp01 1.7 midi_extra_6
assert_equal midi_extra_6 1
midi_number_approach 2 10 3 midi_extra_7
assert_equal midi_extra_7 5
midi_number_distance 12 7 midi_extra_8
assert_equal midi_extra_8 5
midi_number_in_range 5 1 9 midi_extra_9
assert_equal midi_extra_9 true
midi_list_frequency "red,blue,red" "," "red" midi_extra_10
assert_equal midi_extra_10 2

// Ten additional commands: microphone
add (microphone)
microphone_text_capitalize "tRG language" microphone_extra_1
assert_equal microphone_extra_1 "Trg language"
microphone_text_title_case "trg code language" microphone_extra_2
assert_equal microphone_extra_2 "Trg Code Language"
microphone_text_reverse_words "TRG code works" microphone_extra_3
assert_equal microphone_extra_3 "works code TRG"
microphone_text_keep_digits "TRG-2026-code" microphone_extra_4
assert_equal microphone_extra_4 "2026"
microphone_text_remove_digits "TRG-2026-code" microphone_extra_5
assert_equal microphone_extra_5 "TRG--code"
microphone_number_clamp01 1.7 microphone_extra_6
assert_equal microphone_extra_6 1
microphone_number_approach 2 10 3 microphone_extra_7
assert_equal microphone_extra_7 5
microphone_number_distance 12 7 microphone_extra_8
assert_equal microphone_extra_8 5
microphone_number_in_range 5 1 9 microphone_extra_9
assert_equal microphone_extra_9 true
microphone_list_frequency "red,blue,red" "," "red" microphone_extra_10
assert_equal microphone_extra_10 2

// Ten additional commands: bluetooth
add (bluetooth)
bluetooth_text_capitalize "tRG language" bluetooth_extra_1
assert_equal bluetooth_extra_1 "Trg language"
bluetooth_text_title_case "trg code language" bluetooth_extra_2
assert_equal bluetooth_extra_2 "Trg Code Language"
bluetooth_text_reverse_words "TRG code works" bluetooth_extra_3
assert_equal bluetooth_extra_3 "works code TRG"
bluetooth_text_keep_digits "TRG-2026-code" bluetooth_extra_4
assert_equal bluetooth_extra_4 "2026"
bluetooth_text_remove_digits "TRG-2026-code" bluetooth_extra_5
assert_equal bluetooth_extra_5 "TRG--code"
bluetooth_number_clamp01 1.7 bluetooth_extra_6
assert_equal bluetooth_extra_6 1
bluetooth_number_approach 2 10 3 bluetooth_extra_7
assert_equal bluetooth_extra_7 5
bluetooth_number_distance 12 7 bluetooth_extra_8
assert_equal bluetooth_extra_8 5
bluetooth_number_in_range 5 1 9 bluetooth_extra_9
assert_equal bluetooth_extra_9 true
bluetooth_list_frequency "red,blue,red" "," "red" bluetooth_extra_10
assert_equal bluetooth_extra_10 2

// Ten additional commands: gps
add (gps)
gps_text_capitalize "tRG language" gps_extra_1
assert_equal gps_extra_1 "Trg language"
gps_text_title_case "trg code language" gps_extra_2
assert_equal gps_extra_2 "Trg Code Language"
gps_text_reverse_words "TRG code works" gps_extra_3
assert_equal gps_extra_3 "works code TRG"
gps_text_keep_digits "TRG-2026-code" gps_extra_4
assert_equal gps_extra_4 "2026"
gps_text_remove_digits "TRG-2026-code" gps_extra_5
assert_equal gps_extra_5 "TRG--code"
gps_number_clamp01 1.7 gps_extra_6
assert_equal gps_extra_6 1
gps_number_approach 2 10 3 gps_extra_7
assert_equal gps_extra_7 5
gps_number_distance 12 7 gps_extra_8
assert_equal gps_extra_8 5
gps_number_in_range 5 1 9 gps_extra_9
assert_equal gps_extra_9 true
gps_list_frequency "red,blue,red" "," "red" gps_extra_10
assert_equal gps_extra_10 2

// Ten additional commands: sensors
add (sensors)
sensors_text_capitalize "tRG language" sensors_extra_1
assert_equal sensors_extra_1 "Trg language"
sensors_text_title_case "trg code language" sensors_extra_2
assert_equal sensors_extra_2 "Trg Code Language"
sensors_text_reverse_words "TRG code works" sensors_extra_3
assert_equal sensors_extra_3 "works code TRG"
sensors_text_keep_digits "TRG-2026-code" sensors_extra_4
assert_equal sensors_extra_4 "2026"
sensors_text_remove_digits "TRG-2026-code" sensors_extra_5
assert_equal sensors_extra_5 "TRG--code"
sensors_number_clamp01 1.7 sensors_extra_6
assert_equal sensors_extra_6 1
sensors_number_approach 2 10 3 sensors_extra_7
assert_equal sensors_extra_7 5
sensors_number_distance 12 7 sensors_extra_8
assert_equal sensors_extra_8 5
sensors_number_in_range 5 1 9 sensors_extra_9
assert_equal sensors_extra_9 true
sensors_list_frequency "red,blue,red" "," "red" sensors_extra_10
assert_equal sensors_extra_10 2

// Ten additional commands: maps
add (maps)
maps_text_capitalize "tRG language" maps_extra_1
assert_equal maps_extra_1 "Trg language"
maps_text_title_case "trg code language" maps_extra_2
assert_equal maps_extra_2 "Trg Code Language"
maps_text_reverse_words "TRG code works" maps_extra_3
assert_equal maps_extra_3 "works code TRG"
maps_text_keep_digits "TRG-2026-code" maps_extra_4
assert_equal maps_extra_4 "2026"
maps_text_remove_digits "TRG-2026-code" maps_extra_5
assert_equal maps_extra_5 "TRG--code"
maps_number_clamp01 1.7 maps_extra_6
assert_equal maps_extra_6 1
maps_number_approach 2 10 3 maps_extra_7
assert_equal maps_extra_7 5
maps_number_distance 12 7 maps_extra_8
assert_equal maps_extra_8 5
maps_number_in_range 5 1 9 maps_extra_9
assert_equal maps_extra_9 true
maps_list_frequency "red,blue,red" "," "red" maps_extra_10
assert_equal maps_extra_10 2

// Ten additional commands: pdf
add (pdf)
pdf_text_capitalize "tRG language" pdf_extra_1
assert_equal pdf_extra_1 "Trg language"
pdf_text_title_case "trg code language" pdf_extra_2
assert_equal pdf_extra_2 "Trg Code Language"
pdf_text_reverse_words "TRG code works" pdf_extra_3
assert_equal pdf_extra_3 "works code TRG"
pdf_text_keep_digits "TRG-2026-code" pdf_extra_4
assert_equal pdf_extra_4 "2026"
pdf_text_remove_digits "TRG-2026-code" pdf_extra_5
assert_equal pdf_extra_5 "TRG--code"
pdf_number_clamp01 1.7 pdf_extra_6
assert_equal pdf_extra_6 1
pdf_number_approach 2 10 3 pdf_extra_7
assert_equal pdf_extra_7 5
pdf_number_distance 12 7 pdf_extra_8
assert_equal pdf_extra_8 5
pdf_number_in_range 5 1 9 pdf_extra_9
assert_equal pdf_extra_9 true
pdf_list_frequency "red,blue,red" "," "red" pdf_extra_10
assert_equal pdf_extra_10 2

// Ten additional commands: email
add (email)
email_text_capitalize "tRG language" email_extra_1
assert_equal email_extra_1 "Trg language"
email_text_title_case "trg code language" email_extra_2
assert_equal email_extra_2 "Trg Code Language"
email_text_reverse_words "TRG code works" email_extra_3
assert_equal email_extra_3 "works code TRG"
email_text_keep_digits "TRG-2026-code" email_extra_4
assert_equal email_extra_4 "2026"
email_text_remove_digits "TRG-2026-code" email_extra_5
assert_equal email_extra_5 "TRG--code"
email_number_clamp01 1.7 email_extra_6
assert_equal email_extra_6 1
email_number_approach 2 10 3 email_extra_7
assert_equal email_extra_7 5
email_number_distance 12 7 email_extra_8
assert_equal email_extra_8 5
email_number_in_range 5 1 9 email_extra_9
assert_equal email_extra_9 true
email_list_frequency "red,blue,red" "," "red" email_extra_10
assert_equal email_extra_10 2

// Ten additional commands: websocket
add (websocket)
websocket_text_capitalize "tRG language" websocket_extra_1
assert_equal websocket_extra_1 "Trg language"
websocket_text_title_case "trg code language" websocket_extra_2
assert_equal websocket_extra_2 "Trg Code Language"
websocket_text_reverse_words "TRG code works" websocket_extra_3
assert_equal websocket_extra_3 "works code TRG"
websocket_text_keep_digits "TRG-2026-code" websocket_extra_4
assert_equal websocket_extra_4 "2026"
websocket_text_remove_digits "TRG-2026-code" websocket_extra_5
assert_equal websocket_extra_5 "TRG--code"
websocket_number_clamp01 1.7 websocket_extra_6
assert_equal websocket_extra_6 1
websocket_number_approach 2 10 3 websocket_extra_7
assert_equal websocket_extra_7 5
websocket_number_distance 12 7 websocket_extra_8
assert_equal websocket_extra_8 5
websocket_number_in_range 5 1 9 websocket_extra_9
assert_equal websocket_extra_9 true
websocket_list_frequency "red,blue,red" "," "red" websocket_extra_10
assert_equal websocket_extra_10 2

// Ten additional commands: server
add (server)
server_text_capitalize "tRG language" server_extra_1
assert_equal server_extra_1 "Trg language"
server_text_title_case "trg code language" server_extra_2
assert_equal server_extra_2 "Trg Code Language"
server_text_reverse_words "TRG code works" server_extra_3
assert_equal server_extra_3 "works code TRG"
server_text_keep_digits "TRG-2026-code" server_extra_4
assert_equal server_extra_4 "2026"
server_text_remove_digits "TRG-2026-code" server_extra_5
assert_equal server_extra_5 "TRG--code"
server_number_clamp01 1.7 server_extra_6
assert_equal server_extra_6 1
server_number_approach 2 10 3 server_extra_7
assert_equal server_extra_7 5
server_number_distance 12 7 server_extra_8
assert_equal server_extra_8 5
server_number_in_range 5 1 9 server_extra_9
assert_equal server_extra_9 true
server_list_frequency "red,blue,red" "," "red" server_extra_10
assert_equal server_extra_10 2

// Ten additional commands: image
add (image)
image_text_capitalize "tRG language" image_extra_1
assert_equal image_extra_1 "Trg language"
image_text_title_case "trg code language" image_extra_2
assert_equal image_extra_2 "Trg Code Language"
image_text_reverse_words "TRG code works" image_extra_3
assert_equal image_extra_3 "works code TRG"
image_text_keep_digits "TRG-2026-code" image_extra_4
assert_equal image_extra_4 "2026"
image_text_remove_digits "TRG-2026-code" image_extra_5
assert_equal image_extra_5 "TRG--code"
image_number_clamp01 1.7 image_extra_6
assert_equal image_extra_6 1
image_number_approach 2 10 3 image_extra_7
assert_equal image_extra_7 5
image_number_distance 12 7 image_extra_8
assert_equal image_extra_8 5
image_number_in_range 5 1 9 image_extra_9
assert_equal image_extra_9 true
image_list_frequency "red,blue,red" "," "red" image_extra_10
assert_equal image_extra_10 2

// Ten additional commands: spreadsheet
add (spreadsheet)
spreadsheet_text_capitalize "tRG language" spreadsheet_extra_1
assert_equal spreadsheet_extra_1 "Trg language"
spreadsheet_text_title_case "trg code language" spreadsheet_extra_2
assert_equal spreadsheet_extra_2 "Trg Code Language"
spreadsheet_text_reverse_words "TRG code works" spreadsheet_extra_3
assert_equal spreadsheet_extra_3 "works code TRG"
spreadsheet_text_keep_digits "TRG-2026-code" spreadsheet_extra_4
assert_equal spreadsheet_extra_4 "2026"
spreadsheet_text_remove_digits "TRG-2026-code" spreadsheet_extra_5
assert_equal spreadsheet_extra_5 "TRG--code"
spreadsheet_number_clamp01 1.7 spreadsheet_extra_6
assert_equal spreadsheet_extra_6 1
spreadsheet_number_approach 2 10 3 spreadsheet_extra_7
assert_equal spreadsheet_extra_7 5
spreadsheet_number_distance 12 7 spreadsheet_extra_8
assert_equal spreadsheet_extra_8 5
spreadsheet_number_in_range 5 1 9 spreadsheet_extra_9
assert_equal spreadsheet_extra_9 true
spreadsheet_list_frequency "red,blue,red" "," "red" spreadsheet_extra_10
assert_equal spreadsheet_extra_10 2

// Ten additional commands: markdown
add (markdown)
markdown_text_capitalize "tRG language" markdown_extra_1
assert_equal markdown_extra_1 "Trg language"
markdown_text_title_case "trg code language" markdown_extra_2
assert_equal markdown_extra_2 "Trg Code Language"
markdown_text_reverse_words "TRG code works" markdown_extra_3
assert_equal markdown_extra_3 "works code TRG"
markdown_text_keep_digits "TRG-2026-code" markdown_extra_4
assert_equal markdown_extra_4 "2026"
markdown_text_remove_digits "TRG-2026-code" markdown_extra_5
assert_equal markdown_extra_5 "TRG--code"
markdown_number_clamp01 1.7 markdown_extra_6
assert_equal markdown_extra_6 1
markdown_number_approach 2 10 3 markdown_extra_7
assert_equal markdown_extra_7 5
markdown_number_distance 12 7 markdown_extra_8
assert_equal markdown_extra_8 5
markdown_number_in_range 5 1 9 markdown_extra_9
assert_equal markdown_extra_9 true
markdown_list_frequency "red,blue,red" "," "red" markdown_extra_10
assert_equal markdown_extra_10 2

// Ten additional commands: fonts
add (fonts)
fonts_text_capitalize "tRG language" fonts_extra_1
assert_equal fonts_extra_1 "Trg language"
fonts_text_title_case "trg code language" fonts_extra_2
assert_equal fonts_extra_2 "Trg Code Language"
fonts_text_reverse_words "TRG code works" fonts_extra_3
assert_equal fonts_extra_3 "works code TRG"
fonts_text_keep_digits "TRG-2026-code" fonts_extra_4
assert_equal fonts_extra_4 "2026"
fonts_text_remove_digits "TRG-2026-code" fonts_extra_5
assert_equal fonts_extra_5 "TRG--code"
fonts_number_clamp01 1.7 fonts_extra_6
assert_equal fonts_extra_6 1
fonts_number_approach 2 10 3 fonts_extra_7
assert_equal fonts_extra_7 5
fonts_number_distance 12 7 fonts_extra_8
assert_equal fonts_extra_8 5
fonts_number_in_range 5 1 9 fonts_extra_9
assert_equal fonts_extra_9 true
fonts_list_frequency "red,blue,red" "," "red" fonts_extra_10
assert_equal fonts_extra_10 2

// Ten additional commands: clipboard
add (clipboard)
clipboard_text_capitalize "tRG language" clipboard_extra_1
assert_equal clipboard_extra_1 "Trg language"
clipboard_text_title_case "trg code language" clipboard_extra_2
assert_equal clipboard_extra_2 "Trg Code Language"
clipboard_text_reverse_words "TRG code works" clipboard_extra_3
assert_equal clipboard_extra_3 "works code TRG"
clipboard_text_keep_digits "TRG-2026-code" clipboard_extra_4
assert_equal clipboard_extra_4 "2026"
clipboard_text_remove_digits "TRG-2026-code" clipboard_extra_5
assert_equal clipboard_extra_5 "TRG--code"
clipboard_number_clamp01 1.7 clipboard_extra_6
assert_equal clipboard_extra_6 1
clipboard_number_approach 2 10 3 clipboard_extra_7
assert_equal clipboard_extra_7 5
clipboard_number_distance 12 7 clipboard_extra_8
assert_equal clipboard_extra_8 5
clipboard_number_in_range 5 1 9 clipboard_extra_9
assert_equal clipboard_extra_9 true
clipboard_list_frequency "red,blue,red" "," "red" clipboard_extra_10
assert_equal clipboard_extra_10 2

// Ten additional commands: notifications
add (notifications)
notifications_text_capitalize "tRG language" notifications_extra_1
assert_equal notifications_extra_1 "Trg language"
notifications_text_title_case "trg code language" notifications_extra_2
assert_equal notifications_extra_2 "Trg Code Language"
notifications_text_reverse_words "TRG code works" notifications_extra_3
assert_equal notifications_extra_3 "works code TRG"
notifications_text_keep_digits "TRG-2026-code" notifications_extra_4
assert_equal notifications_extra_4 "2026"
notifications_text_remove_digits "TRG-2026-code" notifications_extra_5
assert_equal notifications_extra_5 "TRG--code"
notifications_number_clamp01 1.7 notifications_extra_6
assert_equal notifications_extra_6 1
notifications_number_approach 2 10 3 notifications_extra_7
assert_equal notifications_extra_7 5
notifications_number_distance 12 7 notifications_extra_8
assert_equal notifications_extra_8 5
notifications_number_in_range 5 1 9 notifications_extra_9
assert_equal notifications_extra_9 true
notifications_list_frequency "red,blue,red" "," "red" notifications_extra_10
assert_equal notifications_extra_10 2

// Ten additional commands: archive
add (archive)
archive_text_capitalize "tRG language" archive_extra_1
assert_equal archive_extra_1 "Trg language"
archive_text_title_case "trg code language" archive_extra_2
assert_equal archive_extra_2 "Trg Code Language"
archive_text_reverse_words "TRG code works" archive_extra_3
assert_equal archive_extra_3 "works code TRG"
archive_text_keep_digits "TRG-2026-code" archive_extra_4
assert_equal archive_extra_4 "2026"
archive_text_remove_digits "TRG-2026-code" archive_extra_5
assert_equal archive_extra_5 "TRG--code"
archive_number_clamp01 1.7 archive_extra_6
assert_equal archive_extra_6 1
archive_number_approach 2 10 3 archive_extra_7
assert_equal archive_extra_7 5
archive_number_distance 12 7 archive_extra_8
assert_equal archive_extra_8 5
archive_number_in_range 5 1 9 archive_extra_9
assert_equal archive_extra_9 true
archive_list_frequency "red,blue,red" "," "red" archive_extra_10
assert_equal archive_extra_10 2
say "TRG_200_ADDITIONAL_LIBRARY_COMMANDS_PASSED"
