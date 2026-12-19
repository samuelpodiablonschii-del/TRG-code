// TRG Studio — editor chrome, entirely drawn by the TRG UI renderer.
add (ui)
add (style)

color studio_bg = #100C19
color studio_panel = #1B1428
color studio_muted = #A99ABD
color studio_accent = #A77BFF
color studio_primary = #7048B8
color studio_danger = #71364F

background name studio-background color studio_bg

style studio-action (
    color studio_panel
    text_color #F0E9FF
    text_size 0.21
    edges round
    radius 2
)
style studio_primary-action (
    color studio_primary
    text_color #FFFFFF
    text_size 0.23
    bold true
    edges round
    radius 2
)
style studio_danger-action (
    color studio_danger
    text_color #FFEAF1
    text_size 0.19
    edges round
    radius 2
)

block name studio-top-accent x 0 y 98.5 w 100 h 1.5 color studio_accent
text "TRG  /  STUDIO" x 3 y 90 size 4.0 color #F4ECFF bold true
text "CODE WORKSPACE" x 97 y 90 size 2.0 color studio_muted align right
text "MENU + RUN" x 3 y 80 size 1.7 color studio_muted
text "EDIT TOOLS" x 97 y 80 size 1.7 color studio_muted align right

// Primary actions
button style studio-action name menu label "MENU" x 2 y 56 w 14.8 h 17
button style studio_primary-action name run label "RUN" x 18.2 y 56 w 14.8 h 17
button style studio-action name new label "NEW" x 34.4 y 56 w 14.8 h 17
button style studio-action name undo label "UNDO" x 50.6 y 56 w 14.8 h 17
button style studio-action name redo label "REDO" x 66.8 y 56 w 14.8 h 17
button style studio-action name open label "OPEN" x 83 y 56 w 14.8 h 17

// Project and editor tools
button style studio-action name save label "SAVE" x 2 y 31 w 14.8 h 17
button style studio-action name project label "PROJECT" x 18.2 y 31 w 14.8 h 17
button style studio_danger-action name delete label "DELETE" x 34.4 y 31 w 14.8 h 17
button style studio-action name organize label "FORMAT" x 50.6 y 31 w 14.8 h 17
button style studio-action name theme label "THEME" x 66.8 y 31 w 14.8 h 17
button style studio-action name breakpoint label "BREAK" x 83 y 31 w 14.8 h 17

block name studio-bottom-line x 0 y 0 w 100 h 1.2 color #302342
