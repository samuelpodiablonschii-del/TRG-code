// UI widget names are optional; explicit name values can be literals or variables.
add (ui)

word ButtonName = "play_button"
word ButtonName2 = "play_button_again"
word PanelName = "main_panel"
word InputName = "username"

button label "Play"

button name ButtonName label "Start"

button name = ButtonName2 label "Start again"

block name PanelName color #303040 x 5 y 5 w 90 h 90

input label "Username" placeholder "Enter a username"

input name InputName label "Account" placeholder "Name"

text name title "TRG Studio"

text "Automatically named text"

