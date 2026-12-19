// TRG Studio — full-screen portrait workspace menu.
add (ui)

block z 0 x 0 y 0 w 100 h 100 color #100C19 name MENU_BACKGROUND
block z 1 x 0 y 98.5 w 100 h 1.5 color #9B6BFF name MENU_ACCENT
text "TRG STUDIO" x 50 y 92 size 6 color #F4ECFF bold true align center
text "DEVELOPMENT WORKSPACE" x 50 y 86 size 2.2 color #9B6BFF bold true align center

button name run label "RUN PROGRAM" x 5 y 74 w 43 h 8 color #6B46A8 text_color #FFFFFF text_size 2.5
button name code label "BACK TO CODE" x 52 y 74 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.3
button name example label "LOAD EXAMPLE" x 5 y 64 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.3
button name import label "IMPORT FILE" x 52 y 64 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.3
button name export label "EXPORT SOURCE" x 5 y 54 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.3
button name package label "CREATE TRGPACK" x 52 y 54 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.3
button name preview label "FULL-SCREEN PREVIEW" x 5 y 44 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.1
button name dictionary label "COMMAND DICTIONARY" x 52 y 44 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.1
button name settings label "EDITOR SETTINGS" x 5 y 34 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.3
button name debug label "DEBUG CODE" x 52 y 34 w 43 h 8 color #6B46A8 text_color #FFFFFF text_size 2.3
button name vm_compile label "COMPILE BYTECODE" x 5 y 24 w 43 h 8 color #30243F text_color #F4ECFF text_size 2.1
button name vm_run label "RUN BYTECODE" x 52 y 24 w 43 h 8 color #6B46A8 text_color #FFFFFF text_size 2.3
button name closemenu label "CLOSE MENU" x 5 y 8 w 90 h 8 color #4A294F text_color #FFEAF1 text_size 2.3
