add (ui)
add (style)

style name glow (
    background #171329
    text #F8F7FF
    glow #A88AFF 0.8
    radius 12
    opacity 0.9
    font sans
    size 0.6
    bold true
    align center
)

style name control_style (
    background #7043BE
    text #FFFFFF
    radius 7
    opacity 0.85
    font sans
    size 0.5
    bold true
)

style name label_style (
    text #C8B7FF
    opacity 0.95
    font mono
    size 6
    bold true
    align center
)

block name panel x 10 y 10 w 40 h 20 color #FFFFFF
button name action label "Run" x 10 y 40 w 30 h 12 background #7043BE font_color #FFFFFF font sans font_size 0.5 bold true rounding round opacity 0.85 (
    say "clicked"
)
text title "TRG styles" x 10 y 60 font_size 5 font_color #FFFFFF font sans text_align center text_bold true opacity 0.95

style apply panel glow
style apply action control_style
style apply title label_style

action font_color #FFE080
action font_size 0.6
action background #30243F
title font_color #FFFFFF
title font_size 6

say "TRG_STYLE_LIBRARY_PASSED"
