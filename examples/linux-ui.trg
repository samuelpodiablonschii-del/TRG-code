add (ui)

text heading "Linux TRG window" x 8 y 88 size 6 color "#FFFFFF"
text instructions "This window is rendered natively with SDL2." x 8 y 78 size 2.8 color "#C6A9F2"
text instructions2 "Resize the window, then click the button." x 8 y 72 size 2.8 color "#C6A9F2"

button name demo_button label "Click me" x 8 y 12 w 28 h 10 color "#7043BE" (
    say "The Linux UI button works."
)
