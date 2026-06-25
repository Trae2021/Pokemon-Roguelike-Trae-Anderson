File name: pokegame.cpp
Makefile creates file named pokegame
This conforms to specifications by implementing the pokemon battle minigame. When entering battle, a window will open, showing both you and your opponent's active pokemon. The 'O' and '-' under trainers' names shows how many pokemon they have available (O represents a pokemon they have that is not fainted). It also shows their active pokemon's name, hp, and stats. There are fight, bag, run, and pokemon options all available in combat. In addition, you can now open your bag outside of combat to use items by pressing shift + b. Pokemon centers and marts are also now open to the public! Press '>' when standing on one to trigger a very short "cutscene" before gaining the effects of the building!


**GRADING NOTE**
In past assignments, there have been issues with the makefile not working on Pyrite, despite working on the VM provided in the syllabus. If this occurs, please try running it on the VM!


**BATTLE CONTROLS**
any button - advance text [when text is being shown, but there are no options to pick from, pressing any button will advance the text]
ESC - return [this is used to go back or exit menus you may have opened
'f' - fight [opens move selection menu]
'b' - bag [opens item selection menu]
'r' - run [escapes from battle]
'p' - pokemon [opens pokemon selection menu]
#'s - choice selection [number keys are used throughout the game as a way for the player to select which pokemon they want to send out, which move they want to use, or which item they want to use]


**BAG CONTROLS**
'B' - opens bag in the overworld [SHIFT + B]
ESC - closes bag


**BUILDING CONTROLS**
'>' - Enter building
'<' - Exit building
