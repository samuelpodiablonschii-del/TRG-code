# TRG Game Library

The game library combines the existing TRG UI and 2D physics systems into a small beginner-friendly API. It uses the normal TRG interpreter and native UI renderers.

## Enable

```trg
add (game)
```

This enables UI creation, physics, screen groups, and a 60 Hz physics update when a dynamic game player is registered. If the program already defines an `every` task containing `physics step`, the library does not add a second physics loop.

## Screens and buttons

Use named `group` blocks as screens. Screens start visible unless you specify `visible false`. Inside a button callback, `hide SCREEN` and `show SCREEN` switch screens.

```trg
add (game)

group menu visible true (
    button name play label "PLAY" x 35 y 5 w 30 h 10 (
        hide menu
        show game
    )
)

group game visible false (
    button name back label "BACK" x 5 y 5 w 20 h 10 (
        hide game
        show menu
    )
)
```

UI positions use the existing 0–100 canvas coordinates, with (0,0) at the bottom-left.

## Player and walls

```trg
add (game)

game walls

group game visible true (
    block name player x 46 y 45 w 8 h 8 color #9B5CFF shape circle
    game player player drag
)
hide game
```

- `game walls` creates four invisible solid colliders at the canvas edges.
- `game player NAME drag` makes an existing named UI object a physics player. Drag from inside it and release to launch it.
- `game player NAME drag MAX_SPEED` sets the launch speed limit. The default is 70 canvas units per second.
- The player bounces from the edge walls. The default restitution is 1.
- The game library schedules physics at approximately 60 updates per second. Add your own `every` block with `physics step` only if you want to control the update loop yourself.

The player must be created while its screen group is visible, then that screen can be hidden until the player presses Play. This ensures the physics body is registered before the screen is hidden.

## Full example

See [examples/game-menu-drag-launch.trg](examples/game-menu-drag-launch.trg).
