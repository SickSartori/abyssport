# Changelog

## 0.1.4 (2027-01-02)

### Added

- **On-screen tips**, in Settings, Game: Yes, as before, or No (issue 20). The cards abyssport shows at the top right
  over the game, which end up in recordings: what tilts on a beam or a slide, how to touch and turn with two fingers,
  keyboard and mouse, the menu's key, the camera, shaders compiling or ready. No hides them. The answer to a key you
  press, a saved-data message and the reason something can't work still show, and so does everything the game draws
  itself: its icons on the right edge (camera, journal, a weapon to pick up), which are buttons to touch, its touch
  prompts, the balance arc and its tutorial pages. It applies from the next tip.
- **Controller camera**, in Controls, Mouse and controller: Original, as before, or Quick. The game turns the view very
  little until the stick is almost all the way (half a stick is 3% of the speed) and takes ten frames to get up to
  speed, a sixth of a second at 60 frames per second and a third at 30, which on a PC feels like dragging the view.
  Quick turns at 18% of the speed with half a stick, at once, and stops a frame sooner. The top speed, the dead zone,
  the game's aim sensitivity and its inverted axes stay as they are, and so does the mouse. It works on foot and while
  aiming; the photo camera keeps the game's own way, and a rifle's scope has not been tried. It applies at once.
- **Response at 60 fps**, in Settings, Picture: Smooth, as before, or Quick. At 60 frames per second one slow moment is
  enough for the game to keep two finished pictures waiting from then on, and every command shows later. Quick lets one
  wait: from the right stick to the turned view 49 ms instead of 66 on a laptop, with NVIDIA graphics, the screen's own
  delay not counted, and as much sooner with the same laptop's Intel graphics. The second picture is there to hide a
  late one, so a computer that barely holds 60 may stutter more. It applies at once, and changes nothing at 30.
- **World resolution**, in Settings, Picture: Full, as before, or Reduced. The game draws its world smaller than the
  rest of the picture, and from an internal resolution of 2x the port makes up for it, at the price of more pixels than
  a 1080p screen has (2160x1224 at 2x). Reduced leaves the world as the game sizes it (1440x816 at 2x): slightly
  softer, and lighter for the graphics card. In a view of chapter 5 at 2x and 60 frames per second it took 40% less
  time on an NVIDIA laptop, and went from 30 to over 50 frames per second on the same laptop's Intel graphics. It
  applies at once and changes nothing at 1x.
- **The game's trophies as Recomp Achievements** (issue 28): started from RecompLauncher, abyssport tells it each of the
  game's 55 trophies as you earn it, and the launcher's list for the game shows the notice and keeps it. The trophies a
  save already has are sent too, as earned before: the game gave them up to now, but nobody was told. The debug menu
  makes them Casual, out of the rankings. Tried here with a stand-in for the launcher, not with RecompLauncher itself.
- **Quitting is asked first**: Quit and Back to the launcher in the F1 menu, Quit in the launcher and Default keys now
  ask, with Cancel selected, as what you did after the last save is lost. The window's own close button closes at once,
  as before.
- **A crash is said at once**: when the game crashes, the launcher comes back with a notice that offers to report it,
  over its first page, which had it on a line. From RecompLauncher, where Play starts the game by itself, the line stays.
- **Backups of your saves**, in the launcher's Settings, Game. Back up copies them into a numbered folder of
  `saves_backup`, next to `saves`, and checks the copy; Restore puts one back, and the saves it replaces become a backup
  themselves. Not in the F1 menu, as the game has its saves open.
- **Your PC**, on the launcher's first page: the graphics card the game will use, the screen and its refresh rate.
- **The launcher installs updates**, in a copy made with the installer: Update, in the notice of a new version, downloads
  the new installer, checks it against the release's list of hashes and its signature, and Install starts it. Nothing is
  downloaded or started before you press. The zip still opens the release's page, and RecompLauncher updates by itself.
  Tried with the 0.1.3 installer taken from a folder, not with a download from GitHub: the first one will be the
  version after this.
- **Music in the launcher**: the theme of the game's own menu, read from your copy, as none of it is in the package; so it
  starts once the game is ready. It stops before the game starts and while the window is minimised. Launcher music, in
  Settings, Audio, sets how loud it is, and 0 turns it off.
- **The game's window comes back where you left it**, as large as it was, or maximised. If that screen is gone, it opens
  whole on another.

### Changed

- **The controls answer sooner at 30 frames per second**, the default: a frame ready to show waited behind two others,
  as the game sets it, and now behind one. From the right stick to the turned view, on a laptop, it went from 131 to 97
  ms, the screen's own delay not counted. At 60 frames per second the choice is yours, with Response at 60 fps above.
  Changing the frame rate from the menu changes this at once.
- **Shorter stutters on entering a new scene**: many of the game's textures are in a format PC graphics cards can't
  read, so the processor decodes them as they first appear, dozens in one frame. That decoding is now more than five
  times faster, with the same picture to the last bit. On a laptop the first frame of a scene of chapter 5 went from
  about 80 to 45 ms, and one of chapter 4 from about 110 to 50; with the decoding held to two threads, closer to a small
  processor, the one of chapter 5 went from about 130 to 65. Shorter, not gone: the rest of such a frame has other
  causes.
- **Less work for the processor in open views** (issue 24): where the game draws most, as over the cliff of
  chapter 5 (about 1,350 draws a frame), it is the processor that sets the pace, on a single thread. What that thread
  worked out again at every draw is now quicker: from about 12.9 to 11.8 ms a frame on a laptop, some 8% less, with the
  same picture. The port now also remembers where the game's 32,000 functions are instead of searching for them at every
  call. With the next point, that is some 7 to 10% less again in the same view (from 12.5 to 11.2 ms, and from 11.6 to
  10.8 on a game made by 0.1.3 and then updated). A slower processor probably still falls below 60 frames per second there.
- **Nothing drawn twice on a fast screen**: when the game had no new picture ready, the window showed the last one again
  at every refresh, and on a 180 Hz screen that was several times a frame, each of them holding the game up. Now it
  waits for the new one, unless the menu is open: the game waited 0.4 ms a frame for it in the same view, with a 180 Hz
  screen imitated, and now almost nothing.
- **Making the game takes less time**: the compiling went from 120 to 93 seconds on a PC with 16 threads. The list of
  the game's 32,000 functions was written in a way the compiler took almost a minute on; now it takes a second. A
  game already made keeps its own list, which works as before.
- **The log no longer shows your Windows user name**: it was in the path of every save the game opened, and players
  attach their logs to public reports. Now there are stars in its place, in the logs older versions left too, when the
  launcher opens. The dump in `abyss-crash-report.zip` keeps pieces of the game's memory and usually still holds it. The log
  also begins with the day and time it was started.
- **On RecompLauncher** the game's page says that Play goes straight into the game, and what PC and disk space it needs.
  `recomplauncher.json` lists the ids of the three copies it takes (issue 19); RecompLauncher doesn't read a Vita copy's
  id yet, so nothing changes there for now.
- **The launcher names all three copies it takes** where it asks for yours, on a line that fits: PCSF00001, which has
  played since 0.1.3, was missing.
- **Enhanced suits the graphics card**: on graphics built into the processor it now sets an internal resolution of 2x at
  most and the reduced world: 59 frames per second instead of 32 in two scenes on an Intel laptop. It counts at the
  first start and when you choose Enhanced: the settings you already have stay as they are.
- **Report a problem opens a form** on GitHub with the version, your copy's code, how you installed abyssport, Windows'
  version, the graphics card and, after a crash, where it happened already written. You add what you were doing and the
  log, read it and send it. RecompLauncher's page of the game has a button for the logs' folder too.

### Fixed

- **Two launchers could run on the same saves**: two games would have saved over each other, and the second launcher
  moved the log the first game was writing. Now a second one says that abyssport is already open, and closes.
- **A computer without Vulkan was told nothing useful** (issue 32): the game draws with Vulkan only, while the README and
  RecompLauncher's page also said Direct3D 12. With neither, the launcher closed with "No supported SDL_GPU backend
  found!"; with Direct3D 12 alone it opened, prepared the game, and the game then showed a black window. Now the
  launcher says at its start that it needs Vulkan, which graphics card it found, and to update the driver. Tried with
  Vulkan turned off for the launcher, not on a computer that lacks it.
- **An update with the installer or the zip kept the old game**: the game's program is made on your PC with the port
  inside it, and the launcher only looked whether it was there, so after an update it went on starting the one the old
  version had made, without the new one's fixes. Now the launcher sees which version made it and brings it to the new
  one by itself, without your copy, and with your saves and settings as they were. It takes seconds: what your PC has
  already compiled is used again, and compiled anew only when a version changes how the game's code is compiled. The
  old program stays until the new one is whole: if this is stopped or fails, you can still play with it.
- **The bar stood still while the game compiled**: it counted the files in their order, and the first was among the
  last to finish, so it stayed at the start for most of the wait. Now it moves all along, with the percentage and about
  how long is left.
- **Broken letters and geometry on Radeon RX 400 and RX 500 cards** (issues 4, 10, 15 and 30): their driver's shader
  compiler breaks the shader that reads the game's vertices, so on that compiler the processor now prepares them, as
  `RECOMP_GPU_CPU_VFETCH=1` did by hand; and on AMD's drivers from before they named their compiler too, on any Radeon.
  The log says so under its `gpu:` line; `RECOMP_GPU_CPU_VFETCH=0` turns it off. Two players with an RX 470 and an RX
  550 got the picture back with that switch; the automatic choice itself has not been tried on a Radeon yet. It costs
  some processor time: about 2 ms a frame in chapter 2 on a laptop.
- **Full screen when the graphics driver refuses the picture** (issue 30, a Radeon RX 550 where it went wrong after F11,
  and issue 29, an RX 580 with a black screen and a crash): the port kept asking for a new screen in the same moment,
  for as long as the driver said no. The window froze, and with it, if this came right after F11, the whole game, whose
  log just ended; and when a new screen could not be made either, the game crashed inside the driver. A driver that
  never answers did the same, as the port waited for it without end; behind that black screen the game went on and gave
  no memory back, 22 GB after a minute on the RX 580, until it crashed. Now it waits a second at most, skips that frame
  and tries again, and the game goes on; F11 brings the window back if the screen stays black. AMD's driver is also
  asked not to take the whole screen for itself, which it may do by its own choice when a window covers it;
  `RECOMP_FULLSCREEN_EXCLUSIVE=1` gives it that choice back. The log now says when full screen goes on or off and what
  the driver refused. A player with a Radeon RX 7600 went in and out of full screen many times without a black screen;
  whether it brings those two players' picture back, on their older cards, isn't known yet.
- **Drake couldn't cross the log in chapter 11** with the keyboard or a controller without a gyro (issue 26): he stopped
  on it, or turned around near its end again and again. Left and right were kept from the game on every beam, as they
  tilt there, but that log has no balance to keep and is seen from its side, so they are the way along it. Now they tilt
  only while there is a balance to keep, and Drake walks as on the Vita on the rest of a beam; a key or stick still held
  as the balance ends does nothing until it is let go.
- **Charcoal rubbings could drop to 8 frames per second** (issue 24): the game draws each dab of charcoal as a pass of
  its own, up to dozens in one frame, and once it had touched the memory behind that picture the port copied the picture
  back after every dab, waiting for the graphics card each time. Now it copies it once or twice a frame, and doesn't
  wait for each dab. With that state forced on an NVIDIA laptop, fast strokes on a rubbing in the village ran at 22 to
  34 frames per second and now stay at 60, as slow ones already did there; the finished rubbing, its page in the journal
  and the save are the same. The player who saw it, on a Radeon RX 7600, now has 60 all through a rubbing.
- **Dark stripes or a grid in the glow around lamps**, at a render scale of 2x and above: the game blurs its glow in
  very small pictures, and those were enlarged like everything else, which the blur isn't made for. They now keep the
  game's own size, and the glow looks as it does at 1x; the rest of the picture is as sharp as before.
- **The F1 menu could close by itself as soon as it opened** (issue 24), until Alt+Tab: closed with Escape, or with Enter
  on Resume, it never learned that the key had been let go, took it as still held and closed again at the next F1. F11
  now also works while the menu is open.
- **The mouse didn't turn the view by the same amount every time** (issue 24), worst in the photo camera and the sniper
  scope. Those two got only a slight push on the stick, slow whatever the sensitivity. Everywhere else the turn went
  with how long the frame had taken: when the frame rate moved, the mouse's speed moved with it. And a very slow hand,
  one step of the mouse now and then, could be lost or turn too far. Now each step turns the view by the same angle, in
  every frame and in every view: on foot, aiming, in the photo camera and in the scope, measured at 30 and at 60 frames
  per second with the mouse moved by a script. The sensitivity counts for all of them, and in the ordinary view it
  stays what it was: a step turns half as much with the 60 setting as with 30, as it always did. Where a view doesn't
  take the mouse, it still works as the right stick, as with F8.
- **A crash in the middle of the game** (issue 21, after almost three hours of play): when the memory of a texture came
  back with another of the same size and format but more mip levels, the port wrote those levels past the end of the
  graphics card's copy, made for the first one (with fewer levels, the old ones stayed in use). Each number of levels
  now has its own copy. Read in the player's crash report and forced here, where it crashed the same way; it was not
  seen happen by itself.
- **Crash reports say where the game crashed**: the lines under `== crash` began with the report's own code, and an
  issue got little else. They now begin where it happened, with the game's functions (`fn_811e1016`) and the thread. A
  thread that ran out of stack closed the game with nothing in the log: it is reported as well. The launcher writes the
  game's exit code at the end of `abyss.log`, whatever closed it: issue 25, a game that closed in chapter 15 with
  nothing in its log, is still open.
- **The whole game stopped when the sound device stopped taking sound**: a device that is there but plays nothing (its
  driver restarted, or it changed state) held the game's sound for ever, and the next chapter never loaded. After half a
  second the game now goes on without sound, at its own speed, and the sound comes back when the device does; the log
  says both. Imitated with a sound device that takes nothing: the game stood still before and plays on now. Not tried
  with a real one, nor with headphones pulled out while playing.
- **Why Prepare failed was cut at the edge of the launcher's panel**, before it said what to do: now the whole message shows.
- **RecompLauncher could refuse abyssport with "File formats can't overlap"**: `recomplauncher.json` listed the system
  update's extension twice, as `PUP` and `pup`. Likely cause, not seen happen here.
- **Settings could go back to their defaults, or a change be lost**, when another program (an antivirus, a backup) held
  the settings file in the moment abyssport saved it: the file was then written again with the last change alone, or the
  change was dropped. Now the file stays as it is and the change goes in at the next save. Found in the code and forced
  in a test; no player reported it.
- **The launcher closed without a word when the game ran out of memory**: the game ended with the same code as Quit the
  game. Quit has a code of its own now, and the launcher comes back after the other (started from RecompLauncher it still
  closes with the game). Found in the code; the running out itself was not seen happen.

## 0.1.3 (2026-12-04)

### Added

- **The game's own debug menu**, a switch in Settings, Game (off by default): the main menu then has the developers'
  entries, Unlock All Chapters among them. It is the change the published patch for version 1.03 makes, found in
  1.00 by the same name (the Lua function IsFinalRelease): asked for in issue 2. It needs the game's code made by
  0.1.3: with a game made before, the switch says to choose your copy again (Change copy) and press Prepare.
  RecompLauncher makes the game again by itself on this update.
- **PCSF00001's languages** (issue 1): the other European release, whose 1.00 code is the same, plays in English (UK),
  Spanish, Portuguese, Russian, Polish, Finnish, Swedish, Danish or Norwegian, chosen in Settings, Game or by Windows'
  language; until now its own languages weren't offered and it played in English. Its update 1.03 is not supported.
- **Skip the intro**, a switch in Settings, Game (off by default): the game starts at its title screen, without what
  comes before it. It is the change the published patch for version 1.03 makes, done in 1.00. Like the
  debug menu it needs the game's code made by 0.1.3.

### Changed

- **Your saves and logs are in `Documents\abyssport`**, as mc3port's: `saves` and `logs`, opened from the launcher's
  About page, and kept by updates and uninstalling. They were deep inside the game's folder, where RecompLauncher's
  reports could not find the log (it looks a few folders down at most). The first start copies 0.1.2's saves there,
  compares the copy file by file and leaves the old ones in place; if the copy fails the game keeps using them. A
  `portable.txt` next to `abyssport.exe` keeps saves and logs there instead. The first lines of `abyss.log` say where
  they are.
- **The controller in the launcher** at times did nothing until the window was clicked: when another program opened it
  and Windows didn't give it the focus, its input was dropped. It now works without the focus, and coming back from
  the game the launcher has the keyboard again (the arrow keys did nothing until a click). Likely causes, not seen
  happen in a test.
- **A tidier folder**: next to `abyssport.exe` are only `README.txt` (new: start, files, updating), `recomplauncher.json`,
  `docs` (the guide, the changelog, the controls, the licences and the source) and `files` (Python, the compiler, the
  runtime and the launcher's pictures). The installer removes the old folders on update; with the zip, copy what is
  inside its `abyssport-0.1.3` folder over the old folder (the one with `game`), and the launcher removes them at its
  next start. RecompLauncher's setup step runs from `files`.
- **RecompLauncher asks for your copy and the system update as two named inputs**, the way its guide now writes them
  (the old `game` field is deprecated). A missing system update file is shown on its own row, with the reason, to be
  chosen again. Updating from 0.1.2 still finds the system update where RecompLauncher put it before.
- **The log names the graphics driver's version** on its `gpu:` line, beside the card: the reports of a broken
  picture on Radeon RX 400 and RX 500 cards came without it.

### Fixed

- **The game after its folder was moved or renamed**: Play was offered, the game showed its window for a moment and
  closed, and it came back in English. The link the game reads its files through kept the folder's old path; the
  launcher now makes it again where the files are (issue 8).
- **The in-game menu with a controller plugged in during play**: opened with Select+Start it only closed again; the pad
  connected after the game started was unknown to it.
- **Swipes with a controller**: when the game asks for a swipe (a fist fight's arrows, a climb's), a flick of the
  right stick that way now makes it, as the Controls page says; it only turned the camera. With the mouse captured,
  a drag with the left button does (issue 7). Not yet tried in a fight: the log says each time it opens.
- **Frame rate drops on some NVIDIA cards**: from a steady 60 fps to 15-40 until the game was paused or minimised.
  The game now presents with vsync (FIFO) on every card, as it already did where mailbox was missing;
  `RECOMP_PRESENT_MODE=mailbox` brings the old way back (issue 5). With vsync the window's loop no longer spins
  between frames: on some PCs it went round hundreds of times a second and took a CPU core for nothing.
  With mailbox the wait for the next swapchain image no longer holds the renderer's lock, which on NVIDIA kept the
  game's thread waiting most of the time (found by Mevlock in issue 5); vsync stays the default for now.
- **The folder chosen as your copy** is looked at before Prepare starts work on it: a folder that is not the game
  (an archive still packed, the wrong folder) or an encrypted copy without its licence, `sce_sys/package/work.bin`,
  is said so at once, in the launcher's language. The game's folder one level inside the one chosen is taken by
  itself (issue 3).
- **The swipe arrow's trail** (the machete in the bamboo, issue 6): only the yellow arrowhead showed, moving on its
  own. The trail is many soft dots the game adds up in a mask, each reading what the ones before it left; on the GPU
  they all read the mask as it was before the draw, so they didn't add up and the trail stayed below what shows. Such
  dots are now drawn one at a time. Found and tried on NVIDIA with Vulkan.

## 0.1.2 (2026-11-26)

### Added

- **An installer**, `abyssport-<version>-windows-x64-setup.exe`, beside the zip: it installs for your user without
  administrator rights, with shortcuts and an uninstaller, and offers to start the launcher, which asks for your copy
  of the game and the firmware file and makes the game as before. Uninstalling leaves the game it made and your saved
  games in the installation folder. The installer and its uninstaller are code signed, like the launcher.
- **Logs, as mc3port's**: `abyss.log` now goes to a `logs` folder beside the game's files, and the run before stays
  as `abyss-previous.log` (0.1.1 overwrote it at every start). The launcher's About page opens the folder. A crash
  writes `abyss-crash.dmp` there; when the launcher opens or the game comes back, the launcher puts the log and the
  dump in `abyss-crash-report.zip` and offers **Report the crash** (on About, and in place of Report a problem over
  the bar): a new GitHub issue with the version and the crash's first lines filled in, and the folder opened with the
  zip selected. Report a problem fills in the version too. RecompLauncher's log folder is the new one. Report the
  crash stands out: an amber border and a ring that widens and fades every second and a half.
- **Touch cursor speed** in Controls (Mouse and controller), also in the in-game menu: how fast the sticks move
  the cursor LB and RB bring onto the touch screens, from 0.30 to 3 times the speed it had (1, the default).

## 0.1.1 (2026-11-25)

### Fixed

- The launcher (`abyssport.exe`) has version information (Properties, Details: abyssport launcher, its version) and
  is stripped of the debug sections the static C and C++ libraries brought: 0.1.0's was flagged on VirusTotal by
  Bitdefender's engine (Gen:Variant.Lazy, a heuristic false alarm), which held its listing on RecompLauncher. The
  game, `abyss.exe`, gets the same version information from the runtime.
- The launcher is code signed (Windows shows the publisher "Open Source Developer Gabriel Sartori"); README: Code
  signing policy. `tools/make_package.py --sign <zip>` signs the launcher of the zip the workflow built.
- The game started with its window minimised (a shortcut set so) no longer stops at once: the window is shown first.
  Minimised, it had no size, the game could not draw in it and stopped as its menu was made.

### Added

- README: two pictures of the game at a higher internal resolution, beside the ones at the Vita's own.

## 0.1.0 (2026-11-22)

### Added

- The release is built on GitHub (`.github/workflows/release.yml`): every push builds the package, and a tag `vX.Y.Z`
  makes a draft release with its SHA256SUMS. The launcher and the runtime build without a copy of the game
  (`abyss.exe` and its test are then left out).
- README: Known issues.
- F11 switches between the window and full screen during the game, as the launcher's Window mode row says; only
  the launcher's own window did.
- The launcher: Report a problem (a new issue on GitHub) and Support the project (Ko-fi) above its bottom bar, a
  Support the project row in About, and the hints' keys drawn as keyboard keys.
- The European copy of the game, PCSF00012 version 1.00, plays as the US one does (the same code; its
  `gamedata.bin` has other languages). The launcher's Settings, Game has the game's language, from the copy's own:
  English, French and Spanish in the US copy; English (UK), French, German, Italian and Dutch in the European one.
  Automatic follows Windows' language, else the copy's English.
- The launcher's first start says where the firmware file comes from, and Get it from Sony opens Sony's page for the PS
  Vita system software (update 3.74) in the launcher's language; the README links it too. The file is Sony's: the
  release doesn't carry it. Change copy, on the game's row of the Play page, makes the game again from another copy
  (the US one or the European), over the one already made; the row names the copy's own release.
- The launcher tells you when a newer abyssport is out (GitHub's latest release, asked when it opens): a notice over
  Play with what is new and the release page, and a row in About. Settings, Game, Updates switches it off.
- The game's own menus with a controller or the keyboard: the D-pad or the arrows move to the next button that way (a
  short line under it shows where), Cross / A or Space presses it, Circle / B, Esc or Backspace takes the menu's way
  back; on the main and pause menus' strips left and right turn to the next entry. The console's menus are touch only:
  these are the same touches, made for you. With no menu on screen the keys and buttons play the game as before.
- RecompLauncher: `recomplauncher.json` in the release (Play starts the game once it is prepared; resolution, frame
  rate, window, controls, mouse sensitivity and volume on the game's page; Easy Setup: the player's copy and the
  firmware file are asked for in RecompLauncher, and `tools/prepare.py` makes the game without a window, as Prepare
  does), and the release zip is named
  `abyssport-<version>-windows-x64.zip`. The launcher's first start keeps a resolution or frame rate set from outside
  instead of applying the Enhanced style over it. With no controller connected, RecompLauncher's {pad}
  (`RECOMPLAUNCHER_PAD`) chooses How to play's device and the in-game menu's button names (PlayStation's, or the
  Xbox's).

- The game runs: its ARM code and Sony's libraries it loads (libc and FIOS from the game, the graphics library and
  its GPU services from the firmware update file) are recompiled to C from the player's own copy and built into the
  program. The intro film, the title, the menus, a new campaign and the prologue play, with sound; saved games are
  written and read back.
- The runtime: the Vita's kernel, files, FIOS and PSARC archives, saved data, the
  software and GPU renderers (through SDL3) with the shader translator, audio (NGS, ATRAC9), films (H.264 through
  FFmpeg's DLLs), touch, motion and controllers, the window, the in-game menu, and the patches for Golden Abyss
  (field of view, wider aspect ratios, 60 fps, mouse look, view distance).
- The in-game menu (F1, a controller's PS / Xbox button, or Select and Start together) is the launcher's own pages over
  the paused game: Resume, Settings, Controls, Back to the launcher, and Quit the game, which closes the launcher too.
  The internal resolution, full screen and the performance display apply at once, the keys when the menu closes; Esc
  goes back a step at a time. The game's cards and notes (quitting, the controller layout, shader preparation, the
  touch card, the saved data list and its questions) have the launcher's look and language, and grow with the window.
  The quit card (closing the window) offers Keep playing, Back to the launcher and Quit the game.
- On a keyboard and mouse the game's button prompts show the key or mouse button that plays each action, as set on
  the Controls page (Space, Shift, the mouse's right button...); a controller brings the console's symbols back. When
  the game waits for a touch, a note says how to give it with the device in use.
- Cover, roll and drop are on Left Shift, as in Uncharted on PC.
- The launcher (`abyssport.exe`): whether the game is ready; the Original,
  Enhanced and Custom styles; picture, effects, game and audio settings; the keyboard's keys and the mouse's five
  buttons, each on any action; and "How to play", a tutorial for keyboard and mouse, a DualSense or an Xbox
  controller (chosen at its top, first guessed from the controller connected; one standard controller with each
  one's button symbols, lighting up as the scene presses them; the keys and buttons shown are the ones set on
  the other tabs): nine small moving scenes that show
  how the console's touch screen, rear pad, tilt, camera, aiming and the port's menu are played with that device. In
  Italian, English, Portuguese (Brazil) and Spanish, chosen from Windows' language.
  Play starts the game and the launcher comes back when it ends; the in-game menu's "Back to the launcher" does the
  same, for the settings that need a restart. Each page sits in a column from the top of the window to the bottom
  bar, with Play at its foot, and scrolls when it is longer than the window; a slider's value sits beside its grab,
  and the internal resolution is a drop-down list.
  A torch's warm light follows the mouse over the background (and wanders by itself when the mouse rests), lighting
  the dust in the air.
- `tools/make_game.py`: the game's code and data made from your own copy and Sony's firmware update file (3.74), in
  one step. The decrypter, the analyser and the recompiler it runs are in `tools/`.
- The build: llvm-mingw and Ninja, fetched by `tools/get_toolchain.py` (nothing is installed), with the `pc-x64`
  preset. SDL3, zlib and FFmpeg are downloaded at configure time, pinned by version and hash.
- The shader recipes for the game (`res/shaders.txt`), so its shaders are built as it starts and not at their
  first use. The file keeps LF line ends (`.gitattributes`), and the runtime reads it with Windows line ends too:
  checked out with them, every recipe had been refused.
- The release (`tools/make_package.py`): the launcher, the runtime compiled, the tools, an embedded Python and the
  compiler, in one zip. The first time, the launcher asks for your copy of the game and the firmware file and
  makes the game on your PC (Prepare: decrypted, recompiled, compiled by `tools/build_game.py`), with its progress
  on screen; Cancel or closing the launcher stops it, and a second run picks up the files already compiled.
- abyssport's own icon and emblem, drawn from code by `tools/art/make_art.py`, and four backgrounds for the launcher
  before there is a copy of the game, or when the copy has no picture of its own (a temple at dawn, a chasm in the
  jungle, a cave, ruins by moonlight). Nothing in them comes from the game.
- `abyss.log`: what the game prints, beside its files, for bug reports.
- Paths with accented letters work (UTF-8 as the programs' code page).
- `docs/controls.md`: the controls, key by key. F1 opens the in-game menu, F10 cycles the performance display.
- `play.cmd`: starts the game from the build tree without the launcher.
