// TRG Studio — responsive portrait workspace
add (ui)

block z 0 x 0 y 0 w 100 h 100 color #100C19 name MOBILE_BACKGROUND
block z 1 x 0 y 0 w 100 h 1.5 color #9B6BFF name MOBILE_ACCENT
text "TRG" x 50 y 17 size 13 color #F4ECFF bold true align center
text "STUDIO" x 50 y 25 size 5.5 color #9B6BFF bold true align center
text "C++ ENGINE  •  LIVE PREVIEW" x 50 y 31 size 2.2 color #A99ABD align center

button name menu label "MENU" x 7 y 39 w 41 h 19 color #30243F text_size 0.34 edges round (
    studio menu
)
button name run label "RUN" x 52 y 39 w 41 h 19 color #6B46A8 text_size 0.38 edges round (
    studio run
)
button name open_2d label "2D EDITOR" x 7 y 62 w 41 h 19 color #30243F text_size 0.29 edges round (
    studio 2d
)
button name open_3d label "3D EDITOR" x 52 y 62 w 41 h 19 color #30243F text_size 0.29 edges round (
    studio 3d
)
block z 1 x 0 y 96 w 100 h 4 color #211832 name MOBILE_BOTTOM
