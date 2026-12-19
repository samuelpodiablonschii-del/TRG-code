// TRG Studio — compact modern IDE toolbar
add (ui)
add (style)

color accent = #9B6BFF
style studio-menu (
    color #30243F
    text_color #F4ECFF
    text_size 0.27
    edges round
)
style studio-run (
    color #6B46A8
    text_color #FFFFFF
    text_size 0.30
    bold true
    edges round
)

block z 0 x 0 y 0 w 100 h 100 color #100C19 name TOOLBAR_BACKGROUND
block z 1 x 0 y 95 w 100 h 5 color accent name TOOLBAR_ACCENT
block z 1 x 0 y 0 w 100 h 5 color #211832 name TOOLBAR_BOTTOM
block z 1 x 2 y 15 w 29 h 70 color #171222 edges round name ACTIONS_PANEL

button style studio-menu name menu label "MENU" x 3 y 23 w 13 h 54 (
    studio menu
)
button style studio-run name run label "RUN" x 17 y 23 w 13 h 54 (
    studio run
)

text "TRG" x 64 y 42 size 22 color #F4ECFF bold true
text "STUDIO" x 65 y 18 size 7 color accent bold true
text "C++ ENGINE  •  LIVE PREVIEW" x 98 y 61 size 3.2 color #A99ABD align right
