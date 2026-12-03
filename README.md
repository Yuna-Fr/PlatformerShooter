# Platformer Shooter
The story of a mutant fish with his fish pet defending the deep sea from human polluting.

Made alone in a few days with the SFML Framework

## Feature list
- Player controller
- Gamepad support
- Pet Drone that shoot homing magic missile when he sees an enemy (using Bresenham algorithm + close enough distance)
- Gun :
  - Screenshake when shooting
  - Muzzle fire vfx
  - Recoil when shooting
- Level Editor :
  - Ingame editor with imgui to add and remove enemies and walls but also changing player's spawnpoint.
  - Load/Save on disk : Can save the new level by clicking on the save button
  - Enemies basic AI that kill you on contact and turn when there's a wall in front of them.

## Controls
In game : 
- Q et D : pour se déplacer de gauche à droite
- Espace : pour sauter
- P : pour tirer des balles
(Ne vous faites pas toucher par un ennemi, sinon vous mourrez)

Level editor : 
- Sélectionner dans le menu la catégorie qu'on souhaite modifier puis clique gauche pour ajouter et clique droit pour supprimer sur la grille
- Appuyer sur le bouton save pour sauvegarder

## Credits (Images Used)
- Sprites du joueur + balle : https://dead-pixelsz.itch.io/enemies-series-tiny-enemies7
- Sprites des enemies : https://itch.io/queue/c/948368/sci-fi-series?game_id=764219&password=
- Sprites du Pet drone : https://rapidpunches.itch.io/fish-fish-seaturtle-pack
- Sprites de la balle du pet : moi
- Background : https://ansimuz.itch.io/underwater-fantasy-pixel-art-environment
