add (ui)
add (style)
add (art)
add (controls)

style neon (
    background #14304AFF
    text #FFFFFFFF
    gradient #2678FFFF
    shadow #2678FFFF
    shadow_blur 8
    shadow_y 2
)

group lebleb (
    block name panel x 5 y 5 w 50 h 30 color #20243AFF radius 3 grid 4 grid_color #FFFFFF18
    text title "Grouped UI" x 10 y 15 size 5 color #FFFFFFFF
    button name launch label "Launch" style neon x 10 y 45 w 30 h 12
)

art rocket = create rocket x 10vw y 20vh w 8vw h 8vh color #33AAFFFF
rocket.rotation = 15
rocket.opacity = 0.9
animate lebleb x 10 y 5
animate rocket x 40 y 10 fps 60 time 2s
particle rocket_trail 15 25 #55CCFFFF 0.4 1.5 2
joystick movement x 12vw y 20vh size 18s

say "TRG_ART_GROUPS_PASSED"
