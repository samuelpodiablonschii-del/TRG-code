// TRG Studio toolbar — all button definitions and styling live here.
add (ui)
add (style)

color studio_panel = #241A34
color studio_primary = #7048B8
color studio_danger = #71364F

style studio-action (
    color studio_panel
    text_color #F0E9FF
    size 0.38
    bold true
)
style studio-primary-action (
    color studio_primary
    text_color #FFFFFF
    size 0.42
    bold true
)
style studio-danger-action (
    color studio_danger
    text_color #FFEAF1
    size 0.36
    bold true
)

// One continuous toolbar strip. The Android editor gives this canvas a
// 220vw virtual width, so 12 evenly spaced controls fit on one scroll row.
button style studio-action name menu label "MENU" x 1 y 8 w 7.5 h 84
button style studio-primary-action name run label "RUN" x 9.2 y 8 w 7.5 h 84
button style studio-action name new label "NEW" x 17.4 y 8 w 7.5 h 84
button style studio-action name undo label "UNDO" x 25.6 y 8 w 7.5 h 84
button style studio-action name redo label "REDO" x 33.8 y 8 w 7.5 h 84
button style studio-action name open label "OPEN" x 42 y 8 w 7.5 h 84
button style studio-action name save label "SAVE" x 50.2 y 8 w 7.5 h 84
button style studio-action name project label "PROJECT" x 58.4 y 8 w 7.5 h 84
button style studio-danger-action name delete label "DELETE" x 66.6 y 8 w 7.5 h 84
button style studio-action name organize label "ORGANIZE" x 74.8 y 8 w 7.5 h 84
button style studio-action name theme label "THEME" x 83 y 8 w 7.5 h 84
button style studio-action name debug label "DEBUG" x 91.2 y 8 w 7.5 h 84
