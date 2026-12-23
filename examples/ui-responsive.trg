// TRG responsive UI example
// Percent-based geometry remains compatible with existing absolute-positioned scripts.
add (ui)

block name app x 5 y 5 w 90 h 90 color "#171421" edges round
text heading "Responsive settings" parent app x 5 y 82 size 3.2 color "#FFFFFF"
text subtitle "Cards reflow as the window changes size." parent app x 5 y 76 size 1.8 color "#C6B5E8"

block name cards parent app x 5 y 12 w 90 h 58 color "#211A2D" edges round
layout cards mode responsive min_column_width 38 max_columns 3 gap 2 padding 3 align stretch

button name profile parent cards label "Profile" (
    say "Profile opened."
)

button name privacy parent cards label "Privacy" (
    say "Privacy opened."
)

button name updates parent cards label "Updates" (
    say "Updates opened."
)

// Anchored footer: edge offsets remain constant as the parent resizes.
block name footer parent app x 5 y 3 w 90 h 7 color "#302343" edges round
layout footer mode absolute
button name save parent footer label "Save" anchor_left 2 anchor_right 2 anchor_bottom 1 (
    say "Settings saved."
)
