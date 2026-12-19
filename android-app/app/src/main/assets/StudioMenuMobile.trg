// TRG Studio — workspace menu for portrait phones
add (ui)
add (style)

style mobile-menu-primary (
    color #6B46A8
    text_color #FFFFFF
    text_size 0.25
    bold true
    edges round
)
style mobile-menu-action (
    color #30243F
    text_color #F4ECFF
    text_size 0.23
    edges round
)
style mobile-menu-danger (
    color #4A294F
    text_color #FFEAF1
    text_size 0.27
    edges round
)

block z 0 x 0 y 0 w 100 h 100 color #100C19 name MENU_BACKGROUND
block z 1 x 0 y 98.5 w 100 h 1.5 color #9B6BFF name MENU_ACCENT
text "TRG STUDIO" x 50 y 92 size 6 color #F4ECFF bold true align center
text "CHOOSE AN ACTION" x 50 y 86 size 2.2 color #9B6BFF bold true align center

button style mobile-menu-primary name run label "RUN PROGRAM" x 5 y 73.5 w 43 h 7.5 (
    studio run
)
button style mobile-menu-action name code label "BACK TO CODE" x 52 y 73.5 w 43 h 7.5 (
    studio code
)
button style mobile-menu-action name example label "LOAD EXAMPLE" x 5 y 64.5 w 43 h 7.5 (
    studio example
)
button style mobile-menu-action name import label "IMPORT FILE" x 52 y 64.5 w 43 h 7.5 (
    studio import
)
button style mobile-menu-action name export label "EXPORT SOURCE" x 5 y 55.5 w 43 h 7.5 (
    studio export
)
button style mobile-menu-action name package label "CREATE TRGPACK" x 52 y 55.5 w 43 h 7.5 (
    studio package
)
button style mobile-menu-action name preview label "FULL-SCREEN PREVIEW" x 5 y 46.5 w 43 h 7.5 (
    studio preview
)
button style mobile-menu-action name dictionary label "COMMAND DICTIONARY" x 52 y 46.5 w 43 h 7.5 (
    studio dictionary
)
button style mobile-menu-action name settings label "EDITOR SETTINGS" x 5 y 37.5 w 43 h 7.5 (
    studio settings
)
button style mobile-menu-action name debug label "EXPLAIN LAST ERROR" x 52 y 37.5 w 43 h 7.5 (
    studio debug
)
button style mobile-menu-action name vm_compile label "COMPILE BYTECODE" x 5 y 28.5 w 43 h 7.5 (
    studio vm_compile
)
button style mobile-menu-primary name vm_run label "RUN BYTECODE" x 52 y 28.5 w 43 h 7.5 (
    studio vm_run
)
button style mobile-menu-danger name closemenu label "CLOSE MENU" x 5 y 8 w 90 h 7 (
    studio closemenu
)
