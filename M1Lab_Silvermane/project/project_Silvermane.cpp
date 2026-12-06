#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <limits>

/*
Notes for bugfixes, etc.
rename Boss cave until unlocked


*/

using namespace std;
// CLEAR GAME SCREEN
void clearScreen() {

#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}
// SETS THE DIRECTIONS ALLOWED
enum Direction {
  NORTH,
  EAST,
  SOUTH,
  WEST,
  NUM_DIRECTIONS,
};

const string DIRECTION_NAMES[NUM_DIRECTIONS] = {"north", "east", "south",
                                                "west"};

enum Room {
  CAVE_ENTERANCE,
  TUNNEL_1,
  TUNNEL_2,
  WET_CAVE,
  DRY_CAVE,
  COLD_CAVE,
  BOSS_CAVE,
  NUM_ROOMS,
};

enum WEAPON {
  SWORD,
  CROSSBOW,
  AXE,
  RIFLE,
  NUM_WEAPONS,
};

const string WEAPON_NAMES[NUM_WEAPONS] = {"sword", "crossbow", "axe", "rifle"};
const int INVENTORY = -2; // FOR INVENTORY SLOT
int main() {
  while (true) {
  string roomNames[NUM_ROOMS] = {
      "Cave Entrance", "Tunnel 1",  "Tunnel 2",  "Wet Cave",
      "Dry Cave",      "Cold Cave", "Unknown Cave",
  };

  string roomDescriptions[NUM_ROOMS] = {
      "A weathered sign warns: BEWARE, ENTER AT YOUR OWN RISK. Cold drafts "
      "stir the dust beneath the cave's yawning entrance.",
      "Cramped stone walls squeeze together as distant claws scrape across "
      "the darkness. A few abandoned supply boxes sit along the side of the "
      "tunnel.",
      "A solid stone ceiling arches over the passage. Pale green fungi glow "
      "along the walls, illuminating old boxes and marks from something large.",
      "Water drips from towering rocks while ripples disturb a black pool. "
      "A deep growl rolls out from the cavern beyond.",
      "Fine sand swirls across the dry stone floor, filling footprints almost "
      "as soon as they appear. Something moves beneath the dunes.",
      "Jagged ice chokes the path and frost covers every ledge. A heavy "
      "shuffling echo comes from within the frozen cave.",
      "A sealed passage waits beyond the darkness.",
  };

  string weaponNames[NUM_WEAPONS] = {
      "Sword",
      "Crossbow",
      "Axe",
      "Rifle",
  };

  string weaponDescriptions[NUM_WEAPONS] = {
      "A sharp point piece of metal with a handle hit, point is 5",
      "A piece of wood with a flexible metal in front, a piece of string "
      "pulling the metal back and a trigger, hit point is 6 ",
      "A wooden handle with a sharp metal head, hit point is 7",
      "A long piece of metal with wooden grip that shoots metal balls, hit "
      "point is 10",
  };

  int connections[NUM_ROOMS][NUM_DIRECTIONS];
  for (int i = 0; i < NUM_ROOMS; i++) {
    for (int j = 0; j < NUM_DIRECTIONS; j++) {
      connections[i][j] = -1;
    }
  }

  connections[CAVE_ENTERANCE][EAST] = TUNNEL_1;

  connections[TUNNEL_1][NORTH] = WET_CAVE;
  connections[WET_CAVE][SOUTH] = TUNNEL_1;
  connections[TUNNEL_1][SOUTH] = DRY_CAVE;
  connections[DRY_CAVE][NORTH] = TUNNEL_1;
  connections[TUNNEL_1][EAST] = TUNNEL_2;
  connections[TUNNEL_2][WEST] = TUNNEL_1;
  connections[TUNNEL_2][NORTH] = COLD_CAVE;
  connections[COLD_CAVE][SOUTH] = TUNNEL_2;
  connections[TUNNEL_2][EAST] = BOSS_CAVE;

  // Weapons inside the four boxes
  int boxWeapons[4] = {SWORD, AXE, CROSSBOW, RIFLE};

  // Track opened boxes and collected weapons
  bool boxOpened[4] = {};
  bool weaponTaken[4] = {};

  // Player inventory
  bool hasWeapon[NUM_WEAPONS] = {};

  int boxRooms[4] = {TUNNEL_1, TUNNEL_1, TUNNEL_2, TUNNEL_2};
  // PLAYER HEALTH
  // PLAYER INFORMATION
  string playerName;
  string playerClass;
  string classChoice;

  // PLAYER HEALTH
  int MAX_HEALTH = 100;
  int playerHealth = 100;

  // PLAYER DAMAGE BONUS
  int bonusDamage = 0;

  // POTIONS
  int healthPotions = 1;
  int POTION_HEALING = 30;

  // MONSTER HEALTH
  int monsterHealth[NUM_ROOMS] = {};

  monsterHealth[WET_CAVE] = 70;
  monsterHealth[DRY_CAVE] = 60;
  monsterHealth[COLD_CAVE] = 85;
  monsterHealth[BOSS_CAVE] = 150;

  // MONSTER NAMES
  string monsterNames[NUM_ROOMS];

  monsterNames[WET_CAVE] = "Cave Beast";
  monsterNames[DRY_CAVE] = "Sand Monster";
  monsterNames[COLD_CAVE] = "Ice Monster";
  monsterNames[BOSS_CAVE] = "Demon Boss";

  // MONSTER DESCRIPTIONS
  string monsterDescriptions[NUM_ROOMS];

  monsterDescriptions[WET_CAVE] =
      "A towering, moss-covered predator crouches near the water. Its "
      "glowing eyes never leave you.";
  monsterDescriptions[DRY_CAVE] =
      "A shifting body of sand and bone rises from the dunes. Twin red "
      "lights burn in its unfinished face.";
  monsterDescriptions[COLD_CAVE] =
      "A massive creature encased in blue frost charges through the ice. "
      "Steam escapes from every breath.";
  monsterDescriptions[BOSS_CAVE] =
      "A towering demon steps from the shadows, its ember-bright eyes fixed "
      "on you. The air grows heavy as it raises its claws to strike.";

  // MONSTER ATTACK DAMAGE
  int monsterDamage[NUM_ROOMS] = {};

  monsterDamage[WET_CAVE] = 5;
  monsterDamage[DRY_CAVE] = 4;
  monsterDamage[COLD_CAVE] = 6;
  monsterDamage[BOSS_CAVE] = 10;

  // WEAPON DAMAGE
  int weaponDamage[NUM_WEAPONS] = {
      5,  // sword
      6,  // crossbow
      7,  // axe
      10, // rifle
  };
  const int BARE_HAND_DAMAGE = 2;
  // CHARACTER CREATION
  clearScreen();

  cout << "============================================" << endl;
  cout << "           THE FORGOTTEN KEEPER             " << endl;
  cout << "============================================" << endl;
  cout << "\n  Some things are better left undisturbed." << endl;
  cout << "\n           Created by Daniel Silvermane" << endl;
  cout << "============================================" << endl;

  // PLAYER NAME
  cout << "\nEnter your character's name: ";
  getline(cin, playerName);

  // CLASS SELECTION
  while (playerClass.empty()) {

    cout << "\nSelect your character class:" << endl;
    cout << "1. Warrior" << endl;
    cout << "2. Ranger" << endl;
    cout << "3. Healer" << endl;

    cout << "\nEnter your choice: ";

    if (!(cin >> classChoice)) {
      return 0;
    }

    if (classChoice == "1") {

      playerClass = "Warrior";
      MAX_HEALTH = 120;
      bonusDamage = 2;
      healthPotions = 1;
    } else if (classChoice == "2") {

      playerClass = "Ranger";
      MAX_HEALTH = 90;
      bonusDamage = 4;
      healthPotions = 1;
    } else if (classChoice == "3") {

      playerClass = "Healer";
      MAX_HEALTH = 100;
      bonusDamage = 0;
      healthPotions = 3;
      POTION_HEALING = 40;
    } else {
      cout << "Invalid class! Please try again." << endl;
    }
  }

  // SET STARTING HEALTH
  playerHealth = MAX_HEALTH;

  // DISPLAY CHARACTER INFORMATION
  cout << "\nWelcome, " << playerName << "!" << endl;
  cout << "Class: " << playerClass << endl;
  cout << "Health: " << playerHealth << endl;
  cout << "Bonus Damage: " << bonusDamage << endl;
  cout << "Health Potions: " << healthPotions << endl;

  cout << "\nYour adventure begins!" << endl;
  int currentRoom = CAVE_ENTERANCE;
  bool gameRunning = true;
  bool playerDefeated = false;
  bool pauseNextTurn = false;

  while (gameRunning) {
    // PAUSE ONLY WHEN NEEDED
    if (pauseNextTurn) {

      cin.ignore(numeric_limits<streamsize>::max(), '\n');

      cout << "\nPress ENTER to continue...";

      string pauseInput;

      if (!getline(cin, pauseInput)) {
        break;
      }
    }

    // CLEAR PREVIOUS SCREEN
    clearScreen();

    // DEFAULT TO PAUSING AFTER AN ACTION
    pauseNextTurn = true;
    // GAME TITLE
    cout << "============================================" << endl;
    cout << "           THE FORGOTTEN KEEPER             " << endl;
    cout << "============================================" << endl;

    // PLAYER INFORMATION
    cout << "\nPLAYER INFORMATION" << endl;
    cout << "--------------------------------------------" << endl;

    cout << "Name:         " << playerName << endl;
    cout << "Class:        " << playerClass << endl;
    cout << "Health:       " << playerHealth << "/" << MAX_HEALTH << endl;
    cout << "Damage Bonus: +" << bonusDamage << endl;
    cout << "Potions:      " << healthPotions << endl;

    // PLAYER HEALTH BAR
    cout << "Health Bar:   [";

    int healthBars = (playerHealth * 20) / MAX_HEALTH;

    for (int i = 0; i < 20; i++) {

      if (i < healthBars) {
        cout << "#";
      } else {
        cout << "-";
      }
    }

    cout << "]" << endl;

    // LOW HEALTH WARNING
    if (playerHealth <= MAX_HEALTH / 4) {
      cout << "\nWARNING: Your health is low!" << endl;
    }

    // CURRENT LOCATION
    cout << "\n============================================" << endl;
    cout << "LOCATION: " << roomNames[currentRoom] << endl;
    cout << "============================================" << endl;

    cout << roomDescriptions[currentRoom] << endl;

    // MONSTER INFORMATION
    if (monsterHealth[currentRoom] > 0) {

      cout << "\nENEMY INFORMATION" << endl;
      cout << "--------------------------------------------" << endl;

      cout << "Enemy:  " << monsterNames[currentRoom] << endl;
      cout << "Health: " << monsterHealth[currentRoom] << endl;
      cout << "Damage: " << monsterDamage[currentRoom] << endl;
      cout << monsterDescriptions[currentRoom] << endl;

      cout << "\nType 'attack' to fight!" << endl;
    }

    // GENERAL COMMANDS
    cout << "\n--------------------------------------------" << endl;
    cout << "Commands: inventory | use" << endl;
    cout << "--------------------------------------------" << endl;
    // DISPLAY BOX INFORMATION
    bool hasBoxes = false;

    for (int i = 0; i < 4; i++) {

      if (boxRooms[i] == currentRoom) {

        if (!hasBoxes) {
          cout << "\nBoxes in this room:" << endl;
          hasBoxes = true;
        }

        cout << "Box " << i + 1 << ": ";

        if (weaponTaken[i]) {
          cout << "Empty" << endl;
        } else if (boxOpened[i]) {
          cout << "Opened - " << weaponNames[boxWeapons[i]] << endl;
        } else {
          cout << "Unopened" << endl;
        }
      }
    }

    if (hasBoxes) {
      cout << "Type 'open' to select a box." << endl;
      cout << "Type 'take' to select a weapon." << endl;
    }

    cout << "Exits: ";
    bool hasExits = false;
    for (int dir = 0; dir < NUM_DIRECTIONS; dir++) {
      if (connections[currentRoom][dir] != -1) {
        cout << DIRECTION_NAMES[dir] << " ";
        hasExits = true;
      }
    }
    if (!hasExits) {
      cout << "none";
    }
    cout << endl;

    string command;
    cout << "\nWhat would you like to do? ";
    if (!(cin >> command)) {
      break;
    }

    // Convert command to lowercase
    for (int i = 0; i < command.length(); i++) {
      command[i] = tolower(command[i]);
    }

    // Convert command to lowercase
    for (int i = 0; i < command.length(); i++) {
      command[i] = tolower(command[i]);
    }

    // Find the direction
    int direction = -1;

    for (int i = 0; i < NUM_DIRECTIONS; i++) {
      if (command == DIRECTION_NAMES[i]) {
        direction = i;
        break;
      }
    }

    // OPEN BOX COMMAND
    if (command == "open") {

      bool foundBox = false;

      cout << "\nAvailable boxes:" << endl;

      for (int i = 0; i < 4; i++) {

        if (boxRooms[i] == currentRoom && !boxOpened[i]) {

          cout << i + 1 << ". Box " << i + 1 << endl;
          foundBox = true;
        }
      }

      if (!foundBox) {
        cout << "No unopened boxes here!" << endl;
      } else {

        string boxChoice;
        int selectedBox = -1;

        cout << "0. Cancel" << endl;
        cout << "Which box would you like to open? ";
        cin >> boxChoice;

        for (int i = 0; i < 4; i++) {
          if (boxChoice == to_string(i + 1)) {
            selectedBox = i;
            break;
          }
        }

        if (boxChoice == "0") {
          cout << "You decided not to open a box." << endl;
        } else if (selectedBox >= 0 && boxRooms[selectedBox] == currentRoom &&
                   !boxOpened[selectedBox]) {

          boxOpened[selectedBox] = true;

          cout << "You opened box " << selectedBox + 1 << "!" << endl;

          cout << "Inside you found a " << weaponNames[boxWeapons[selectedBox]]
               << "!" << endl;
        } else {
          cout << "That box is not available!" << endl;
        }
      }
    }
    // TAKE WEAPON COMMAND
    else if (command == "take") {

      bool foundWeapon = false;

      cout << "\nAvailable weapons:" << endl;

      for (int i = 0; i < 4; i++) {

        if (boxRooms[i] == currentRoom && boxOpened[i] && !weaponTaken[i]) {

          cout << i + 1 << ". " << weaponNames[boxWeapons[i]] << " (Box "
               << i + 1 << ")" << endl;

          foundWeapon = true;
        }
      }

      if (!foundWeapon) {
        cout << "No available weapons to collect!" << endl;
      } else {

        string weaponChoice;
        int selectedBox = -1;

        cout << "0. Cancel" << endl;
        cout << "Which weapon would you like to take? ";
        cin >> weaponChoice;

        for (int i = 0; i < 4; i++) {
          if (weaponChoice == to_string(i + 1)) {
            selectedBox = i;
            break;
          }
        }

        if (weaponChoice == "0") {
          cout << "You decided to leave the weapons." << endl;
        } else if (selectedBox >= 0 && boxRooms[selectedBox] == currentRoom &&
                   boxOpened[selectedBox] && !weaponTaken[selectedBox]) {

          int weapon = boxWeapons[selectedBox];

          hasWeapon[weapon] = true;
          weaponTaken[selectedBox] = true;

          cout << "You picked up the " << weaponNames[weapon] << "!" << endl;
        } else {
          cout << "That weapon is not available!" << endl;
        }
      }
    }

    // INVENTORY COMMAND
    else if (command == "inventory") {

      cout << "Your inventory:" << endl;

      bool empty = true;

      for (int i = 0; i < NUM_WEAPONS; i++) {

        if (hasWeapon[i]) {
          cout << weaponNames[i] << endl;
          empty = false;
        }
      }
      if (healthPotions > 0) {
        cout << "Health Potion x" << healthPotions << endl;
        empty = false;
      }
      if (empty) {
        cout << "Your inventory is empty!" << endl;
      }
    }
    // USE ITEM COMMAND
    else if (command == "use") {

      string itemChoice;

      cout << "What would you like to use? ";
      cin >> itemChoice;

      // Convert selection to lowercase
      for (int i = 0; i < itemChoice.length(); i++) {
        itemChoice[i] = tolower(itemChoice[i]);
      }

      if (itemChoice == "potion" || itemChoice == "healthpotion") {

        if (healthPotions <= 0) {
          cout << "You do not have any health potions!" << endl;
        } else if (playerHealth >= MAX_HEALTH) {
          cout << "Your health is already full!" << endl;
        } else {

          int oldHealth = playerHealth;

          playerHealth += POTION_HEALING;

          if (playerHealth > MAX_HEALTH) {
            playerHealth = MAX_HEALTH;
          }

          healthPotions--;

          cout << "\nYou drink a health potion!" << endl;
          cout << "You restored " << playerHealth - oldHealth << " health!"
               << endl;

          cout << "Your health is now " << playerHealth << "/" << MAX_HEALTH
               << endl;

          cout << "Health potions remaining: " << healthPotions << endl;
        }
      } else {
        cout << "You cannot use that item!" << endl;
      }
    }

    // PLAYER ATTACK COMMAND
    else if (command == "attack") {

      if (monsterHealth[currentRoom] <= 0) {
        cout << "There is no monster to fight here!" << endl;
      } else {

        // PLAYER WEAPON SELECTION
        int bestWeapon = -1;
        bool useBareHands = false;

        cout << "\nSelect your weapon:" << endl;

        for (int i = 0; i < NUM_WEAPONS; i++) {

          if (hasWeapon[i]) {

            cout << i + 1 << ". " << weaponNames[i]
                 << " - Damage: " << weaponDamage[i] + bonusDamage << endl;
          }
        }

        cout << NUM_WEAPONS + 1 << ". Bare hands - Damage: "
             << BARE_HAND_DAMAGE + bonusDamage << endl;

        string weaponChoice;

        cout << "0. Cancel attack" << endl;
        cout << "Which weapon would you like to use? ";
        cin >> weaponChoice;

        if (weaponChoice == "0") {
          cout << "You canceled your attack." << endl;
          continue;
        }

        for (int i = 0; i < NUM_WEAPONS; i++) {

          if (weaponChoice == to_string(i + 1) && hasWeapon[i]) {

            bestWeapon = i;
            break;
          }
        }
        if (weaponChoice == to_string(NUM_WEAPONS + 1)) {
          useBareHands = true;
        }
        // CHECK IF WEAPON SELECTION IS VALID
        if (bestWeapon == -1 && !useBareHands) {
          cout << "Invalid weapon selection!" << endl;
        } else {

          // PLAYER ATTACKS
          cout << "\n"
               << playerName << " attacks the " << monsterNames[currentRoom]
               << " with "
               << (useBareHands ? "bare hands" : "a " + weaponNames[bestWeapon])
               << "!" << endl;

          // CALCULATE TOTAL PLAYER DAMAGE
          int totalDamage = (useBareHands ? BARE_HAND_DAMAGE
                                          : weaponDamage[bestWeapon]) +
                            bonusDamage;

          // DAMAGE MONSTER
          monsterHealth[currentRoom] -= totalDamage;

          // DISPLAY DAMAGE
          cout << playerName << " dealt " << totalDamage << " damage!" << endl;

          // CHECK IF MONSTER IS DEFEATED
          if (monsterHealth[currentRoom] <= 0) {

            monsterHealth[currentRoom] = 0;

            cout << "\nYou defeated the " << monsterNames[currentRoom] << "!"
                 << endl;

            // FINAL GAME ENDING
            if (currentRoom == BOSS_CAVE && monsterHealth[WET_CAVE] == 0 &&
                monsterHealth[DRY_CAVE] == 0 && monsterHealth[COLD_CAVE] == 0) {

              cout << "\n========================================" << endl;
              cout << "       THE CURSE OF THE KEEPER" << endl;
              cout << "========================================" << endl;

              cout << "\nAs the Demon falls, the cave grows silent." << endl;

              cout << "With its final breath, the Demon begins to speak."
                   << endl;

              cout << "\n\"Foolish mortal...\"" << endl;

              cout << "\"I was never here to harm your kind.\"" << endl;

              cout << "\"I was the Keeper of these caves.\"" << endl;

              cout << "\"The creatures you slaughtered were its guardians.\""
                   << endl;

              cout << "\"You entered our home, stole our belongings," << endl;

              cout << "and murdered those who sought only to defend it.\""
                   << endl;

              cout << "\nThe ground begins to shake beneath your feet." << endl;

              cout << "The tunnels collapse, sealing every escape." << endl;

              cout << "A darkness begins to consume your body." << endl;

              cout << "\n\"Every cave must have a Keeper.\"" << endl;

              cout << "\"By taking my life, you have inherited my curse.\""
                   << endl;

              cout << "\"Now you shall remain here for eternity.\"" << endl;

              cout << "\nYour weapons fall from your hands." << endl;
              cout << "Your humanity slowly fades away." << endl;

              cout << "You realize the Demon was not the monster..." << endl;

              cout << "\nYou were." << endl;

              cout << "\n========================================" << endl;
              cout << "       YOUR FATE HAS BEEN SEALED" << endl;
              cout << "========================================" << endl;

              cout << "\nName: " << playerName << endl;
              cout << "Former Class: " << playerClass << endl;
              cout << "New Class: Keeper of the Cave" << endl;
              cout << "Sentence: Eternity" << endl;

              cout << "\nYour adventure has ended." << endl;
              cout << "Your punishment has only just begun." << endl;

              cout << "\n             THE END" << endl;

              gameRunning = false;
              continue;
            }

            // REWARD FOR DEFEATING REGULAR MONSTERS
            healthPotions++;

            cout << "The monster dropped a health potion! You now have "
                 << healthPotions << "." << endl;
          }
          // CHECK IF ALL REQUIRED MONSTERS ARE DEFEATED
          if (monsterHealth[currentRoom] > 0) {

            // MONSTER FIGHTS BACK
            cout << "\nThe " << monsterNames[currentRoom] << " attacks you!"
                 << endl;

            playerHealth -= monsterDamage[currentRoom];

            cout << "The monster dealt " << monsterDamage[currentRoom]
                 << " damage!" << endl;

            if (playerHealth <= 0) {

              playerHealth = 0;

              cout << "\nYou have been defeated!" << endl;
              cout << "GAME OVER!" << endl;

              playerDefeated = true;
              gameRunning = false;
            } else {
              cout << "Your remaining health: " << playerHealth << endl;
            }
          }

          if (currentRoom != BOSS_CAVE && monsterHealth[WET_CAVE] == 0 &&
              monsterHealth[DRY_CAVE] == 0 && monsterHealth[COLD_CAVE] == 0) {
            roomNames[BOSS_CAVE] = "Boss Cave";
            roomDescriptions[BOSS_CAVE] =
                "A vast chamber of black stone opens before you. Chains hang "
                "from the ceiling, and the Demon Boss waits in the darkness.";
            cout << "\nYou hear a loud rumbling sound!" << endl;
            cout << "The door to the Boss Cave has opened!" << endl;
            cout << "You may now challenge the Demon Boss!" << endl;
          }
        }
      }
    }

    // MOVEMENT COMMAND
    else if (direction != -1) {

      int nextRoom = connections[currentRoom][direction];

      // CHECK IF DIRECTION IS VALID
      if (nextRoom == -1) {

        cout << "You cannot go that way!" << endl;
      }

      // CHECK IF BOSS CAVE IS LOCKED
      else if (nextRoom == BOSS_CAVE &&
               (monsterHealth[WET_CAVE] > 0 || monsterHealth[DRY_CAVE] > 0 ||
                monsterHealth[COLD_CAVE] > 0)) {

        cout << "\nThe sealed passage is locked!" << endl;
        cout << "You must defeat the following monsters:" << endl;

        if (monsterHealth[WET_CAVE] > 0) {
          cout << "- Cave Beast" << endl;
        }

        if (monsterHealth[DRY_CAVE] > 0) {
          cout << "- Sand Monster" << endl;
        }

        if (monsterHealth[COLD_CAVE] > 0) {
          cout << "- Ice Monster" << endl;
        }
      }

      // ALLOW PLAYER TO ENTER
      else {

        if (nextRoom == BOSS_CAVE) {
          cout << "\nThe Boss Cave has been unlocked!" << endl;
          cout << "Prepare for your final battle!" << endl;
        }

        currentRoom = nextRoom;

        // DO NOT PAUSE DURING NORMAL MOVEMENT
        if (nextRoom != BOSS_CAVE) {
          pauseNextTurn = false;
        }
      }
    }
  }

  if (!playerDefeated || !cin) {
    break;
  }

  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  string restartChoice;
  cout << "\nWould you like to start over with a new character? (y/n): ";
  if (!getline(cin, restartChoice)) {
    break;
  }

  for (char &choice : restartChoice) {
    choice = tolower(static_cast<unsigned char>(choice));
  }

  if (restartChoice != "y" && restartChoice != "yes") {
    break;
  }
  }

  return 0;
}
