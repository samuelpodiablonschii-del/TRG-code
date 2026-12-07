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
