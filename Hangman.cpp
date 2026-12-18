#include <cstring>
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <cstdlib>
#include <conio.h>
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
/*4. Phase 2: Completion
Finish all remaining requirements and make the program robust. Everything from Phase 1 must still work.
6. Two-player mode: Player 1 types the secret word with the typed characters hidden (shown as *), validated as letters only, and an optional category; player 2 then guesses.
7. Computer guesser: A mode where the computer guesses a word chosen by the program or typed by the player, using the frequency rule in the scope note and showing how many words are still possible before each guess.
8. Hints: A "hint" command that reveals one hidden letter at the cost of one wrong guess, not allowed when only one wrong guess is left.
9. Statistics and high scores: Save games played, wins, best streak and a top-5 score table (score = 10 x word length + 20 x wrong guesses left) to a file, and show them from the menu.
10. Robustness and complete demo: Menu (play, choose category, two players, computer guesser, statistics, quit), input validation everywhere, a missing or empty word file, and a complete demo.
*/
struct Word{
    string category;
    string word;
};
struct Stats {
    int games = 0;
    int wins = 0;
    int streak = 0;
    int beststreak = 0;
    int scores[5]={0};
};


Stats st;
string language ;
void loadfile(Word words[],int &count) {
   // based on catgory , load file accordingly,convert to uppercase,skip lines which are invalid ie empty lines or containg charecters not in alphabet
    ifstream file;


    if (language == "1") {
        file.open("words.txt");
    }
    else {
        file.open("german.txt");
    }
    if (!file) {
        cout << "Error opening file" << endl;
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
        }//hammad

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


}//hammad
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
        cin >> choice;//fix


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


}//ismail
bool guessletter(char letter,string word,string &pattern) {
    bool found = false;
    for (int i = 0; i < word.length(); i++) {
        if (letter == word[i]) {
            pattern[i] = letter;
            found = true;
        }
    }
return found;
}//Ismail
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
    --------
    |   |
    O   |
   /|\  |
   /    |
        |
=============  )",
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

}//Ismail
void hint(string secretWord,string &pattern,int &wronggusses,string &guessedletter) {
    if (wronggusses >= 5) {
        cout<<"Hint not Allowed"<<endl;
        return;
    }
    for (int i = 0; i < pattern.length(); i++) {
        if (pattern[i] == '_') {
            char letter = secretWord[i];
            guessletter(letter,secretWord,pattern);
            guessedletter += letter;
            wronggusses++;
            cout<<"Hint: "<<letter<<endl;
            break;
        }
    }
}
void highscore(int score) {
    if (score > st.scores[4]) {
        st.scores[4] = score;
        for (int i = 4; i > 0; i--) {
            if (st.scores[i] > st.scores[i-1]) {
                int temp = st.scores[i];
                st.scores[i] = st.scores[i-1];
                st.scores[i-1] = temp;
            }
            else {
                break;
            }
        }
    }
}
void savestats() {
    ofstream file("stats.txt");
    if (!file) {
        cout<<"Save stats file not found"<<endl;
        return;
    }
    file << st.games << endl;
    file << st.wins << endl;
    file << st.streak << endl;
    file << st.beststreak << endl;
    for (int i = 0; i < 5; i++) {
        file << st.scores[i] << endl;
    }

}
void loadstat() {
    ifstream file("stats.txt");
    if (!file) {
        cout<<"Save stats file not found"<<endl;
        return;
    }
    file>>st.games;
    file>>st.wins;
    file>>st.streak;
    file>>st.beststreak;
    for (int i = 0; i < 5; i++) {
        file >> st.scores[i];
    }
}
void updateStats(bool win, int length, int wronggusses) {

    st.games++;

    if (win == true) {

        st.wins++;
        st.streak++;

        if (st.streak > st.beststreak) {
            st.beststreak = st.streak;
        }

        int score = 10 * length + 20 * (6 - wronggusses);

        cout << "Your Score: " << score << endl;
        highscore(score);
    }

    else {
        st.streak = 0;
    }
    savestats();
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
        cout << "Enter a letter or type hint: ";
        if (!(cin>>input)) {
            return;
        }
        if (input == "hint" || input == "HINT") {
            hint(secretWord, pattern, wronggusses, guessedletter);

            drawHangman(wronggusses);
            continue;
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

        updateStats(true, secretWord.length(), wronggusses);
    }
    else {
        cout << "You lost!" << endl;

        updateStats(false, secretWord.length(), wronggusses);
    }

    cout << "Secret Word: " << secretWord << endl;
}//hammad
string getsecretWord(string &category) {
    string secretWord = "";
    cout << "Player 1 enter word: ";
    while (true) {
      int ch = _getch();//getch is used to get a char without showing it on the screec
        if (ch == 13) {//enter key
            if (secretWord.length() == 0) {
                cout << "No word entered." << endl;
                continue;
            }
            cout <<endl;
            break;
        }
        else if ((ch>=65 && ch <= 90) || (ch>=97 && ch <= 122)) //this range checks in ascii wether it is a alpahbet
        {
            if (ch>=97 && ch <= 122) {
                ch = ch - 32;
            }
            secretWord += ch;
            cout << "*";
        }



    }
    cout << "Enter Catogry";
    getline(cin,category);//not optional L0L
    return secretWord;


}
void twoPlayerMode() {
    string secretWord;
    string pattern;
    string category;
    secretWord = getsecretWord(category);

for (int i = 0; i < secretWord.length(); i++) {
    pattern += "_";
}
cout <<"Cateogry is :" << category << endl;
    cout <<"player 2 turn";
    playgame(secretWord, pattern);














}
//INSHALLAH THIS WILL WORK
//computer guesser starts here
struct l {
    char letter;
    int frequency;
};
bool filterWords(string candidate, string pattern,string correctletters,string wrongletters) {

        if (candidate.length() != pattern.length()) {
            return false;
        }
        for (int i = 0; i < candidate.length(); i++) {


           bool isWrongletter;//checks if the char is in wrong letter string wrongletter
          if (      wrongletters.find(candidate[i]) == string::npos) { //.find return an index if it finds that char if it doesnt it returns string::npos
              isWrongletter = false;


          }
            else {
                isWrongletter = true;
                return false;//ye word ko discard ke de ga
            }



            bool isRevealed = pattern[i] != '_';

            if (isRevealed) {

                bool matches = candidate[i] == pattern[i];

                if (matches == false) {
                    return false;
                }
            }// of the candidate letter we check that every letter that has been revealed and pattern are the same

            bool isHidden = pattern[i] == '_';

            if (isHidden) {

                bool alreadyGuessed =
                    correctletters.find(candidate[i]) != string::npos;

                if (alreadyGuessed) {
                    return false;
                }
            } //reject a candidate if it contains an already correctly guessed letter at a position that is still hidden.
        }

        return true;
    }//Ismail
char getBestLetter(string candidates[], int candidateCount,
                   string guessedLetters) {

l arr[26];
    for (int i = 0; i < 26; i++) {
        arr[i].letter = 'A'+i;
        arr[i].frequency = 0;

    }

for (int i = 0; i < candidateCount; i++) {


    bool alreadycounted[26]= {false};
    string words = candidates[i];
    for (int j = 0; j < words.length(); j++) {
        char letter = words[j];
        int index = letter - 'A';//letter index ban gya
        if (guessedLetters.find(letter) == string::npos) {
           if (alreadycounted[index] == false) {
               alreadycounted[index] = true;
               arr[index].frequency++;
           }
        }
        else {

        }
    }

}
    l maxf;
    maxf = arr[0];

    for (int i = 0; i < 26; i++) {
        if (arr[i].frequency > maxf. frequency) {
            maxf = arr[i];
        }
    }
return maxf.letter;



}
void computerguesser(Word words[], int count, string secretWord) {
    string Twords[500];
    string pattern;
    string correctletters;
    string wrongletters;
    string guessedLetters;

    for (int i = 0; i < sizeof(words); i++) {
        if (filterWords(words[i].word,pattern,correctletters,wrongletters)) {
            Twords[i] = words[i].word;
        }
    }

}



    void showstats() {
    cout << "Games Played: " << st.games << endl;
    cout << "Games Won: " << st.wins << endl;
    cout << "Games Lost: " << st.games - st.wins << endl;
    cout << "Best Streak: " << st.beststreak << endl;
    cout<<"Top 5 scores:"<<endl;
    for (int i = 0; i < 5; i++) {
        cout << i+1 << ". " << st.scores[i] << endl;
    }
}


int main() {
    srand(time(0));
    loadstat();
    Word words[500];
    int count =0;
    int choice;
    cout << "Select Word Language" << endl;
    cout << "1. English" << endl;
    cout << "2. German" << endl;
    cout << "Enter your choice: ";
    cin >> language;

    while (language != "1" && language != "2") {
        cout << "Invalid choice! Enter again: ";
        cin >> language;
    }
    loadfile(words,count);
    cout << "Total words: " << count << endl;
    do {
        cout << "1.Single Player"<<endl;
        cout << "2.Two Player"<<endl;
        cout <<"3.Statics"<<endl;
        cout<<"4.Quit"<<endl;
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1) {
            if (count == 0) {
                cout << "No words Available"<< endl;
                continue;
            }
            string secretWord;
            string pattern;

            selectWord(words,count,secretWord,pattern);
            playgame(secretWord,pattern);

        }
        else if (choice == 2) {
            cin.ignore(10000,'\n');
            twoPlayerMode();
        }
        else if (choice == 3) {
            showstats();
        }
        else if (choice == 4) {
           cout<<"Game Over"<<endl;
        }

    }while (choice != 4);

    return 0;
}