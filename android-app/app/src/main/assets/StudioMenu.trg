// TRG Studio — full-screen workspace menu.
add (ui)

color menu_bg = #100C19
color menu_panel = #30243F
color menu_accent = #9B6BFF
block z 0 x 0 y 0 w 100 h 100 color menu_bg name MENU_BACKGROUND
block z 1 x 0 y 98.8 w 100 h 1.2 color menu_accent name MENU_ACCENT
text "TRG STUDIO" x 6 y 92 size 4.7 color #F4ECFF bold true
text "YOUR DEVELOPMENT WORKSPACE" x 6 y 87 size 1.9 color menu_accent bold true
text "Choose an action" x 94 y 87 size 1.8 color #A99ABD align right

button name run label "RUN PROGRAM" x 5 y 70.5 w 43 h 8.5 color #6B46A8 text_color #FFFFFF text_size 2.5
button name code label "BACK TO CODE" x 52 y 70.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.3
button name example label "LOAD EXAMPLE" x 5 y 60.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.3
button name import label "IMPORT FILE / MEDIA" x 52 y 60.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.2
button name export label "EXPORT SOURCE" x 5 y 50.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.3
button name package label "CREATE TRGPACK" x 52 y 50.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.3
button name preview label "FULL-SCREEN PREVIEW" x 5 y 40.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.1
button name dictionary label "COMMAND DICTIONARY" x 52 y 40.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.1
button name settings label "EDITOR SETTINGS" x 5 y 30.5 w 43 h 8.5 color menu_panel text_color #F4ECFF text_size 2.3
button name debug label "DEBUG CODE" x 52 y 30.5 w 43 h 8.5 color #6B46A8 text_color #FFFFFF text_size 2.3
button name vm_compile label "COMPILE BYTECODE" x 5 y 20.5 w 43 h 7.5 color menu_panel text_color #F4ECFF text_size 2.1
button name vm_run label "RUN BYTECODE" x 52 y 20.5 w 43 h 7.5 color #6B46A8 text_color #FFFFFF text_size 2.3
button name closemenu label "CLOSE MENU" x 5 y 2 w 90 h 6 color #4A294F text_color #FFEAF1 text_size 2.3
