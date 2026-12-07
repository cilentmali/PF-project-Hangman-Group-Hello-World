#include <cstring>
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <cstdlib>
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
struct Word{
    string category;
    string word;
};
void loadfile(Word words[],int &count) {
   // based on catgory , load file accordingly,convert to uppercase,skip lines which are invalid ie empty lines or containg charecters not in alphabet
    ifstream file("words.txt");
    if (!file) {
        cout << "Error opening file" << endl;
        system("cd");
        return ;
    }
        string line;
        int lineno=0;
        while (getline(file, line)) {
            lineno++;
            int pos=-1;
            for (int i = 0; i < line.length(); i++) {
                if (line[i] == ':') {
                    pos = i;
                    break;
                }
            }
            if (pos == -1) {
                cout <<"Invalid Line "<< lineno << endl;
                continue;
            }
            string cat;
            string word;
            for (int i = 0; i < pos; i++) {
                cat += line[i];
            }
            for (int i = pos + 1; i < line.length(); i++) {
                word += line[i];
            }
            if (cat==""||word=="") {
                cout <<"Invalid line "<<lineno<< endl;
                continue;
            }
            bool valid = true;
            for (int i = 0; i < cat.length(); i++) {
                if (!(cat[i] >= 'a' && cat[i] <= 'z')&& !(cat[i] >= 'A' && cat[i] <= 'Z')) {
                    valid = false;
                    break;
                }
            }
            for (int i = 0; i < word.length(); i++) {
                if (word[i] >= 'a' && word[i] <= 'z') {
                    word[i] = word[i] - 32;
                }
                if (word[i] < 'A' || word[i] > 'Z') {
                    valid = false;
                    break;
                }
            }
            if (valid==false) {
                cout<<"invalid line "<<lineno<< endl;
                continue;
            }
            if (count==500) {
                cout <<"Word storage is full"<<endl;
                break;
            }
            words[count].category = cat;
            words[count].word = word;
            count++;
        }

file.close();
        }

void showcategory(Word words[],int count) {
    string cat[500];
    int wordscount[500]={0};
    int categorycount=0;
    for (int i = 0; i < count; i++) {
        bool found = false;
        for (int j = 0; j <  categorycount; j++) {
         if (words[i].category == cat[j]) {
             wordscount[j]++;
             found = true;
             break;
         }
        }
        if (found == false) {
            cat[categorycount] = words[i].category;
            wordscount[categorycount]=1;
            categorycount++;
        }
    }
cout<<"available categories "<<endl;
    for (int i = 0; i < categorycount; i++) {
        cout << i + 1 << ". " << cat[i]
                 << " (" << wordscount[i] << " words)" << endl;
    }


}
void selectWord(Word words[], int count, string &secretWord,string &pattern) {
 if (count == 0) {
     cout << "No word Available" << endl;
     return;
 }

    showcategory(words, count);
string cat[500];
    int categorycount=0;
for (int i = 0; i < count; i++) {
    bool found = false;
    for (int j = 0; j <  categorycount; j++) {
        if (words[i].category == cat[j]) {
            found = true;
            break;
        }
    }

    if (found == false) {
        cat [categorycount] = words[i].category;
        categorycount++;
    }
}
    // Ask player to select category
    cout << categorycount+1<< ".Random category" << endl;
    int choice;
    cout << "Enter your choice for category"<<endl;
    cin >> choice;
    while (choice<1 || choice>categorycount+1) {
        cout << "Invalid  category choice"<<endl;
    }
string selectedCategory;
  if (choice== categorycount+1) {
      int randomcategory;
      randomcategory = rand() % categorycount;
      selectedCategory = cat[randomcategory];
  }
    else {
        selectedCategory = cat[choice-1];
    }
cout << "selected categry is "<< selectedCategory << endl;
 int total =0;
    for (int i = 0; i < count; i++) {
        if (words[i].category == selectedCategory) {
            total++;//agr same category ha phir
        }
    }
int randomindex = rand() % total;
    int current =0;
    for (int i = 0; i < count; i++) {
        if (words[i].category == selectedCategory) {
            if (current == randomindex) {
                secretWord = words[i].word;
                break;
            }
            current++;
        }

    }
pattern = "";
    for (int i = 0; i < secretWord.length(); i++) {
        pattern += "_";
    }


}
bool guessletter(char letter,string word,string &pattern) {
    bool found = false;
    for (int i = 0; i < word.length(); i++) {
        if (letter == word[i]) {
            pattern[i] = letter;
            found = true;
        }
    }
return found;
}
void drawHangman(int wronggusses) {
string stages[] ={
    R"(
   -------
    |   |
        |
        |
        |
        |
============= )",
     R"(
   -------
    |   |
    O   |
        |
        |
        |
============= )",
     R"(
  --------
    |   |
    O   |
    |   |
        |
        |
============= )",
     R"(
   -------
    |   |
    O   |
   /|   |
        |
        |
============= )",
     R"(
   -------
    |   |
    O   |
   /|\  |
        |
        |
============= )",
     R"(
    -------
    |   |
    O   |
   /|\  |
        |
        |
============= )",
     R"(
  --------
    |   |
    O   |
   /|\  |
   /    |
        |
============= )",
     R"(
  --------
    |   |
    O   |
   /|\  |
   / \  |
        |
============= )",
};
cout << stages[wronggusses] << endl;









}
void playgame(string secretWord,string pattern) {
string guessedletter="";
    string wrongletter="";
    int wronggusses=0;
    while (pattern != secretWord && wronggusses < 6) {
        cout<<"\nWord: ";
        for (int i = 0; i < pattern.length(); i++) {
            cout << pattern[i] << " ";
        }
        cout<<"\nWrong Letters: "<< wrongletter << endl;
        cout <<"Wrong guesses: "<< wronggusses << endl;
        string input = "";
        cout << "Enter a letter: ";
        if (!(cin>>input)) {
            return;
        }
        if (input.length()!= 1) {
            cout << "Enter only 1 letter: ";
            continue;
        }
      char letter=input[0];
        if (letter>='a' && letter<='z') {
            letter = letter - 32;
        }
        if (letter < 'A' || letter > 'Z') {
            cout << "Invalid letter!" << endl;
            continue;
        }
        bool repeat = false;
        for (int i = 0; i < guessedletter.length(); i++) {
            if (guessedletter[i] == letter) {
                repeat = true;
                break;
            }
        }
        if (repeat==true) {
            cout<<"You already guessed letter!"<<endl;
            continue;
        }
        guessedletter += letter;
        if (guessletter(letter,secretWord,pattern)) {
      cout<<"Correct Guess!"<<endl;
        }
        else {
            cout<<"Wrong Guess!"<<endl;
            wrongletter+=letter;
            wronggusses++;
        }
drawHangman(wronggusses);
    }
    if (pattern == secretWord) {
        cout << "Congratulations! You won!" << endl;
    }
    else {
        cout << "You lost!" << endl;
    }
    cout << "Secret Word: " << secretWord << endl;
}
int main() {
    srand(time(0));

    Word words[500];
    int count = 0;

    loadfile(words, count);
    cout << "Total Words: " << count << endl;

    if (count == 0) {
        cout << "No valid words found. Check words.txt and try again." << endl;
        return 1;
    }

    string secretWord;
    string pattern;

    selectWord(words, count, secretWord, pattern);
    playgame(secretWord, pattern);

    return 0;
}