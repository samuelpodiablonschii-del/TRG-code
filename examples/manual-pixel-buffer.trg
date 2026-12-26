add (manual)
add (ui)

pixel_buffer create frame 320 180 #FF101018
pixel_buffer fill frame 0 0 320 180 #FF101018
pixel_buffer fill frame 20 20 80 40 #FFAA55FF
pixel_buffer fill frame 120 20 80 40 #FF33CCAA
pixel_buffer line frame 0 0 319 179 #FFFFFFFF
pixel_buffer line frame 319 0 0 179 #FFFFFFFF
pixel_buffer present frame 10 10 80 45

button "CLEAR" (
    pixel_buffer clear frame #FF101018
)

button "DRAW AGAIN" (
    pixel_buffer fill frame 20 20 80 40 #FFAA55FF
    pixel_buffer fill frame 120 20 80 40 #FF33CCAA
    pixel_buffer line frame 0 0 319 179 #FFFFFFFF
    pixel_buffer line frame 319 0 0 179 #FFFFFFFF
)
