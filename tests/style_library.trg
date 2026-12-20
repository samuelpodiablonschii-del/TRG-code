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

style surface (
    background #211832
    gradient #7043BE
    gradient_angle 35
    shadow #080510
    shadow_blur 12
    shadow_x 2
    shadow_y 4
    radius 14
    opacity 0.96
    z 4
    angle 2
    line_width 2
    visible true
    noclip false
)

style action-skin (
    background #40246D
    text #FFFFFF
    gradient #A879FF
    gradient_angle 90
    shadow #100A1D
    shadow_blur 8
    shadow_x 0
    shadow_y 3
    radius 9
    opacity 0.94
    font sans
    size 0.55
    bold true
    visible true
    noclip false
)

block name panel x 10 y 10 w 40 h 20 color #FFFFFF
button name action label "Run" x 10 y 40 w 30 h 12 background #7043BE font_color #FFFFFF font sans font_size 0.5 bold true rounding round opacity 0.85 (
    say "clicked"
)
text title "TRG styles" x 10 y 60 font_size 5 font_color #FFFFFF font sans text_align center text_bold true opacity 0.95

style apply panel glow
style apply panel surface
button style action-skin label "Styled action" x 48 y 40 w 35 h 12 (
    say "Full button style inheritance works."
)
style apply action control_style
style apply title label_style

action font_color #FFE080
action font_size 0.6
action background #30243F
title font_color #FFFFFF
title font_size 6

say "TRG_STYLE_LIBRARY_PASSED"
