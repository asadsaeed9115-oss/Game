#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <cctype>
#include <cstdlib>
#include <conio.h>
#include <windows.h>
#include "maps.h"
#include "story.h"
#include "audio.h"
using namespace std;

// ---------------------------------------------------------------
//  Everything the player has found or done so far
// ---------------------------------------------------------------
struct Progress {
    bool hasCutters = false;    // Front trunk      -> opens the front door
    bool doorOpen = false;      // padlock cut
    bool hasCrowbar = false;    // Dining room      -> lifts the kitchen board
    bool hasHouseKey = false;   // Kitchen          -> opens the stairs
    bool hasHatchKey = false;   // Bedroom vanity   -> opens the attic hatch
    bool hasGas = false;        // Front yard       -> lets the player re-enter to burn
    bool gasPoured = false;     // Final room       -> lets the player strike the match
    bool houseOnFire = false;
};

enum Ending { NO_ENDING, ENDING_ASHES, ENDING_WALKED_AWAY, ENDING_UNANSWERED };

// ---------------------------------------------------------------
//  Screen helpers
// ---------------------------------------------------------------

// Clears the console without launching a shell, so there is no flicker.
void clearScreen() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(console, &info)) {
        system("cls");                  // fallback if the console can't be queried
        return;
    }
    DWORD cells = info.dwSize.X * info.dwSize.Y;
    DWORD written;
    COORD home = {0, 0};
    FillConsoleOutputCharacterA(console, ' ', cells, home, &written);
    FillConsoleOutputAttribute(console, info.wAttributes, cells, home, &written);
    SetConsoleCursorPosition(console, home);
}

void waitForKey() {
    cout << "\n[Press any key to continue]" << flush;
    _getch();
}

void showStory(const string& id) {
    clearScreen();
    getstory(id);
    waitForKey();
}

bool confirm(const string& question) {
    cout << "\n" << question << " [Y/N] " << flush;
    return tolower(_getch()) == 'y';
}

// The controls for the current scene. Locked things say so until the player has the item.
string controlsFor(const string& room, const Progress& p) {
    vector<string> c;

    if (room == "Front") {
        c.push_back(p.hasCutters ? "[E] Check Trunk" : "[E] Open Trunk (Get Bolt Cutters)");
        if (p.doorOpen)        c.push_back("[F] Enter Front Door");
        else if (p.hasCutters) c.push_back("[F] Cut Padlock & Enter Front Door");
        else                   c.push_back("[F] Enter Front Door [LOCKED]");
        c.push_back("[L] Get in the Car & Drive Away");
    }
    else if (room == "Hallway") {
        c.push_back("[E] Inspect Doll [?] (Story Note)");
        c.push_back("[A] Parlor (Left)  |  [D] Dining Room (Right)");
        c.push_back(string("[W] Stairs (Ahead)") + (p.hasHouseKey ? "" : " [LOCKED]")
                    + "  |  [S] Exit to Yard (Back)");
    }
    else if (room == "Parlor") {
        c.push_back("[E] Inspect Fireplace [?] (Note)");
        c.push_back("[C] Use Thermal Camera  |  [D] Hallway (Right)");
    }
    else if (room == "Dinning") {
        c.push_back(p.hasCrowbar ? "[E] Read Table Note [?]" : "[E] Read Table Note [?] / Take Crowbar");
        c.push_back("[W] Kitchen (Ahead)  |  [A] Hallway (Left)");
    }
    else if (room == "Kitchen") {
        c.push_back(string("[E] Pry Loose Board [?]") + (p.hasCrowbar ? "" : " (Need a Tool)"));
        c.push_back("[S] Dining Room (Back)");
    }
    else if (room == "Bedroom") {
        c.push_back("[E] Look in Mirror [?] (Key & Note)");
        c.push_back(string("[W] Closet Ceiling Hatch") + (p.hasHatchKey ? "" : " [LOCKED]")
                    + "  |  [S] Hallway (Back)");
    }
    else if (room == "Attic") {
        c.push_back("[E] Step in Chalk Circle [?] (Memory)");
        c.push_back("[S] Climb Down Hatch (Back)");
    }
    else if (room == "Nursery") {
        c.push_back("[E] Inspect Crib [?] (Final Truth Note)");
        c.push_back("[D] Hidden Stairs Out (Right)");
    }
    else if (room == "FrontYa") {
        c.push_back("[E] Take Gasoline Canisters [?]");
        c.push_back(string("[W] Re-enter Front Door (Ahead)") + (p.hasGas ? "" : " (Need Gasoline)"));
        c.push_back("[L] Walk Away & Drive Off");
    }
    else if (room == "Final") {
        c.push_back(string("[E] Pour Gasoline") + (p.gasPoured ? " (Done)" : ""));
        c.push_back(string("[F] Strike Match & Ignite") + (p.gasPoured ? "" : " (Pour First)"));
        c.push_back(p.houseOnFire ? "[S] Turn Around & Exit Door to Watch House Burn"
                                  : "[S] Turn Around & Leave");
    }

    string out;
    for (size_t i = 0; i < c.size(); ++i)
        out += string(i == 0 ? "\tCONTROLS: " : "\t          ") + c[i] + "\n";
    return out;
}

// ---------------------------------------------------------------
//  Game
// ---------------------------------------------------------------
int main() {
    Progress p;
    Ending ending = NO_ENDING;
    bool running = true;

    string room = "Front";
    string message;                 // feedback line shown under the map
    set<string> storyPlayed;        // each story note plays only once

    // the story continues when the player finds a note (first time only)
    auto readNote = [&](const string& id) {
        if (storyPlayed.insert(id).second) showStory(id);
    };

    // end the game with a final note
    auto finish = [&](Ending e, const string& id) {
        showStory(id);
        ending = e;
        running = false;
    };

    playMusic("soundtrack");
    readNote("Front");              // opening scene

    while (running) {
        // 1. show
        clearScreen();
        getmaps(room == "Final" && p.houseOnFire ? "FinalFire" : room);
        cout << controlsFor(room, p);
        if (!message.empty()) cout << "\n>> " << message << "\n";
        message.clear();
        cout << "\n[Q] Quit\n";

        // 2. read
        int raw = _getch();
        if (raw == 0 || raw == 224) {   // arrow/function keys send two codes
            _getch();
            continue;
        }
        char key = (char)tolower(raw);

        // 3. update
        if (key == 'q') {
            if (confirm("Quit the game?")) running = false;
            continue;
        }

        if (room == "Front") {
            if (key == 'e') {
                if (!p.hasCutters) {
                    p.hasCutters = true;
                    message = "You open the trunk and take the bolt cutters.";
                } else message = "The trunk is empty.";
            }
            else if (key == 'f') {
                if (!p.hasCutters) message = "The front door is padlocked. You need something to cut it.";
                else {
                    message = p.doorOpen ? "You step back inside."
                                         : "Snap. The padlock falls away and the door creaks open.";
                    p.doorOpen = true;
                    room = "Hallway";
                }
            }
            else if (key == 'l') {
                if (confirm("Drive away and leave Blackwood Estate behind?"))
                    finish(ENDING_UNANSWERED, "EndEarly");
            }
        }
        else if (room == "Hallway") {
            if (key == 'e') {
                readNote("Hallway");
                message = "A porcelain doll stares back at you. A note is tucked into its dress.";
            }
            else if (key == 'a') room = "Parlor";
            else if (key == 'd') room = "Dinning";
            else if (key == 's') room = "Front";
            else if (key == 'w') {
                if (!p.hasHouseKey) message = "The stairs are blocked by a rusted lock. You need a key.";
                else {
                    message = "The rusted key turns. You climb the stairs.";
                    room = "Bedroom";
                }
            }
        }
        else if (room == "Parlor") {
            if (key == 'e') {
                readNote("Parlor");
                message = "The fireplace is cold, but something was burned here long ago.";
            }
            else if (key == 'c') message = "Through the thermal camera, a cold shape sits on the sofa.";
            else if (key == 'd') room = "Hallway";
        }
        else if (room == "Dinning") {
            if (key == 'e') {
                readNote("Dinning");
                if (!p.hasCrowbar) {
                    p.hasCrowbar = true;
                    message = "You read the note on the table and take the crowbar from the sideboard.";
                } else message = "The note on the table is the only thing left here.";
            }
            else if (key == 'w') room = "Kitchen";
            else if (key == 'a') room = "Hallway";
        }
        else if (room == "Kitchen") {
            if (key == 'e') {
                if (!p.hasCrowbar) message = "A floorboard is loose, but you can't lift it by hand.";
                else if (!p.hasHouseKey) {
                    p.hasHouseKey = true;
                    readNote("Kitchen");
                    message = "You pry up the board and find a rusted key and a note.";
                } else message = "Nothing else is under the board.";
            }
            else if (key == 's') room = "Dinning";
        }
        else if (room == "Bedroom") {
            if (key == 'e') {
                if (!p.hasHatchKey) {
                    p.hasHatchKey = true;
                    readNote("Bedroom");
                    message = "Your face is in the mirror, but it blinks late. A key and a note lie in the vanity.";
                } else message = "You avoid looking at the mirror again.";
            }
            else if (key == 'w') {
                if (!p.hasHatchKey) message = "The closet hatch is locked.";
                else {
                    message = "The hatch opens and you climb into the attic.";
                    room = "Attic";
                }
            }
            else if (key == 's') room = "Hallway";
        }
        else if (room == "Attic") {
            if (key == 'e') {
                readNote("Attic");
                message = "You step into the chalk circle. The floor shifts, and hidden stairs open below.";
                room = "Nursery";
            }
            else if (key == 's') room = "Bedroom";
        }
        else if (room == "Nursery") {
            if (key == 'e') {
                readNote("Nursery");
                message = "You inspect the crib. The note beside it changes everything.";
            }
            else if (key == 'd') {
                message = "The hidden stairs lead out of the house.";
                room = "FrontYa";
            }
        }
        else if (room == "FrontYa") {
            if (key == 'e') {
                readNote("FrontYa");
                if (!p.hasGas) {
                    p.hasGas = true;
                    message = "You take the gasoline canisters.";
                } else message = "You already have the gasoline.";
            }
            else if (key == 'w') {
                if (!p.hasGas) message = "You can't burn a house with bare hands. Take the gasoline first.";
                else room = "Final";
            }
            else if (key == 'l') {
                if (confirm("Walk away without burning it?"))
                    finish(ENDING_WALKED_AWAY, "EndLeave");
            }
        }
        else if (room == "Final") {
            if (key == 'e') {
                if (p.gasPoured) message = "The floor is already soaked.";
                else {
                    p.gasPoured = true;
                    message = "You pour the gasoline across the floor and stairs.";
                }
            }
            else if (key == 'f') {
                if (!p.gasPoured) message = "Pour the gasoline first.";
                else if (!p.houseOnFire) {
                    p.houseOnFire = true;
                    playMusic("fire");      // the fire track plays only once the house is lit
                    message = "You strike the match. The house catches. Turn around and leave.";
                } else message = "The fire is spreading. Turn around and leave.";
            }
            else if (key == 's') {
                if (p.houseOnFire) finish(ENDING_ASHES, "EndAshes");
                else if (confirm("Leave without setting the house on fire?"))
                    finish(ENDING_WALKED_AWAY, "EndLeave");
            }
        }
    }

    stopMusic();
    clearScreen();
    switch (ending) {
        case ENDING_ASHES:       cout << "THE END\n\nEnding 1 of 3: The Ashes\n"; break;
        case ENDING_WALKED_AWAY: cout << "THE END\n\nEnding 2 of 3: Walking Away\n"; break;
        case ENDING_UNANSWERED:  cout << "THE END\n\nEnding 3 of 3: Unanswered\n"; break;
        default:                 cout << "Goodbye.\n"; break;
    }
    waitForKey();
    return 0;
}
