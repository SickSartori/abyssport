# Controls

Golden Abyss was made for a console with two sticks, a touch screen, a touch pad on its back, a gyroscope and a
camera. This page says how each of those is played on a PC, as the program does it today; none of it has been
played through in abyssport yet.

The launcher (`abyssport.exe`) has a Controls page where every key and mouse button can be changed, and a "How to
play" tab that shows each of the actions below as a small moving scene. The in-game menu (F1) has the same
settings.

## Keyboard and mouse or controller

The setting `input_mode` is `auto` by default: the scheme follows the device used last. Pressing a bound key
switches to keyboard and mouse; a controller button or stick switches back to the controller. `pad` and `kbm`
fix one of the two.

With keyboard and mouse in use, the game's button prompts show the key or the mouse button that plays each action
(Space, Shift, the mouse's right button...), as they are set on the Controls page; with a controller, the console's
symbols come back.

## Keyboard (defaults)

| Action | Key |
|---|---|
| Move (left stick) | W, A, S, D |
| Cross | Space |
| Circle (cover, roll, drop) | Left Shift (as in Uncharted on PC) |
| Square | F |
| Triangle | E |
| L (aim) | Q |
| R (fire) | R |
| Start | Enter |
| Select | Tab |
| D-pad | Arrow keys |

Each key is the setting `bind_<action>` (an SDL key name) and can be rebound from the menu. A key given to a new
action is taken from the one that had it.

## Mouse

With keyboard and mouse in use, the menu closed and the window focused, the mouse is captured:

- moving it turns the camera (`mouse_look`, with `mouse_sens` and `mouse_invert`);
- its buttons are actions: by default the left button is R (fire) and the right button is L (aim).

Each of the five buttons (left, right, middle and the two side buttons) can be put on any action of the keyboard
table, or on none, from the Controls page of the in-game menu. The settings are `mouse_left`, `mouse_right`,
`mouse_middle`, `mouse_x1` and `mouse_x2`, each an action's name (`r`, `l`, `cross`, `triangle`...) or empty.
The left button also starts the swipes and twists the game asks for while the mouse is captured, whatever it is
set to.

Holding **Alt** frees the cursor. The cursor is then a finger: the left button touches the front screen, the
right button touches the rear pad. This is how the game's touch actions are done: tapping an icon, rubbing a
charcoal sketch, drawing a machete cut, swiping to climb. When the game waits for a touch, a note at the top right
says how to give it with the device in use (the first three times in a session).

Shapes drawn with the mouse are accepted a little more easily than a finger's (a recogniser score of 0.7
instead of 0.8).

## Tilting (balance beams, the river slide)

The console steers these by tilting. On a PC:

- keyboard: A and D tilt left and right while the section lasts, easing back to level when released;
- a controller without a gyroscope: its left stick tilts;
- a controller with a gyroscope (DualShock 4, DualSense, Switch Pro): tilt the controller.

## Controller

Controllers are recognised by SDL: Xbox, PlayStation, Switch and most others map by themselves. The setting
`shoulder_buttons` chooses whether L and R are the triggers (default) or the bumpers. The in-game menu opens with the
PS / Xbox button or with Select and Start together.

`quick_camera` (Controller camera, on the Controls page) set to 1 makes the view turn with the square of the right
stick's tilt and at once. At 0, the default, it is the game's own: the fourth power, over ten frames.

When the game asks for a swipe (the arrows of a fist fight or a climb), a flick of the right stick that way makes it,
from the middle of the screen; the stick turns the camera again once the arrow is gone. A swipe prompt on screen is
what opens this, and each time it opens it is written in the log (`touch swipe: frame ...`), so a report can say
whether it opened. The environment variable `RECOMP_SWIPE_HINT=0` turns it off. Not yet tried in a fight with a
controller: a report saying whether it works is welcome.

## The game's menus

On the console the game's menus (the title, the main and pause menus, the options, the journal, the popups) are touch
only. Here the D-pad or the arrow keys move to the next button that way, with a short line under it; Cross / A or
Space presses it; Circle / B, Esc or Backspace takes the menu's way back when it has one. On the main and pause menus'
strips left and right turn to the next entry. Each is a touch made for you, so the mouse and the touch cursor still
work as well. With no menu on screen the keys and buttons play the game.

## Function keys

| Key | What it does |
|---|---|
| F1 | Opens and closes the in-game menu (settings, controls) |
| Esc | Steps back in the menu, page by page, and closes it |
| F10 | Cycles the performance display |
| F11 | Window or full screen |
| F2 | Cycles the internal resolution, 1x to 6x |
| F4 | Turns FSR anti-aliasing off and on |
| F5 | Writes a marker in the log, for a bug report |
| F7 | The rear camera's lamp, for the hold-it-to-the-light puzzles |
| F8 | The experimental raw mouse look |
| F12 | Saves a capture of the frame's graphics |
