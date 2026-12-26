// Manual + UI pixel-buffer game.
// No button, text, block, window, or other high-level UI widgets.
// All visuals are ARGB32 pixels; pointer input comes from the native UI backend.

add (manual)
add (ui)

num screen_w = 320
num screen_h = 180
word page = "menu"

num player_x = 160
num player_y = 90
num player_vx = 0
num player_vy = 0
num player_size = 8
num gravity = 0.18
num bounce = 0.82

num pointer_x_px = 0
num pointer_y_px = 0
num pointer_was_down = 0
num dragging = 0
num drag_start_x = 0
num drag_start_y = 0
num previous_down = 0
num px = 0
num py = 0
num launch_x = 0
num launch_y = 0
num frame = 0
num ball_left = 0
num ball_top = 0
num ball_diameter = 16

pixel_buffer create frame 320 180 #FF101522
pixel_buffer create back 320 180 #FF101522
pixel_buffer present frame 0 21.875 100 56.25

// Native pointer coordinates are percentages; convert to buffer pixels.
// The repeating task is the frame loop. Rendering and hit-testing are manual.
every 16ms (
    px = pointer_x * 3.2
    py = (78.125 - pointer_y) * 3.2

    if page = "menu" (
        pixel_buffer clear back #FF101522
        // Title panel and manually rasterized lettering bars.
        pixel_buffer fill back 48 22 224 34 #FF202D46
        pixel_buffer text back 70 30 2 #FFFFFFFF "TRG GAME"
        pixel_buffer fill back 70 34 180 3 #FF8A65FF
        pixel_buffer fill back 70 42 110 3 #FFFFFFFF
        // PLAY button.
        pixel_buffer fill back 105 82 110 30 #FF7655E8
        pixel_buffer text back 124 94 2 #FFFFFFFF "PLAY"
        // SHOP button.
        pixel_buffer fill back 105 122 110 24 #FF246B79
        pixel_buffer text back 135 130 2 #FFFFFFFF "SHOP"

        if pointer_pressed = "press" (
                if px >= 105 and px <= 215 and py >= 82 and py <= 112 (
                    page = "game"
                )
                if px >= 105 and px <= 215 and py >= 122 and py <= 146 (
                    page = "shop"
                )
        )
    )

    if page = "shop" (
        pixel_buffer clear back #FF101522
        pixel_buffer fill back 24 18 272 144 #FF202D46
        pixel_buffer fill back 48 36 224 5 #FFFFC857
        pixel_buffer fill back 48 55 224 2 #FF64748B
        pixel_buffer fill back 48 70 150 3 #FFFFFFFF
        pixel_buffer fill back 48 84 190 3 #FFFFFFFF
        pixel_buffer fill back 48 98 120 3 #FFFFFFFF
        // BACK control.
        pixel_buffer fill back 24 130 82 24 #FF246B79
        pixel_buffer text back 43 138 2 #FFFFFFFF "BACK"
        if pointer_down = "press" (
            if pointer_was_down = 0 (
                if px >= 24 and px <= 106 and py >= 130 and py <= 154 (
                    page = "menu"
                )
            )
        )
    )

    if page = "game" (
        if pointer_down = "press" (
            if dragging = 0 (
                if px >= player_x - player_size and px <= player_x + player_size and py >= player_y - player_size and py <= player_y + player_size (
                    dragging = 1
                    drag_start_x = px
                    drag_start_y = py
                    player_vx = 0
                    player_vy = 0
                )
            )
            if dragging = 1 (
                player_x = px
                player_y = py
            )
        )

        if pointer_down = "released" (
            if dragging = 1 (
                launch_x = drag_start_x - px
                launch_y = drag_start_y - py
                player_vx = launch_x * 0.12
                player_vy = launch_y * 0.12
                dragging = 0
            )
        )

        if dragging = 0 (
            player_vy = player_vy + gravity
            player_x = player_x + player_vx
            player_y = player_y + player_vy

            if player_x < player_size (
                player_x = player_size
                player_vx = player_vx * -bounce
            )
            if player_x > 320 - player_size (
                player_x = 320 - player_size
                player_vx = player_vx * -bounce
            )
            if player_y < player_size (
                player_y = player_size
                player_vy = player_vy * -bounce
            )
            if player_y > 180 - player_size (
                player_y = 180 - player_size
                player_vy = player_vy * -bounce
            )
        )

        pixel_buffer clear back #FF101522
        // Arena border and launch guide.
        pixel_buffer fill back 0 0 320 3 #FF8A65FF
        pixel_buffer fill back 0 177 320 3 #FF8A65FF
        pixel_buffer fill back 0 0 3 180 #FF8A65FF
        pixel_buffer fill back 317 0 3 180 #FF8A65FF
        pixel_buffer fill back 12 12 48 18 #FF202D46
        pixel_buffer fill back 22 19 28 3 #FFFFFFFF
        // Player rendered as a pixel-art square, not a UI widget.
        ball_left = player_x - player_size
        ball_top = player_y - player_size
        ball_diameter = player_size * 2
        pixel_buffer circle back player_x player_y player_size #FFFFC857
        if dragging = 1 (
            pixel_buffer line back drag_start_x drag_start_y player_x player_y #FF8A65FF
        )
        // MENU hit area is drawn directly into the buffer.
        pixel_buffer fill back 12 148 62 22 #FF246B79
        pixel_buffer text back 27 155 2 #FFFFFFFF "MENU"
        if pointer_down = "press" (
            if pointer_was_down = 0 (
                if px >= 12 and px <= 74 and py >= 148 and py <= 170 (
                    page = "menu"
                    dragging = 0
                )
            )
        )
    )

    pixel_buffer swap frame back
    pixel_buffer present frame 0 21.875 100 56.25

    if pointer_down = "press" (
        pointer_was_down = 1
    )
    if pointer_down = "released" (
        pointer_was_down = 0
    )
)
