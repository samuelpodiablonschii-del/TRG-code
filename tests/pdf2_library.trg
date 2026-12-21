// PDF2 mirrored-command regression checks
add (pdf2)

pdf_exists_2 "TRG.cpp" pdf2_source_exists
assert_equal pdf2_source_exists true
pdf_size_2 "TRG.cpp" pdf2_source_size
// File size is platform- and checkout-dependent; the command must return it.
pdf_text_length_2 "TRG language" pdf2_text_length
assert_equal pdf2_text_length 12
pdf_text_words_2 "TRG code language" pdf2_text_words
assert_equal pdf2_text_words 3
pdf_text_upper_2 "trg" pdf2_upper
assert_equal pdf2_upper "TRG"
pdf_text_contains_2 "TRG language" "language" pdf2_contains
assert_equal pdf2_contains true
pdf_text_replace_2 "TRG code" "code" "Studio" pdf2_replace
assert_equal pdf2_replace "TRG Studio"
pdf_text_empty_2 "" pdf2_empty
assert_equal pdf2_empty true
pdf_text_is_number_2 "42.5" pdf2_is_number
assert_equal pdf2_is_number true
pdf_number_sqrt_2 81 pdf2_sqrt
assert_equal pdf2_sqrt 9
pdf_number_round_2 4.7 pdf2_round
assert_equal pdf2_round 5
pdf_path_safe_2 "TRG.cpp" pdf2_path_safe
assert_equal pdf2_path_safe true
pdf_path_normalize_2 "tests/../TRG.cpp" pdf2_normalized
assert_equal pdf2_normalized "TRG.cpp"
pdf_list_count_2 "red,green,blue" "," pdf2_list_count
assert_equal pdf2_list_count 3
pdf_hex_encode_2 "TRG" pdf2_hex
assert_equal pdf2_hex "545247"
pdf_text_normalize_2 "  TRG   language  " pdf2_normalized_text
assert_equal pdf2_normalized_text "TRG language"
pdf_number_wrap_2 -1 0 10 pdf2_wrapped
assert_equal pdf2_wrapped 9
pdf_list_rotate_2 "a,b,c,d" "," 1 pdf2_rotated
assert_equal pdf2_rotated "d,a,b,c"
say "PDF2 regression checks completed"
say "TRG_PDF2_LIBRARY_PASSED"
