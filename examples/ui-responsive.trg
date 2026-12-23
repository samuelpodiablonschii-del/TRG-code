// TRG responsive UI example
// Percent-based geometry stays compatible with existing absolute-positioned scripts.
add (ui)

block name app x 5 y 5 w 90 h 90 color "#171421" edges round
layout app mode responsive min_column_width 38 max_columns 3 gap 2 padding 3 align stretch

text heading "Responsive settings" parent app x 0 y 0 size 3.2 color "#FFFFFF"
text subtitle "The action cards reflow as the window changes size." parent app x 0 y 0 size 1.8 color "#C6B5E8"

button name profile parent app label "Profile" (
    say "Profile opened."
)

button name privacy parent app label "Privacy" (
    say "Privacy opened."
)

button name updates parent app label "Updates" (
    say "Updates opened."
)

// Anchored footer: the two edge offsets remain constant as the parent resizes.
block name footer parent app x 0 y 0 w 10 h 8 color "#302343" edges round
layout footer mode absolute
button name save parent footer label "Save" anchor_left 2 anchor_right 2 anchor_bottom 1 (
    say "Settings saved."
)
