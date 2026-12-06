1. Project Overview
The purpose of this project is to expand an existing text-based C++ cave adventure game by adding a monster combat system. Players will explore connected cave rooms, find and use weapons, encounter monsters, and fight a final boss. The combat system will track player and monster health points (HP), calculate weapon damage, and determine whether the player wins or loses.
2. Existing Program Features
The current program already provides a foundation for the game. It defines four movement directions (north, east, south, and west), seven cave rooms, and four weapon types. It also contains arrays for room names, room descriptions, weapon names, and room connections.
•	Direction enum: identifies the directions the player can travel.
•	Room enum: identifies the seven locations in the cave.
•	Weapon enum: identifies the sword, crossbow, axe, and rifle.
•	Room name and description arrays: provide information about each location.
•	Connections array: determines which rooms are connected.
3. Proposed Game Features
•	Room exploration: The player can move between connected cave rooms.
•	Player health: The player begins with 100 HP. Monster attacks reduce this value.
•	Monster health: Each monster has its own health value. A monster is defeated when its HP reaches zero or less.
•	Weapons and damage: Each weapon has a damage value that is subtracted from a monster's HP.
•	Turn-based combat: The player attacks first, then the monster attacks if it is still alive.
•	Health potion drops: Each defeated monster drops a health potion.
•	Victory and defeat: The player wins a fight by defeating the monster. The game ends if player HP reaches zero.
•	Final boss: The Boss Cave contains a stronger monster that provides the final challenge.
4. Proposed Monsters
Location	Monster	Health (HP)	Attack Damage
Wet Cave	Cave Beast	70	5
Dry Cave	Sand Monster	60	4
Cold Cave	Ice Monster	85	6
Boss Cave	Demon Boss	150	10
5. Proposed Weapons
Weapon	Damage per Hit
Sword	5
Crossbow	6
Axe	7
Rifle	10
The weapon damage values will be stored as integers in an array so the program can use them in calculations. The player may be able to find weapons in caves and choose which available weapon to use.
6. Player Health and Combat Rules
•	The player starts with 100 HP.
•	At the beginning of a fight, the program displays the player's HP and the monster's HP.
•	The player's selected weapon determines how much damage an attack causes.
•	If the monster survives the player's attack, it responds with its own attack.
•	Monster damage is subtracted from the player's HP.
•	The program checks after each attack whether either character has reached zero HP.
•	If the monster reaches zero HP, the player wins the encounter.
•	If the player reaches zero HP, the player is defeated and the game ends.
7. Example Gameplay
MONSTER BATTLE
Player HP: 100
Monster: Cave Troll
Monster HP: 40

You attack the Cave Troll with your sword!
You deal 5 damage.
Cave Troll HP: 35

The Cave Troll attacks you!
You take 5 damage.
Player HP: 95

The battle continues until the player or monster is defeated.
8. Proposed C++ Program Structure
The combat system can be organized using functions and arrays, building on the current program's beginner-friendly structure. A possible fightMonster function can receive the player's health, the monster's health, the selected weapon's damage, and the monster's attack damage. It can repeat the turn-based battle while both characters have health remaining.
As the program grows, separate Player, Monster, and Weapon classes could also be used to organize related information and actions. The final design will depend on the requirements of the assignment and the structure of the existing code.
9. Implementation Plan
1.	Finish and test the existing room connections and player movement.
2.	Add player health and a way to display the current HP.
3.	Add weapon damage values and a way for the player to select an available weapon.
4.	Create monster information for the Wet, Dry, and Cold Caves.
5.	Implement turn-based combat and damage calculations.
6.	Add victory and game-over conditions.
7.	Add the Dragon as the final boss in the Boss Cave.
8.	Test different battles to make sure health and damage are calculated correctly.
10. Expected Outcome
The completed project will be a playable text-based C++ cave adventure with room exploration, weapons, monster encounters, health tracking, and a final boss battle. This project will build on the existing code and demonstrate the use of enums, arrays, variables, functions, loops, conditionals, and potentially classes.
11. Conclusion
Adding monster combat will make the existing cave adventure more interactive and challenging. By introducing health points, weapon damage, and different monsters, the game will have a clear goal and progression while continuing to use the room and weapon systems that have already been created.
