// TRG Studio — workspace menu, styled through the TRG style library
add (ui)
add (style)

color menu-bg = #100C19
color menu-panel = #171222
color menu-accent = #9B6BFF
style menu-primary (
    color #6B46A8
    text_color #FFFFFF
    text_size 0.28
    bold true
    edges round
)
style menu-action (
    color #30243F
    text_color #F4ECFF
    text_size 0.25
    edges round
)
style menu-danger (
    color #4A294F
    text_color #FFEAF1
    text_size 0.27
    edges round
)

block z 0 x 0 y 0 w 100 h 100 color menu-bg name MENU_BACKGROUND
block z 1 x 0 y 98.8 w 100 h 1.2 color menu-accent name MENU_ACCENT
block z 1 x 3 y 13 w 94 h 70 color menu-panel edges round name MENU_PANEL
text "TRG STUDIO" x 6 y 92 size 4.7 color #F4ECFF bold true
text "YOUR DEVELOPMENT WORKSPACE" x 6 y 87 size 1.9 color menu-accent bold true
text "Choose an action" x 94 y 87 size 1.8 color #A99ABD align right

button style menu-primary name run label "RUN PROGRAM" x 5 y 70.5 w 43 h 8.5 (
    studio run
)
button style menu-action name code label "BACK TO CODE" x 52 y 70.5 w 43 h 8.5 (
    studio code
)
button style menu-action name example label "LOAD EXAMPLE" x 5 y 60.5 w 43 h 8.5 (
    studio example
)
button style menu-action name import label "IMPORT FILE / MEDIA" x 52 y 60.5 w 43 h 8.5 (
    studio import
)
button style menu-action name export label "EXPORT SOURCE" x 5 y 50.5 w 43 h 8.5 (
    studio export
)
button style menu-action name package label "CREATE TRGPACK" x 52 y 50.5 w 43 h 8.5 (
    studio package
)
button style menu-action name preview label "FULL-SCREEN PREVIEW" x 5 y 40.5 w 43 h 8.5 (
    studio preview
)
button style menu-action name dictionary label "COMMAND DICTIONARY" x 52 y 40.5 w 43 h 8.5 (
    studio dictionary
)
button style menu-action name settings label "EDITOR SETTINGS" x 5 y 30.5 w 43 h 8.5 (
    studio settings
)
button style menu-action name debug label "EXPLAIN LAST ERROR" x 52 y 30.5 w 43 h 8.5 (
    studio debug
)
button style menu-action name vm_compile label "COMPILE BYTECODE" x 5 y 20.5 w 43 h 7.5 (
    studio vm_compile
)
button style menu-primary name vm_run label "RUN BYTECODE" x 52 y 20.5 w 43 h 7.5 (
    studio vm_run
)
button style menu-danger name closemenu label "CLOSE MENU" x 5 y 2 w 90 h 6 (
    studio closemenu
)
