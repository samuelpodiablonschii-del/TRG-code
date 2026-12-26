// A tiny game: menu, shop, drag-launched player, and invisible edge walls.
add (game)

// Creates four invisible solid walls at the canvas edges.
game walls

// Create the game screen while visible so its player can be registered.
group game visible true (
    text game_title "DRAG THE PLAYER TO LAUNCH" x 25 y 92 size 2.5 color #FFFFFF
    block name player x 46 y 45 w 8 h 8 color #9B5CFF shape circle
    game player player drag

    button name game_menu label "MENU" x 5 y 88 w 18 h 8 color #302044 (
        hide game
        show menu
    )
)
hide game

group shop visible false (
    text shop_title "SHOP" x 44 y 78 size 5 color #FFFFFF
    text shop_info "Your items will appear here." x 25 y 60 size 2.5 color #C8B8E8
    button name shop_back label "BACK" x 5 y 5 w 20 h 9 color #7043BE (
        hide shop
        show menu
    )
)

group menu visible true (
    text menu_title "MY FIRST GAME" x 35 y 78 size 4 color #FFFFFF

    // Bottom-middle: opens the game.
    button name play label "PLAY" x 35 y 5 w 30 h 11 color #7043BE (
        hide menu
        show game
    )

    // Middle-left: opens the shop.
    button name shop_button label "SHOP" x 5 y 45 w 20 h 11 color #302044 (
        hide menu
        show shop
    )
)
