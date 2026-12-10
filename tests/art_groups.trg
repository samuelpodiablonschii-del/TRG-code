add (ui)
add (style)
add (art)

group lebleb (
    block name panel x 5 y 5 w 50 h 30 color #20243AFF radius 3
    text title "Grouped UI" x 10 y 15 size 5 color #FFFFFFFF
)

art rocket = create star x 10vw y 20vh w 8vw h 8vh color #33AAFFFF
animate lebleb x 10 y 5
animate rocket x 40 y 10 fps 60 time 2s

say "TRG_ART_GROUPS_PASSED"
