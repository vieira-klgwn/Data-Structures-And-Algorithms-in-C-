#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cctype>

using namespace std;

void displayWord(string word, vector<bool>& guessed) {
    for (size_t i = 0; i < word.length(); ++i) {
        if (guessed[i]) {
            cout << word[i] << " ";
        } else {
            cout << "_ ";
        }
    }
    cout << endl;
}

void displayIntro() {
    cout << "******************************************************\n";
    cout << "                Welcome to the Word Guess Game!       \n";
    cout << "******************************************************\n";
    cout << "How to Play:\n";
    cout << "1. You'll be presented with a category and a word from that category.\n";
    cout << "2. Your goal is to guess the word, one letter at a time.\n";
    cout << "3. If you guess a letter correctly, it will be revealed in the word.\n";
    cout << "4. If you guess incorrectly, the game will end and show you your score.\n";
    cout << "5. After the game ends, you'll have the option to play again.\n";
    cout << "6. The word could come from one of the following categories:\n";
    cout << "   - Animals\n   - Teams\n   - Districts\n   - Films\n   - Books\n";
    cout << "Ready? Let’s start the game and have some fun! 🎉\n";
    cout << "******************************************************\n\n";
}


bool guessLetter(char guess, string word, vector<bool>& guessed) {
    bool correctGuess = false;
    for (size_t i = 0; i < word.length(); ++i) {
        if (word[i] == guess && !guessed[i]) {
            guessed[i] = true;
            correctGuess = true;
        }
    }
    return correctGuess;
}

bool checkLetterUsed(char guess, vector<char>& guessedLetters) {
    for (char c : guessedLetters) {
        if (c == guess) {
            return true;
        }
    }
    return false;
}

int main() {
    vector<string> animals = {"elephant", "tiger", "zebra", "koala", "panda", "giraffe", "whale", "frog"};
    vector<string> teams = {"lakers", "bulls", "warriors", "hawks", "heat", "clippers", "bucks", "knicks"};
    vector<string> districts = {"nyarugenge", "gicumbi", "rubavu", "huye", "musanze", "kayonza", "kamonyi", "butare"};
    vector<string> films = {"avatar", "joker", "gladiator", "inception", "titanic", "batman", "matrix", "interstellar"};
    vector<string> books = {"dune", "1984", "pride", "hobbit", "twilight", "frankenstein", "gatsby", "moby"};

    
    vector<vector<string>> categories = {animals, teams, districts, films, books};
    vector<string> categoryNames = {"Animals", "Teams", "Districts", "Films", "Books"};
    
    srand(time(0));
    
    bool continuePlaying = true;
    displayIntro();

    while (continuePlaying) {
        cout << "Choose a category:\n";
        for (size_t i = 0; i < categoryNames.size(); ++i) {
            cout << i + 1 << ". " << categoryNames[i] << endl;
        }

        int choice;
        cout << "Enter the number of your choice: ";
        cin >> choice;
        --choice;

        if (choice < 0 || choice >= categoryNames.size()) {
            cout << "Invalid category.\n";
            continue;
        }

        vector<string> words = categories[choice];
        string selectedWord = words[rand() % words.size()];
        vector<bool> guessed(selectedWord.length(), false);
        vector<char> guessedLetters;

        cout << "You selected the category: " << categoryNames[choice] << endl;
        cout << "Guess the word:\n";
        displayWord(selectedWord, guessed);

        char guess;
        bool gameOver = false;
        int score = 0;

        while (!gameOver) {
            cout << "Enter a letter: ";
            cin >> guess;
            guess = tolower(guess);

            
            if (checkLetterUsed(guess, guessedLetters)) {
                cout << "You've already guessed that letter. Try another one.\n";
                continue;
            }

            guessedLetters.push_back(guess);

          
            if (guessLetter(guess, selectedWord, guessed)) {
                displayWord(selectedWord, guessed);
                score++; 

                bool wordGuessed = true;
                for (bool g : guessed) {
                    if (!g) {
                        wordGuessed = false;
                        break;
                    }
                }
                if (wordGuessed) {
                    cout << "Congratulations! 🏆 You've guessed the word!\n";
                    cout << "Your score: " << score << endl;
                    
                    char playAgain;
                    cout << "Do you want to play again? (y/n): ";
                    cin >> playAgain;
                    if (tolower(playAgain) != 'y') {
                    continuePlaying = false;  
                }
                gameOver = true;
                }
            } else {
                
                cout << "Wrong guess. Game Over  👾 .\n";
                cout << "The correct word was: " << selectedWord << endl;
                cout << "Your score: " << score << endl;




               
                char playAgain;
                cout << "Do you want to play again? (y/n): ";
                cin >> playAgain;
                if (tolower(playAgain) != 'y') {
                    continuePlaying = false;  
                }
                gameOver = true;  
            }
        }
    }

    cout << "Thanks for playing!\n";
    return 0;
}
