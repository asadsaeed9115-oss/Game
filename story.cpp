#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "story.h"

using namespace std;

// The note is drawn as wide as the map boxes (68 columns) so every screen lines up.
static const size_t BOX_INNER  = 66;                // space between the two borders
static const size_t TEXT_WIDTH = BOX_INNER - 4;     // two spaces of padding on each side

// Returns the story file for a scene, or an empty string if it has none.
static string storyFileFor(const string& id)
{
    if (id == "Front")     return "The_Arrival.txt";
    if (id == "Hallway")   return "The_Foyer.txt";
    if (id == "Parlor")    return "The_Parlor.txt";
    if (id == "Dinning")   return "The_Dining.txt";
    if (id == "Kitchen")   return "The_Kitchen.txt";
    if (id == "Bedroom")   return "The_Bedroom.txt";
    if (id == "Attic")     return "The_Attic.txt";
    if (id == "Nursery")   return "The_Nursery.txt";
    if (id == "FrontYa")   return "The_Revelation.txt";
    if (id == "EndAshes")  return "The_Ashes.txt";
    if (id == "EndLeave")  return "The_Departure.txt";
    if (id == "EndEarly")  return "The_Unanswered.txt";
    return "";
}

// Splits one note line into lines that fit the box. Bullets ("- ") hang-indent.
static vector<string> wrap(const string& text)
{
    vector<string> lines;
    if (text.empty()) {
        lines.push_back("");
        return lines;
    }

    string indent = (text.compare(0, 2, "- ") == 0) ? "  " : "";
    string current, word;
    istringstream words(text);

    while (words >> word) {
        if (!current.empty() && current.size() + 1 + word.size() > TEXT_WIDTH) {
            lines.push_back(current);
            current = indent + word;
        } else {
            current += (current.empty() ? "" : " ") + word;
        }
    }
    if (!current.empty()) lines.push_back(current);
    return lines;
}

static void printBorder()
{
    cout << "\t+" << string(BOX_INNER, '-') << "+\n";
}

static void printRow(const string& text)
{
    size_t pad = text.size() < TEXT_WIDTH ? TEXT_WIDTH - text.size() : 0;
    cout << "\t|  " << text << string(pad, ' ') << "  |\n";
}

// Prints a story file as a note: first line is the title, the rest are note lines.
void getstory(string RoomAt)
{
    string filename = storyFileFor(RoomAt);

    if (filename.empty())
    {
        cout << "[No story for: " << RoomAt << "]\n";
        return;
    }

    // look in assets/story first, then next to the game
    ifstream file(("assets/story/" + filename).c_str());
    if (!file.is_open())
        file.open(filename.c_str());

    if (!file.is_open())
    {
        cout << "[Story file not found: " << filename << "]\n";
        return;
    }

    string title;
    getline(file, title);
    if (!title.empty() && title[title.size() - 1] == '\r') title.erase(title.size() - 1);

    printBorder();
    printRow(title);
    printBorder();
    printRow("");

    string line;
    while (getline(file, line))
    {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);

        vector<string> rows = wrap(line);
        for (size_t i = 0; i < rows.size(); ++i)
            printRow(rows[i]);
    }

    printRow("");
    printBorder();
}
