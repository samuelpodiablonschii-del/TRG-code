// TRG Studio — redesigned workspace menu (portrait layout)
add (ui)

block z 0 x 0 y 0 w 100 h 100 color #100C19 name MENU_BACKGROUND
block z 1 x 0 y 98.5 w 100 h 1.5 color #9B6BFF name MENU_ACCENT
text "TRG STUDIO" x 50 y 92 size 6 color #F4ECFF bold true align center
text "CHOOSE AN ACTION" x 50 y 86 size 2.2 color #9B6BFF bold true align center

button name run label "RUN PROGRAM" x 5 y 73.5 w 43 h 7.5 color #6B46A8 text_size 0.25 (
    studio run
)
button name open_2d label "2D EDITOR" x 52 y 73.5 w 43 h 7.5 color #30243F text_size 0.25 (
    studio 2d
)
button name open_3d label "3D EDITOR" x 5 y 64.5 w 43 h 7.5 color #30243F text_size 0.25 (
    studio 3d
)
button name code label "BACK TO CODE" x 52 y 64.5 w 43 h 7.5 color #30243F text_size 0.24 (
    studio code
)
button name example label "LOAD EXAMPLE" x 5 y 55.5 w 43 h 7.5 color #30243F text_size 0.23 (
    studio example
)
button name import label "IMPORT FILE" x 52 y 55.5 w 43 h 7.5 color #30243F text_size 0.25 (
    studio import
)
button name export label "EXPORT SOURCE" x 5 y 46.5 w 43 h 7.5 color #30243F text_size 0.23 (
    studio export
)
button name package label "CREATE TRGPACK" x 52 y 46.5 w 43 h 7.5 color #30243F text_size 0.21 (
    studio package
)
button name preview label "FULL-SCREEN PREVIEW" x 5 y 37.5 w 43 h 7.5 color #30243F text_size 0.19 (
    studio preview
)
button name dictionary label "COMMAND DICTIONARY" x 52 y 37.5 w 43 h 7.5 color #30243F text_size 0.18 (
    studio dictionary
)
button name settings label "EDITOR SETTINGS" x 5 y 28.5 w 43 h 7.5 color #30243F text_size 0.22 (
    studio settings
)
button name debug label "EXPLAIN LAST ERROR" x 52 y 28.5 w 43 h 7.5 color #30243F text_size 0.19 (
    studio debug
)
button name vm_compile label "COMPILE BYTECODE" x 5 y 19.5 w 43 h 7.5 color #30243F text_size 0.19 (
    studio vm_compile
)
button name vm_run label "RUN BYTECODE" x 52 y 19.5 w 43 h 7.5 color #6B46A8 text_size 0.21 (
    studio vm_run
)
button name closemenu label "CLOSE MENU" x 5 y 8 w 90 h 7 color #4A294F text_size 0.27 (
    studio closemenu
)
