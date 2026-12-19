// TRG Studio — scrollable action strip.
// Use the same style properties as the working Studio and StudioMobile assets.
add (ui)
add (style)

color studio_panel = #241A34
color studio_muted = #A99ABD
color studio_accent = #A77BFF
color studio_primary = #7048B8
color studio_danger = #71364F

block z 0 x 0 y 0 w 100 h 100 color #100C19 name studio-background
block z 1 x 0 y 98 w 100 h 2 color studio_accent name studio-top-accent

style studio-action (
    color studio_panel
    text_color #F0E9FF
    text_size 0.52
    edges round
)
style studio-primary-action (
    color studio_primary
    text_color #FFFFFF
    text_size 0.56
    bold true
    edges round
)
style studio-danger-action (
    color studio_danger
    text_color #FFEAF1
    text_size 0.50
    edges round
)

text "TRG STUDIO" x 1.5 y 86 size 5.2 color #F4ECFF bold true
text "SWIPE FOR MORE TOOLS  →" x 98 y 86 size 2.8 color studio_muted align right

button style studio-action name menu label "MENU" x 1 y 13 w 7.8 h 62
button style studio-primary-action name run label "RUN" x 9.2 y 13 w 7.8 h 62
button style studio-action name new label "NEW" x 17.4 y 13 w 7.8 h 62
button style studio-action name undo label "UNDO" x 25.6 y 13 w 7.8 h 62
button style studio-action name redo label "REDO" x 33.8 y 13 w 7.8 h 62
button style studio-action name open label "OPEN" x 42 y 13 w 7.8 h 62
button style studio-action name save label "SAVE" x 50.2 y 13 w 7.8 h 62
button style studio-action name project label "PROJECT" x 58.4 y 13 w 7.8 h 62
button style studio-danger-action name delete label "DELETE" x 66.6 y 13 w 7.8 h 62
button style studio-action name organize label "ORGANIZE" x 74.8 y 13 w 7.8 h 62
button style studio-action name theme label "THEME" x 83 y 13 w 7.8 h 62
button style studio-action name debug label "DEBUG" x 91.2 y 13 w 7.8 h 62
