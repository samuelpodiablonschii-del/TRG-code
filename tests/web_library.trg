add (web)

page "TRG Web Simple API"
theme light
description "TRG Web regression test."
navbar "TRG" "https://TRG-official.vercel.app"
badge "NEW"
hero "Build something better"
text "Responsive pages with short commands."
row
  card "Fast" "Quick development."
  card "Simple" "Easy syntax."
button "Continue" "Button clicked"
link "TRG website" "https://TRG-official.vercel.app"
input "username" "Enter a username"
note "Informational callout."
quote "A quotation."
bullet "A list item."
progress 75
accent "#7043BE"
background "#F5F3FB"
divider
spacer 12
footer "Built with TRG."
show

web_page "Legacy compatibility"
web_theme dark
web_badge "OLD API"
web_heading "Legacy commands still work"
web_text "The web_ command names remain supported."
web_grid 2
web_card "Legacy card" "Still works."
web_card "Another card" "Still works."
web_grid_end
web_link "TRG website" "https://TRG-official.vercel.app"
web_input "email" "Enter email"
web_button "Submit" "Submitted"
web_divider
web_spacer 10
web_style h1 color "#C4A7FF"
web_show

say "TRG_WEB_LIBRARY_PASSED"
