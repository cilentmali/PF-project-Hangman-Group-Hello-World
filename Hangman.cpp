#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
using namespace std;
/*
*3. Phase 1: Foundation
A working core that already runs: the program must compile, start and demonstrate every deliverable below.
1. Word file loader: Load "category:word" lines, convert words to upper case, skip invalid lines with a warning and line number, and list the categories with their word counts.
2. Game setup: Choose a category (or random) and a random word from it, or the word given in test mode, and show the pattern of underscores.
3. Letter guessing: Accept one letter at a time, refuse non-letters and repeated guesses (without a penalty), reveal every position of a correct letter, and list the wrong letters.
4. Gallows drawing: An ASCII drawing with 7 stages (0 to 6 wrong guesses) shown after every guess.
5. Win, loss and whole-word guess: Win when all letters are revealed, lose at 6 wrong guesses (show the word). A whole-word guess wins at once if right and costs 2 wrong guesses if wrong.
*/
void loadfile( string category) {
   // based on catgory , load file accordingly,convert to uppercase,skip lines which are invalid ie empty lines or containg charecters not in alphabet
}

int main() {

    cout << "Lets Start Hangman" << endl;
    cout << "goooooo";
    return 0;
}