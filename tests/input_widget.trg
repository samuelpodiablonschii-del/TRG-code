add (ui)

input set username label "Your name" placeholder "Type here" value "Guest" x 10 y 20 w 45 h 9 size 3 color #20202A background #FFFFFFFF
block name decoration label "★" x 10 y 20 w 45 h 9 color #7043BE noclip true
decoration noclip false
decoration noclip true

word existing_name = "Pre-filled"
input set existing_name label "Existing value" placeholder "Type here" x 10 y 8 w 45 h 9
say existing_name

say username
say "TRG_INPUT_WIDGET_PASSED"
