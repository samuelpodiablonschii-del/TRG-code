#pragma once

// Built-in TRG Studio visual editors. Compiled into mobile and desktop builds.
namespace trg_builtin {
inline constexpr const char* editor2D = R"TRGEDITOR2D(// TRG Studio — Bouncy Balls-inspired 2D scene editor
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
)TRGEDITOR2D";
inline constexpr const char* editor3D = R"TRGEDITOR3D(// TRG Studio — mobile 3D editor, styled after the supplied reference
add (ui)
add (3d)

color accent = #9B55FF
color background = #100B1C
color panel = #1B142B
color panelLight = #2B1D40
word selectedName = "Cube"
word currentColor = "#8B42F5"
word currentTexture = "smooth"
word renameInput = ""
word editValue = ""
num posX = 0
num posY = 0
num posZ = 0
num scaleX = 1
num scaleY = 1
num scaleZ = 1
list objects
num objectCount = 1
num selectedIndex = 0

// Default scene: a selected cube, ready to edit.
3d box Cube x 0 y 0 z 0 w 2 h 2 d 2 color #8B42F5
push objects "Cube"

// App header.
block z 0 x 0 y 0 w 100 h 100 color #100B1C name ENGINE_BACKGROUND
block z 1 x 0 y 93.8 w 100 h 6.2 color #171027 name ENGINE_TITLEBAR
text "TRG ENGINE" x 15 y 95.85 size 2.55 color #F8F3FF bold true
button name engine_menu label "☰" x 90 y 94.2 w 8 h 4.7 color #171027 text_color #A65BFF (
    say "TRG ENGINE menu: use Save, Load, Reset or Code from the toolbar."
)

// Main action toolbar.
block z 1 x 0 y 87.5 w 100 h 6.3 color #130D20 name TOOLBAR_BACKGROUND
button name select_tool label "➤  Select" x 2 y 88.2 w 20 h 4.7 color #6630B5 (
    say "Select an object in the viewport. Drag it to move it."
)
button name reset_view label "⟳  Reset" x 23 y 88.2 w 19 h 4.7 color #302044 (
    say "Camera reset to its starting position."
)
button name save_scene label "▣  Save" x 43 y 88.2 w 18 h 4.7 color #302044 (
    3d save "scene.trgscene"
    say "Scene saved."
)
button name load_scene label "▰  Load" x 62 y 88.2 w 18 h 4.7 color #302044 (
    3d load "scene.trgscene"
    if objectCount > 0 (
        selectedIndex = 0
        get objects selectedIndex selectedName
        set_text model_label selectedName
        set_text rename_value selectedName
        set_text pos_x_value posX
        set_text pos_y_value posY
        set_text pos_z_value posZ
        set_text scale_x_value scaleX
        set_text scale_y_value scaleY
        set_text scale_z_value scaleZ
        if currentColor = "#8B42F5" ( set_text material_value "●  Purple" )
        else ( if currentColor = "#438FF5" ( set_text material_value "●  Blue" )
        else ( if currentColor = "#E2A34D" ( set_text material_value "●  Gold" )
        else ( set_text material_value "●  Green" ) ) )
    )
    say "Scene loaded."
)
button name code label "‹/›  Code" x 81 y 88.2 w 17 h 4.7 color #302044 (
    studio code
)

// Large, uncluttered perspective viewport.
block z 1 x 0.6 y 52.7 w 98.8 h 34.2 color #0C0915 edges round name VIEWPORT_PANEL
// Perspective floor grid and axis gizmo are rendered by the native Android viewport.

// Hierarchy / inspector navigation tabs.
block z 1 x 0 y 46.9 w 100 h 5.4 color #160F23 name EDITOR_TABS
button name tab_hierarchy label "▰  Hierarchy" x 1.5 y 47.1 w 48 h 4.7 color #281B3A (
    set_color tab_hierarchy #572A9B
    set_color tab_inspector #281B3A
    hide INSPECTOR_CARD
    show HIERARCHY_CARD
)
button name tab_inspector label "⚙  Inspector" x 50.5 y 47.1 w 48 h 4.7 color #572A9B (
    set_color tab_hierarchy #281B3A
    set_color tab_inspector #572A9B
    hide HIERARCHY_CARD
    show INSPECTOR_CARD
)

// Inspector card, matching the reference's compact stacked form.
block z 1 x 0.7 y 20.5 w 98.6 h 26.1 color #191226 edges round name INSPECTOR_CARD
text "◆" x 5 y 42.7 size 3.0 color #A65BFF
text model_label "Cube (Selected)" x 14 y 42.7 size 1.8 color #F5EEFF bold true
button name hierarchy_item label " " x 4 y 40.4 w 92 h 5.1 color #191226 opacity 0 (
    if objectCount > 0 (
        selectedIndex = selectedIndex + 1
        if selectedIndex >= objectCount ( selectedIndex = 0 )
        get objects selectedIndex selectedName
        set_text model_label selectedName
        set_text rename_value selectedName
    )
)
block z 2 x 4 y 40.78 w 92 h 0.12 color #342447 name INSPECTOR_DIVIDER

text "Name" x 4 y 37.7 size 1.35 color #D8CBEA
block z 2 x 28 y 35.6 w 68 h 3.9 color #2B203D edges round name NAME_FIELD
text rename_value "Cube" x 31 y 37 size 1.25 color #F1E9FF
button name rename_action label " " x 28 y 35.6 w 68 h 3.9 color #2B203D opacity 0 (
    if objectCount > 0 (
        ask "Object name:" renameInput
        3d rename selectedName renameInput
        remove objects selectedIndex
        insert objects selectedIndex renameInput
        selectedName = renameInput
        set_text model_label selectedName
        set_text rename_value selectedName
    )
)

text "Position" x 4 y 32.8 size 1.3 color #D8CBEA
block z 2 x 28 y 31.3 w 21 h 3.6 color #2B203D edges round name POS_X_FIELD
text pos_x_value "0.00" x 30 y 32.4 size 1.2 color #F1E9FF
button name pos_x label " " x 28 y 31.3 w 21 h 3.6 color #2B203D opacity 0 (
    if objectCount > 0 (
        ask "New X position:" editValue
        3d move selectedName editValue-posX 0 0
        posX = editValue
        set_text pos_x_value posX
    )
)
block z 2 x 51 y 31.3 w 21 h 3.6 color #2B203D edges round name POS_Y_FIELD
text pos_y_value "0.00" x 53 y 32.4 size 1.2 color #F1E9FF
button name pos_y label " " x 51 y 31.3 w 21 h 3.6 color #2B203D opacity 0 (
    if objectCount > 0 (
        ask "New Y position:" editValue
        3d move selectedName 0 editValue-posY 0
        posY = editValue
        set_text pos_y_value posY
    )
)
block z 2 x 74 y 31.3 w 22 h 3.6 color #2B203D edges round name POS_Z_FIELD
text pos_z_value "0.00" x 76 y 32.4 size 1.2 color #F1E9FF
button name pos_z label " " x 74 y 31.3 w 22 h 3.6 color #2B203D opacity 0 (
    if objectCount > 0 (
        ask "New Z position:" editValue
        3d move selectedName 0 0 editValue-posZ
        posZ = editValue
        set_text pos_z_value posZ
    )
)

text "Scale" x 4 y 28.2 size 1.3 color #D8CBEA
block z 2 x 28 y 26.7 w 21 h 3.6 color #2B203D edges round name SCALE_X_FIELD
text scale_x_value "1.00" x 30 y 27.8 size 1.2 color #F1E9FF
button name scale_x label " " x 28 y 26.7 w 21 h 3.6 color #2B203D opacity 0 (
    if objectCount > 0 (
        ask "New X scale (positive value):" editValue
        3d scale selectedName editValue/scaleX 1 1
        scaleX = editValue
        set_text scale_x_value scaleX
    )
)
block z 2 x 51 y 26.7 w 21 h 3.6 color #2B203D edges round name SCALE_Y_FIELD
text scale_y_value "1.00" x 53 y 27.8 size 1.2 color #F1E9FF
button name scale_y label " " x 51 y 26.7 w 21 h 3.6 color #2B203D opacity 0 (
    if objectCount > 0 (
        ask "New Y scale (positive value):" editValue
        3d scale selectedName 1 editValue/scaleY 1
        scaleY = editValue
        set_text scale_y_value scaleY
    )
)
block z 2 x 74 y 26.7 w 22 h 3.6 color #2B203D edges round name SCALE_Z_FIELD
text scale_z_value "1.00" x 76 y 27.8 size 1.2 color #F1E9FF
button name scale_z label " " x 74 y 26.7 w 22 h 3.6 color #2B203D opacity 0 (
    if objectCount > 0 (
        ask "New Z scale (positive value):" editValue
        3d scale selectedName 1 1 editValue/scaleZ
        scaleZ = editValue
        set_text scale_z_value scaleZ
    )
)

text "Material" x 4 y 23.5 size 1.3 color #D8CBEA
block z 2 x 28 y 21.9 w 68 h 3.8 color #2B203D edges round name MATERIAL_FIELD
text material_value "●  Purple" x 32 y 23.2 size 1.2 color #DCCEFF
button name material label "▾" x 89 y 21.9 w 7 h 3.8 color #39264F (
    if objectCount > 0 (
        if currentColor = "#8B42F5" ( currentColor = "#438FF5" )
        else ( if currentColor = "#438FF5" ( currentColor = "#E2A34D" )
        else ( if currentColor = "#E2A34D" ( currentColor = "#58B985" )
        else ( currentColor = "#8B42F5" ) ) )
        3d color selectedName currentColor
        if currentColor = "#8B42F5" ( set_text material_value "●  Purple" )
        else ( if currentColor = "#438FF5" ( set_text material_value "●  Blue" )
        else ( if currentColor = "#E2A34D" ( set_text material_value "●  Gold" )
        else ( set_text material_value "●  Green" ) ) )
    )
)

// Hierarchy view: shown when the Hierarchy tab is selected.
block z 1 x 0.7 y 20.5 w 98.6 h 26.1 color #191226 edges round name HIERARCHY_CARD
text "◆" x 4 y 42.7 size 2.4 color #A65BFF
text "SCENE HIERARCHY" x 10 y 42.7 size 1.7 color #F5EEFF bold true
block z 2 x 4 y 40.78 w 92 h 0.12 color #342447 name HIERARCHY_DIVIDER
text "Selected object" x 4 y 37.7 size 1.35 color #D8CBEA
block z 2 x 4 y 30.8 w 92 h 5.2 color #2B203D edges round name HIERARCHY_SELECTED_ROW
text hierarchy_selected selectedName x 8 y 32.9 size 1.6 color #F1E9FF bold true
button name hierarchy_select label "Select next object  ›" x 4 y 23.8 w 92 h 5.2 color #56368F (
    if objectCount > 0 (
        selectedIndex = selectedIndex + 1
        if selectedIndex >= objectCount ( selectedIndex = 0 )
        get objects selectedIndex selectedName
        set_text hierarchy_selected selectedName
        set_text model_label selectedName
        set_text rename_value selectedName
    )
)
hide HIERARCHY_CARD

// Asset browser dock.
block z 1 x 0.7 y 0.6 w 98.6 h 19.2 color #191226 edges round name ASSET_BROWSER
text "◆" x 4 y 16.8 size 2.0 color #A65BFF
text "Asset Browser" x 11 y 16.8 size 1.45 color #F4ECFF bold true
button name asset_more label "›" x 91.5 y 15.3 w 6 h 3.2 color #191226 text_color #A65BFF (
    say "The Asset Browser contains the built-in scene primitives."
)

block z 2 x 3 y 2.8 w 17.5 h 12.2 color #302044 edges round name ASSET_BOX_CARD
block z 2 x 22 y 2.8 w 17.5 h 12.2 color #302044 edges round name ASSET_SPHERE_CARD
block z 2 x 41 y 2.8 w 17.5 h 12.2 color #302044 edges round name ASSET_CAMERA_CARD
block z 2 x 60 y 2.8 w 17.5 h 12.2 color #302044 edges round name ASSET_SPAWN_CARD
block z 2 x 79 y 2.8 w 18 h 12.2 color #302044 edges round name ASSET_PLANE_CARD
text asset_box_icon "◆" x 11.75 y 7.5 size 5.0 color #A65BFF align center
text asset_sphere_icon "●" x 30.75 y 7.5 size 5.0 color #A65BFF align center
text asset_camera_icon "◉" x 49.75 y 7.5 size 5.0 color #D5D3E2 align center
text asset_spawn_icon "▶" x 68.75 y 7.5 size 5.0 color #58C78D align center
text asset_plane_icon "◇" x 88 y 7.5 size 5.0 color #D5D3E2 align center
text asset_box_label "Box" x 11.75 y 3.6 size 1.7 color #F4ECFF align center
text asset_sphere_label "Sphere" x 30.75 y 3.6 size 1.7 color #F4ECFF align center
text asset_camera_label "Camera" x 49.75 y 3.6 size 1.7 color #F4ECFF align center
text asset_spawn_label "Spawn" x 68.75 y 3.6 size 1.7 color #F4ECFF align center
text asset_plane_label "Plane" x 88 y 3.6 size 1.7 color #F4ECFF align center

button name asset_box label " " x 3 y 2.8 w 17.5 h 12.2 color #302044 opacity 0 (
    3d box auto x 0 y 0 z 0 w 2 h 2 d 2 color currentColor
    push objects last_3d_object
    length objects objectCount
    selectedIndex = objectCount - 1
    get objects selectedIndex selectedName
    set_text model_label selectedName
    set_text rename_value selectedName
    set_text hierarchy_selected selectedName
    posX = 0
    posY = 0
    posZ = 0
    scaleX = 1
    scaleY = 1
    scaleZ = 1
    currentColor = "#8B42F5"
    set_text material_value "●  Purple"
    set_text pos_x_value posX
    set_text pos_y_value posY
    set_text pos_z_value posZ
    set_text scale_x_value scaleX
    set_text scale_y_value scaleY
    set_text scale_z_value scaleZ
)
button name asset_sphere label " " x 22 y 2.8 w 17.5 h 12.2 color #302044 opacity 0 (
    3d sphere auto x 0 y 0 z 0 size 1.7 color #8B42F5
    push objects last_3d_object
    length objects objectCount
    selectedIndex = objectCount - 1
    get objects selectedIndex selectedName
    set_text model_label selectedName
    set_text rename_value selectedName
    posX = 0
    posY = 0
    posZ = 0
    scaleX = 0.85
    scaleY = 0.85
    scaleZ = 0.85
    currentColor = "#8B42F5"
    set_text material_value "●  Purple"
    set_text pos_x_value posX
    set_text pos_y_value posY
    set_text pos_z_value posZ
    set_text scale_x_value scaleX
    set_text scale_y_value scaleY
    set_text scale_z_value scaleZ
)
button name asset_camera label " " x 41 y 2.8 w 17.5 h 12.2 color #302044 opacity 0 (
    3d box auto x 0 y 1 z 0 w 1.1 h 0.8 d 1.4 color #8B42F5
    push objects last_3d_object
    length objects objectCount
    selectedIndex = objectCount - 1
    get objects selectedIndex selectedName
    set_text model_label selectedName
    set_text rename_value selectedName
    posX = 0
    posY = 1
    posZ = 0
    scaleX = 0.55
    scaleY = 0.40
    scaleZ = 0.70
    currentColor = "#8B42F5"
    set_text material_value "●  Purple"
    set_text pos_x_value posX
    set_text pos_y_value posY
    set_text pos_z_value posZ
    set_text scale_x_value scaleX
    set_text scale_y_value scaleY
    set_text scale_z_value scaleZ
)
button name asset_spawn label " " x 60 y 2.8 w 17.5 h 12.2 color #302044 opacity 0 (
    3d sphere auto x 0 y 0 z 0 size 1 color #58B985
    push objects last_3d_object
    length objects objectCount
    selectedIndex = objectCount - 1
    get objects selectedIndex selectedName
    set_text model_label selectedName
    set_text rename_value selectedName
    posX = 0
    posY = 0
    posZ = 0
    scaleX = 0.50
    scaleY = 0.50
    scaleZ = 0.50
    currentColor = "#58B985"
    set_text material_value "●  Green"
    set_text pos_x_value posX
    set_text pos_y_value posY
    set_text pos_z_value posZ
    set_text scale_x_value scaleX
    set_text scale_y_value scaleY
    set_text scale_z_value scaleZ
)
button name asset_plane label " " x 79 y 2.8 w 18 h 12.2 color #302044 opacity 0 (
    3d box auto x 0 y -1 z 0 w 6 h 0.15 d 6 color #58B985
    push objects last_3d_object
    length objects objectCount
    selectedIndex = objectCount - 1
    get objects selectedIndex selectedName
    set_text model_label selectedName
    set_text rename_value selectedName
    posX = 0
    posY = -1
    posZ = 0
    scaleX = 3
    scaleY = 0.075
    scaleZ = 3
    currentColor = "#58B985"
    set_text material_value "●  Green"
    set_text pos_x_value posX
    set_text pos_y_value posY
    set_text pos_z_value posZ
    set_text scale_x_value scaleX
    set_text scale_y_value scaleY
    set_text scale_z_value scaleZ
)
)TRGEDITOR3D";
inline constexpr const char* desktopEditor3D = R"TRGDESKTOP3D(// Native Windows editor owns the desktop 3D workspace and renders the scene UI.
// Start with an empty scene; use the Content Browser to add models, cameras and spawn points.
add (ui)
add (3d)
)TRGDESKTOP3D";

} // namespace trg_builtin
