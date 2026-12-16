num value = 1234567.89
word us
word de
word fr
word indian
format_number value 2 us en-US
format_number value 2 de de-DE
format_number value 2 fr fr-FR
format_number value 2 indian en-IN
assert_equal us "1,234,567.89"
assert_equal de "1.234.567,89"
assert_equal fr "1 234 567,89"
assert_equal indian "12,34,567.89"
say "TRG_LOCALE_FORMATTING_PASSED"
