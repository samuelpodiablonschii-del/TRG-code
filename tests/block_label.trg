add (ui)
add (style)

style named_block_style (
    label "Styled block"
    background #303040
)

block name play label "play" x 10 y 10 w 30 h 12 color #7043BE
block name styled x 10 y 30 w 30 h 12 color #303040
style apply styled named_block_style
ui create block created x 2 y 2 w 12 h 8 color #505060 label "Created"

play label "Play again"

if error_count == 0 (
    say "TRG_BLOCK_LABEL_PASSED"
)
