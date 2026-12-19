// TRG Studio toolbar — all button definitions and styling live here.
add (ui)
add (style)

color studio_panel = #241A34
color studio_primary = #7048B8
color studio_danger = #71364F

style studio-action (
    color studio_panel
    text_color #F0E9FF
    text_size 0.38
    bold true
    edges square
)
style studio-primary-action (
    color studio_primary
    text_color #FFFFFF
    text_size 0.42
    bold true
    edges square
)
style studio-danger-action (
    color studio_danger
    text_color #FFEAF1
    text_size 0.36
    bold true
    edges square
)

// Top row: exactly 45vw per button, with clear outer and middle spacing.
button style studio-action name menu label "MENU" x 2 y 8 w 45 h 84
button style studio-primary-action name run label "RUN" x 51 y 8 w 45 h 84

// Bottom row: these ten controls occupy a separate 220vw horizontal surface.
button style studio-action name new label "NEW" x 1 y 8 w 8.5 h 84
button style studio-action name undo label "UNDO" x 11 y 8 w 8.5 h 84
button style studio-action name redo label "REDO" x 21 y 8 w 8.5 h 84
button style studio-action name open label "OPEN" x 31 y 8 w 8.5 h 84
button style studio-action name save label "SAVE" x 41 y 8 w 8.5 h 84
button style studio-action name project label "PROJECT" x 51 y 8 w 8.5 h 84
button style studio-danger-action name delete label "DELETE" x 61 y 8 w 8.5 h 84
button style studio-action name organize label "ORGANIZE" x 71 y 8 w 8.5 h 84
button style studio-action name theme label "THEME" x 81 y 8 w 8.5 h 84
button style studio-action name debug label "DEBUG" x 91 y 8 w 8.5 h 84
