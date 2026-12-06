// TRG button styles and automatic layout
add (ui)
add (style)

style my-style
(
    label "Styled button"
    x 7
    color "#FFFFFF"
    text_color "#202020"
    width 28
    height 10
)

button style my-style

// No name, label, position, or code block required:
button

button name action_button label "Run action" x 7 y 65
(
    say "The named button was clicked."
)
