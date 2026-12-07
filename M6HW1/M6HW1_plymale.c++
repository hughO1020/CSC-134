// CSC 134
// M6HW1 - Project Prototype
// Hugh
// The Abandoned House

#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Room numbers
const int FRONT_ENTRANCE = 0;
const int LIVING_ROOM = 1;
const int KITCHEN = 2;
const int LIBRARY = 3;
const int BASEMENT = 4;
const int ROOM_COUNT = 5;

// Direction numbers
const int NORTH = 0;
const int EAST = 1;
const int SOUTH = 2;
const int WEST = 3;

// Item numbers
const int RUSTY_KEY = 0;
const int FAMILY_PHOTOGRAPH = 1;
const int ITEM_COUNT = 2;

// Room names
string roomNames[ROOM_COUNT] = {
    "Front Entrance",
    "Living Room",
    "Kitchen",
    "Library",
    "Basement"
};

// Room descriptions
string roomDescriptions[ROOM_COUNT] = {
    "You are standing inside the front entrance. The door behind you is stuck, but you can still move farther into the house.",
    "Dust covers the furniture. A faded sign on the wall reads: Find the family photograph hidden downstairs and bring it back into the light.",
    "The kitchen is quiet. Old cabinets hang open, and you notice a heavy locked door leading down to the basement.",
    "Books are scattered across the floor. A small table sits beside the window.",
    "The basement is cold and dark. On a shelf, you can see an old family photograph."
};

// Room connections
// Directions: NORTH, EAST, SOUTH, WEST
// -1 means no exit
int connections[ROOM_COUNT][4] = {
    {LIVING_ROOM, -1, -1, -1},
    {-1, KITCHEN, FRONT_ENTRANCE, LIBRARY},
    {-1, -1, BASEMENT, LIVING_ROOM},
    {-1, LIVING_ROOM, -1, -1},
    {KITCHEN, -1, -1, -1}
};

string directionNames[4] = {
    "north", "east", "south", "west"
};

string itemNames[ITEM_COUNT] = {
    "rusty key",
    "family photograph"
};

string itemDescriptions[ITEM_COUNT] = {
    "A small rusty key. It looks old, but it might still open a lock.",
    "An old photograph of a family standing together outside this house."
};

// Starting item locations
int itemRooms[ITEM_COUNT] = {
    LIBRARY, BASEMENT
};

// Item availability
bool itemAvailable[ITEM_COUNT] = {
    true, true
};

// Player inventory
bool inventory[ITEM_COUNT] = {
    false, false
};

// Function prototypes
void showRoom(int currentRoom);
void showHelp();
void showInventory();
void inspectRoom(int currentRoom);
void takeItem(int currentRoom);
int movePlayer(int currentRoom, int direction);
void playGame();

int main()
{
    cout << "=====================================\n";
    cout << "         THE ABANDONED HOUSE\n";
    cout << "=====================================\n\n";

    cout << "You have entered an abandoned house while looking for a missing family photograph.\n";

    cout << "A note near the entrance says the photograph is somewhere inside.\n";

    cout << "Explore the rooms, collect anything useful, and find a way downstairs.\n\n";

    playGame();

    cout << "\nThanks for playing The Abandoned House!\n";

    return 0;
}

void playGame()
{
    int currentRoom = FRONT_ENTRANCE;
    int choice;
    bool gameOver = false;

    while (!gameOver)
    {
        showRoom(currentRoom);

        cout << "\nWhat would you like to do?\n";
        cout << "1. Move\n";
        cout << "2. Look around / inspect\n";
        cout << "3. Pick up an item\n";
        cout << "4. Check inventory\n";
        cout << "5. Help\n";
        cout << "6. Quit game\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Please enter a number from 1 to 6.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                int direction;

                cout << "\nWhich direction?\n";
                cout << "1. North\n";
                cout << "2. East\n";
                cout << "3. South\n";
                cout << "4. West\n";

                cout << "Enter direction: ";

                if (!(cin >> direction))
                {
                    cout << "Please enter a number from 1 to 4.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                if (direction < 1 || direction > 4)
                {
                    cout << "That is not a valid direction.\n";
                    break;
                }

                currentRoom = movePlayer(currentRoom, direction - 1);

                break;
            }

            case 2:
                inspectRoom(currentRoom);
                break;

            case 3:
                takeItem(currentRoom);

                if (currentRoom == BASEMENT &&
                    inventory[FAMILY_PHOTOGRAPH])
                {
                    cout << "\nYou found the photograph!\n";

                    cout << "You carry it upstairs and step outside into the daylight.\n";

                    cout << "The mystery of the abandoned house is finally solved.\n";

                    cout << "\n========== YOU WIN! ==========\n";

                    gameOver = true;
                }

                break;

            case 4:
                showInventory();
                break;

            case 5:
                showHelp();
                break;

            case 6:
                cout << "You decide to leave the house for now.\n";
                gameOver = true;
                break;

            default:
                cout << "Please choose a number from 1 to 6.\n";
        }
    }
}

void showRoom(int currentRoom)
{
    cout << "\n-------------------------------------\n";

    cout << "Location: " << roomNames[currentRoom] << "\n";

    cout << roomDescriptions[currentRoom] << "\n";

    if (currentRoom == LIBRARY &&
        itemAvailable[RUSTY_KEY])
    {
        cout << "You notice a rusty key sitting on the small table.\n";
    }

    else if (currentRoom == KITCHEN)
    {
        if (!inventory[RUSTY_KEY])
        {
            cout << "The basement door is locked. You may need to find a key.\n";
        }
        else
        {
            cout << "The rusty key should open the basement door.\n";
        }
    }

    else if (currentRoom == BASEMENT &&
             itemAvailable[FAMILY_PHOTOGRAPH])
    {
        cout << "The family photograph is within reach. You should take it.\n";
    }

    cout << "Exits: ";

    bool hasExit = false;

    for (int direction = 0; direction < 4; direction++)
    {
        int nextRoom = connections[currentRoom][direction];

        if (nextRoom != -1)
        {
            if (currentRoom == KITCHEN &&
                direction == SOUTH &&
                !inventory[RUSTY_KEY])
            {
                continue;
            }

            cout << directionNames[direction] << " ";

            hasExit = true;
        }
    }

    if (!hasExit)
    {
        cout << "none";
    }

    cout << "\n-------------------------------------\n";
}

void showHelp()
{
    cout << "\nHOW TO PLAY\n";

    cout << "Explore the house by moving north, east, south, or west.\n";

    cout << "Look around to get clues, pick up items, and check your inventory.\n";

    cout << "You need to find the rusty key in the library to unlock the basement.\n";

    cout << "The goal is to find the family photograph in the basement.\n";
}

void showInventory()
{
    cout << "\nYour inventory:\n";

    bool carryingSomething = false;

    for (int i = 0; i < ITEM_COUNT; i++)
    {
        if (inventory[i])
        {
            cout << "- " << itemNames[i] << "\n";

            carryingSomething = true;
        }
    }

    if (!carryingSomething)
    {
        cout << "Your inventory is empty.\n";
    }
}

void inspectRoom(int currentRoom)
{
    cout << "\nYou take a closer look around the "
         << roomNames[currentRoom] << ".\n";

    if (currentRoom == LIBRARY &&
        itemAvailable[RUSTY_KEY])
    {
        cout << "The key is partly hidden beneath a pile of papers.\n";
    }

    else if (currentRoom == KITCHEN)
    {
        cout << "There is a locked basement door. The keyhole is covered in dust.\n";
    }

    else if (currentRoom == BASEMENT &&
             itemAvailable[FAMILY_PHOTOGRAPH])
    {
        cout << "The photograph shows a family standing in front of this same house.\n";
    }

    else
    {
        cout << "You do not notice anything else important here.\n";
    }
}

void takeItem(int currentRoom)
{
    bool foundItem = false;

    for (int i = 0; i < ITEM_COUNT; i++)
    {
        if (itemRooms[i] == currentRoom &&
            itemAvailable[i])
        {
            inventory[i] = true;

            itemAvailable[i] = false;

            cout << "\nYou picked up the "
                 << itemNames[i] << ".\n";

            cout << itemDescriptions[i] << "\n";

            foundItem = true;

            break;
        }
    }

    if (!foundItem)
    {
        cout << "\nThere is nothing here that you can pick up.\n";
    }
}

int movePlayer(int currentRoom, int direction)
{
    int nextRoom = connections[currentRoom][direction];

    if (nextRoom == -1)
    {
        cout << "\nYou cannot go that way.\n";

        return currentRoom;
    }

    // Check if the basement is locked
    if (currentRoom == KITCHEN &&
        direction == SOUTH &&
        !inventory[RUSTY_KEY])
    {
        cout << "\nThe basement door is locked. You need to find a key first.\n";

        return currentRoom;
    }

    // Unlock the basement with the rusty key
    if (currentRoom == KITCHEN &&
        direction == SOUTH &&
        inventory[RUSTY_KEY])
    {
        cout << "\nYou use the rusty key. The basement door unlocks with a loud click.\n";
    }

    cout << "\nYou move " << directionNames[direction]
         << " into the " << roomNames[nextRoom] << ".\n";

    return nextRoom;
}