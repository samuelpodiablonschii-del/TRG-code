// Manual pixel-buffer regression test.
add (ui)
add (manual)

pixel_buffer create surface 16 16 #FF000000
pixel_buffer address surface 3 2 address
if address = 35 (
    pixel_buffer write surface address 0xFFFF0000
)
pixel_buffer read surface 35 first_pixel
if first_pixel = 4294901760 (
    say "TRG_PIXEL_BUFFER_LINEAR_ACCESS_PASSED"
)
else (
    say "ERROR pixel_buffer linear address read/write failed"
)

pixel_buffer set surface 4 5 #FF00FF00
pixel_buffer get surface 4 5 green_pixel
if green_pixel = 4278255360 (
    say "TRG_PIXEL_BUFFER_COORDINATE_ACCESS_PASSED"
)
else (
    say "ERROR pixel_buffer coordinate access failed"
)

pixel_buffer fill surface 8 8 2 2 #FF0000FF
pixel_buffer get surface 9 9 blue_pixel
if blue_pixel = 4278190335 (
    say "TRG_PIXEL_BUFFER_FILL_PASSED"
)
else (
    say "ERROR pixel_buffer fill failed"
)

pixel_buffer line surface 0 0 15 15 #FFFFFFFF
pixel_buffer get surface 10 10 line_pixel
if line_pixel = 4294967295 (
    say "TRG_PIXEL_BUFFER_LINE_PASSED"
)
else (
    say "ERROR pixel_buffer line failed"
)

pixel_buffer row surface 3 row_address
if row_address = 48 (
    say "TRG_PIXEL_BUFFER_ROW_ADDRESS_PASSED"
)
else (
    say "ERROR pixel_buffer row address failed"
)

pixel_buffer present surface 5 5 90 90
pixel_buffer hide surface
pixel_buffer show surface
pixel_buffer clear surface #00000000
pixel_buffer get surface 0 0 transparent_pixel
if transparent_pixel = 0 (
    say "TRG_PIXEL_BUFFER_CLEAR_PASSED"
)
else (
    say "ERROR pixel_buffer clear failed"
)

say "TRG_PIXEL_BUFFER_PASSED"
