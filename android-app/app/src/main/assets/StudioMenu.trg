// TRG Studio — redesigned workspace menu
add (ui)

block z 0 x 0 y 0 w 100 h 100 color #100C19 name MENU_BACKGROUND
block z 1 x 0 y 98.8 w 100 h 1.2 color #9B6BFF name MENU_ACCENT
block z 1 x 3 y 13 w 94 h 70 color #171222 edges round name MENU_PANEL
text "TRG STUDIO" x 6 y 92 size 4.7 color #F4ECFF bold true
text "YOUR DEVELOPMENT WORKSPACE" x 6 y 87 size 1.9 color #9B6BFF bold true
text "Choose an action" x 94 y 87 size 1.8 color #A99ABD align right

button name run label "RUN PROGRAM" x 5 y 70.5 w 43 h 8.5 color #6B46A8 text_size 0.28 (
    studio run
)
button name open_2d label "2D EDITOR" x 52 y 70.5 w 43 h 8.5 color #30243F text_size 0.28 (
    studio 2d
)
button name open_3d label "3D EDITOR" x 5 y 60.5 w 43 h 8.5 color #30243F text_size 0.28 (
    studio 3d
)
button name code label "BACK TO CODE" x 52 y 60.5 w 43 h 8.5 color #30243F text_size 0.28 (
    studio code
)
button name example label "LOAD EXAMPLE" x 5 y 50.5 w 43 h 8.5 color #30243F text_size 0.28 (
    studio example
)
button name import label "IMPORT FILE / MEDIA" x 52 y 50.5 w 43 h 8.5 color #30243F text_size 0.22 (
    studio import
)
button name export label "EXPORT SOURCE" x 5 y 40.5 w 43 h 8.5 color #30243F text_size 0.25 (
    studio export
)
button name package label "CREATE TRGPACK" x 52 y 40.5 w 43 h 8.5 color #30243F text_size 0.25 (
    studio package
)
button name preview label "FULL-SCREEN PREVIEW" x 5 y 30.5 w 43 h 8.5 color #30243F text_size 0.22 (
    studio preview
)
button name dictionary label "COMMAND DICTIONARY" x 52 y 30.5 w 43 h 8.5 color #30243F text_size 0.22 (
    studio dictionary
)
button name settings label "EDITOR SETTINGS" x 5 y 20.5 w 43 h 8.5 color #30243F text_size 0.25 (
    studio settings
)
button name debug label "EXPLAIN LAST ERROR" x 52 y 20.5 w 43 h 8.5 color #30243F text_size 0.22 (
    studio debug
)
button name vm_compile label "COMPILE BYTECODE" x 5 y 10.5 w 43 h 7.5 color #30243F text_size 0.22 (
    studio vm_compile
)
button name vm_run label "RUN BYTECODE" x 52 y 10.5 w 43 h 7.5 color #6B46A8 text_size 0.22 (
    studio vm_run
)
button name closemenu label "CLOSE MENU" x 5 y 2 w 90 h 6 color #4A294F text_size 0.26 (
    studio closemenu
)
