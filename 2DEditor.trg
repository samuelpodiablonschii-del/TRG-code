// TRG Studio — Bouncy Balls-inspired 2D scene editor
// A canvas-first editor with a compact tool rail and an object inspector.
add (ui)

color accent = #9B6BFF
color panel = #171421
word selectedName = ""
word currentColor = "#8B5CF6"
word backgroundColor = "#FFFFFF"
word currentShape = "square"
word renameInput = ""
word addLabel = ""
word widthChange = ""
word heightChange = ""
word moveX = ""
word moveY = ""
word animDx = ""
word animDy = ""
word animTime = ""
list objects
num objectCount = 0
num selectedIndex = 0

// Main workspace
block z 0 x 0 y 0 w 100 h 100 color #111019 name EDITOR_BACKGROUND
block z 1 x 0 y 99 w 100 h 1 color accent name TOP_ACCENT
block z 1 x 0 y 89 w 100 h 9 color #191622 name TOPBAR
text "TRG" x 3 y 95 size 3.4 color #FFFFFF bold true
text "2D EDITOR" x 12 y 94.5 size 2.1 color #BDA7F5 bold true
text "SCENE" x 97 y 94.2 size 1.5 color #A99DBB align right

// Canvas frame and grid
block z 1 x 20 y 30 w 78 h 57 color #282238 edges round name CANVAS_FRAME
block z 2 x 21 y 31 w 76 h 55 color #FFFFFF edges round name CANVAS
block z 3 x 21 y 85.8 w 76 h 0.2 color #D9D4E2 name GRID_TOP
block z 3 x 21 y 31 w 76 h 0.2 color #D9D4E2 name GRID_BOTTOM
block z 3 x 21 y 31 w 0.2 h 55 color #D9D4E2 name GRID_LEFT
block z 3 x 96.8 y 31 w 0.2 h 55 color #D9D4E2 name GRID_RIGHT
block z 3 x 36 y 31 w 0.15 h 55 color #EEEAF3 name GRID_V1
block z 3 x 51 y 31 w 0.15 h 55 color #EEEAF3 name GRID_V2
block z 3 x 66 y 31 w 0.15 h 55 color #EEEAF3 name GRID_V3
block z 3 x 81 y 31 w 0.15 h 55 color #EEEAF3 name GRID_V4
block z 3 x 21 y 74.85 w 76 h 0.15 color #EEEAF3 name GRID_H1
block z 3 x 21 y 63.85 w 76 h 0.15 color #EEEAF3 name GRID_H2
block z 3 x 21 y 52.85 w 76 h 0.15 color #EEEAF3 name GRID_H3
block z 3 x 21 y 41.85 w 76 h 0.15 color #EEEAF3 name GRID_H4

// Left tool rail
block z 1 x 2 y 30 w 16 h 57 color #191622 edges round name TOOL_RAIL
text "TOOLS" x 4 y 84 size 1.4 color #A99DBB bold true
button name tool_select label "SELECT" x 3 y 75 w 14 h 6 color #56368F (
    say "Select an object on the canvas, then drag it to move."
)
button name tool_block label "+ BLOCK" x 3 y 68 w 14 h 6 color #30243F (
    ui create block auto x 45 y 53 w 14 h 12 color currentColor shape square
    push objects last_ui_object
    length objects objectCount
    selectedIndex = objectCount - 1
    get objects selectedIndex selectedName
    set_text object_label selectedName
    set_text object_count objectCount
)
button name tool_circle label "CIRCLE" x 3 y 61 w 14 h 6 color #30243F (
    ui create block auto x 45 y 53 w 12 h 12 color currentColor shape circle
    push objects last_ui_object
    length objects objectCount
    selectedIndex = objectCount - 1
    get objects selectedIndex selectedName
    set_text object_label selectedName
    set_text object_count objectCount
)
button name tool_button label "BUTTON" x 3 y 54 w 14 h 6 color #30243F (
    ask "Button object name:" renameInput
    ask "Button label:" addLabel
    button name renameInput label addLabel x 45 y 56 w 24 h 9 color currentColor ( say "Button clicked" )
    push objects renameInput
    length objects objectCount
    selectedIndex = objectCount - 1
    selectedName = renameInput
    set_text object_label selectedName
    set_text object_count objectCount
)
button name tool_text label "TEXT" x 3 y 47 w 14 h 6 color #30243F (
    ask "Text object name:" renameInput
    ask "Text to display:" addLabel
    text renameInput addLabel x 45 y 65 size 3 color #211A30
    push objects renameInput
    length objects objectCount
    selectedIndex = objectCount - 1
    selectedName = renameInput
    set_text object_label selectedName
    set_text object_count objectCount
)
button name tool_bg label "BG" x 3 y 40 w 14 h 6 color #30243F (
    ask "Canvas background colour (#RRGGBB):" backgroundColor
    ui color CANVAS backgroundColor
)

// Canvas status strip
text object_label "No object selected" x 21 y 28 size 2.1 color #FFFFFF bold true
text object_count "0 OBJECTS" x 97 y 28 size 1.4 color #B8ADC9 align right
text "TAP TO SELECT  •  DRAG TO MOVE" x 21 y 25 size 1.2 color #A99DBB

// Inspector panel
block z 1 x 2 y 3 w 96 h 19 color #191622 edges round name INSPECTOR
text "OBJECT INSPECTOR" x 4 y 20 size 1.5 color #BDA7F5 bold true
button name previous label "‹" x 4 y 12 w 8 h 5 color #30243F (
    if objectCount > 0 (
        selectedIndex = selectedIndex - 1
            if selectedIndex < 0 (
            selectedIndex = objectCount - 1
        )
        get objects selectedIndex selectedName
        set_text object_label selectedName
    )
)
button name next label "›" x 13 y 12 w 8 h 5 color #30243F (
    if objectCount > 0 (
        selectedIndex = selectedIndex + 1
        if selectedIndex >= objectCount (
            selectedIndex = 0
        )
        get objects selectedIndex selectedName
        set_text object_label selectedName
    )
)
button name rename label "NAME" x 22 y 12 w 13 h 5 color #30243F (
    if objectCount > 0 (
        ask "New object name:" renameInput
        ui rename selectedName renameInput
        remove objects selectedIndex
        insert objects selectedIndex renameInput
        selectedName = renameInput
        set_text object_label selectedName
    )
)
button name resize label "SIZE" x 36 y 12 w 12 h 5 color #56368F (
    if objectCount > 0 (
        ask "Width change (+/-):" widthChange
        ask "Height change (+/-):" heightChange
        ui resize selectedName widthChange heightChange
    )
)
button name move label "MOVE" x 49 y 12 w 12 h 5 color #30243F (
    if objectCount > 0 (
        ask "Horizontal movement:" moveX
        ask "Vertical movement:" moveY
        ui move selectedName moveX moveY
    )
)
button name color label "COLOR" x 62 y 12 w 12 h 5 color #30243F (
    if objectCount > 0 (
        if currentColor = "#8B5CF6" ( currentColor = "#3B82F6" )
        else ( if currentColor = "#3B82F6" ( currentColor = "#22C55E" )
        else ( if currentColor = "#22C55E" ( currentColor = "#F59E0B" )
        else ( currentColor = "#8B5CF6" ) ) )
        ui color selectedName currentColor
    )
)
button name shape label "SHAPE" x 75 y 12 w 20 h 5 color #30243F (
    if objectCount > 0 (
        if currentShape = "square" ( currentShape = "circle" )
        else ( if currentShape = "circle" ( currentShape = "triangle" )
        else ( if currentShape = "triangle" ( currentShape = "pentagon" )
        else ( if currentShape = "pentagon" ( currentShape = "hexagon" )
        else ( if currentShape = "hexagon" ( currentShape = "star" )
        else ( currentShape = "square" ) ) ) ) )
        ui shape selectedName currentShape
    )
)

button name duplicate label "DUPLICATE" x 4 y 5 w 18 h 5 color #30243F (
    if objectCount > 0 (
        ui duplicate selectedName auto
        push objects last_ui_object
        length objects objectCount
        selectedIndex = objectCount - 1
        get objects selectedIndex selectedName
        set_text object_label selectedName
        set_text object_count objectCount
    )
)
button name delete label "DELETE" x 23 y 5 w 15 h 5 color #652A45 (
    if objectCount > 0 (
        ui delete selectedName
        remove objects selectedIndex
        length objects objectCount
        if objectCount > 0 (
            if selectedIndex >= objectCount ( selectedIndex = objectCount - 1 )
            get objects selectedIndex selectedName
            set_text object_label selectedName
        )
        else (
            selectedName = ""
            set_text object_label "No object selected"
        )
        set_text object_count objectCount
    )
)
button name animate label "ANIMATE" x 39 y 5 w 16 h 5 color #30243F (
    if objectCount > 0 (
        ask "Animation X movement:" animDx
        ask "Animation Y movement:" animDy
        ask "Animation duration (seconds):" animTime
        animate selectedName x animDx y animDy fps 60 time animTime
    )
)
button name copy_code label "COPY CODE" x 56 y 5 w 17 h 5 color #56368F (
    say "Select an object and use its creation command in your TRG project."
)
button name exit label "CODE" x 74 y 5 w 21 h 5 color #652A45 (
    studio code
)

// Starter object
ui create block auto x 45 y 53 w 14 h 12 color accent shape square
push objects last_ui_object
length objects objectCount
selectedIndex = 0
get objects selectedIndex selectedName
set_text object_label selectedName
set_text object_count objectCount
