# TRG Easy Library

The beginner easy library is designed around short, plain TRG statements. This complete program creates a Play button, a Shop button, a draggable player, and invisible walls around the screen.

```trg
add (easy)

play button bottom middle click = show game
shop button middle left click = show shop

game = show player launch where player drag

player bounce off wall
wall = edges
```

## What each line does

- `play button bottom middle click = show game` creates a Play button at the bottom-middle. Clicking it hides the menu and opens the game screen.
- `shop button middle left click = show shop` creates a Shop button at the middle-left. Clicking it hides the menu and opens the shop screen.
- `game = show player launch where player drag` creates a game screen with a default player. The player can be dragged and released to launch it. The keyword is `where`.
- `player bounce off wall` gives the player a full bounce when it hits a wall.
- `wall = edges` creates invisible solid walls at all four screen edges.

## Automatic setup

`add (easy)` enables the UI and 2D physics libraries together. The easy library creates the required screens, buttons, player object, edge colliders, and 60 Hz physics update. You do not need to write `group`, `button`, `block`, `physics`, or `every` statements for this basic game.

The shorthand is expanded into the normal TRG UI and physics runtime before execution. It is not a visual mock-up or a text-only command.
