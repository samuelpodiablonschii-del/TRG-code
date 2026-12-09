add (ui)

block name panel x 5 y 5 w 90 h 90 color "#21152F" radius 3

layout panel mode vertical gap 2 padding 4 align stretch

text heading "TRG layout demo" parent panel x 0 y 0 size 4 color "#FFFFFF"
text help "Buttons are arranged by the shared vertical layout." parent panel x 0 y 0 size 2.2 color "#C6A9F2"

button name first label "First action" parent panel w 80 h 12 (
    say "First action selected."
)

button name second label "Second action" parent panel w 80 h 12 (
    say "Second action selected."
)
