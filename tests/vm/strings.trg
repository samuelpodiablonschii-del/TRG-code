// String and list conversion utilities.
word raw = "  hello TRG  "
trim raw clean
substring clean 0 5 prefix
contains clean "TRG" has_trg
index_of clean "TRG" position
replace clean "TRG" "VM" replaced
split "red|green|blue" "|" colors
join colors ", " joined
length colors color_count
say clean
say prefix
say has_trg
say position
say replaced
say joined
say color_count

word player = "Ada"
num score = 98.7654
say "hello ${player}, score=${score}"
format "player=${player}" player_label
format_number score 2 rounded_score
type_of colors colors_type
say player_label
say rounded_score
say colors_type
