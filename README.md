# Platformer Shooter

Made alone in a few days with the SFML Framework

The story of a mutant fish with his fish pet defending the deep sea from human polluting.


https://github.com/user-attachments/assets/1689c414-6899-453e-9461-bb6b9eb91d9e


## Feature list
- Player controller
- Gamepad support
- Pet that follows you and shoot homing missile when he sees an enemy (using Bresenham algorithm + close enough distance)
- Gun :
  - Screenshake when shooting
  - Muzzle fire vfx
  - Recoil when shooting
- Level Editor :
  - Ingame editor with imgui to add and remove enemies and walls but also changing player's spawnpoint.
  - Load/Save on disk : Can save the new level by clicking on the save button
  - Enemies basic AI that kill you on contact and turn when there's a wall in front of them.
 



https://github.com/user-attachments/assets/05e3c450-b407-4b96-9fbd-06b993d8406d






## Controls
In game :
- Q and D : to move
- Space : to Jump
- P : to shoot bullets
(Beware the enemy will kill you if you get too close)
Gamepad controls also available

Level editor : 
- Select in the menu a category you'd like to modify
- Left click : to Add on the grid
- Right click : to  Delete on the grid
- Click on the button to save your changes

## Credits (Images Used)
- Sprites for player and bullets : https://dead-pixelsz.itch.io/enemies-series-tiny-enemies7
- Sprites for enemies : https://itch.io/queue/c/948368/sci-fi-series?game_id=764219&password=
- Sprites for Pet : https://rapidpunches.itch.io/fish-fish-seaturtle-pack
- Sprites for Pet Attack : made by myself
- Background : https://ansimuz.itch.io/underwater-fantasy-pixel-art-environment
