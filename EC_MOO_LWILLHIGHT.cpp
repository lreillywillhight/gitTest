/*
Louis Reilly-Willhight
for CS131, Spring 2026, Everett CC

EC MOO game
precursor to Mastermind board game
computer selects 4 numbers, hidden
user selects 4 numbers, feedback:
  B: correct number, correct place
  C: correct number, wrong place
  !: no match
game repeats until win
*/

#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;
int damn; //FUCKCFKOJADCS;OLIKJHSL; KIUSDFVBH IKUHG AB1

//aAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA

//BBBBBBBBBBBBBBBBBBBBBBBBBB


const int BOARDSIZE = 4; //size of game space
const int SCORESIZE = 3; //size of score results, used for sort


//TODO: IMPROVE INPUT METHOD, FILTER BAD INPUT
void GetBoard(int field[]) { //user picks
    // bool validInput = false;
    cout << endl;
    cout << "Please enter positions[" << BOARDSIZE << "][valid 0-9]: ";
    for (int i = 0; i < BOARDSIZE; i++) {
        char tempString;
        cin >> tempString;
        cout << "raw " << static_cast<int>(tempString) << endl;
        if (cin.bad()) {
            cout << "bad input" << endl;
        }
        field[i] = static_cast<int>(tempString);
        //TODO filter inputs
        // cin >> field[i];
        // while ((field[i] > 9) || (field[i] < 0)) {
        //     cout << "bad input, please try again: " << endl;
        //     cin.clear();
        //     cout << "enter a number[0-9]: ";
        //     cin >> field[i];
        // }
        // while ((field[i] < 0) || (field[i] > 9)) { //OR STATEMENT CAUSES MUCHO LAG
        //     cout <<"bad input, please try again: ";
        //     cin.clear();
        //     cin >> field[i];
        // }
    }
}

void PrintPlay(int play[]){ //display user picks
    cout << "\nInput:\n";
    for (int i=0; i<BOARDSIZE; i++) {
        cout << play[i] << " ";
    }
    cout << endl;
}

int GetNum() { // return random number 0-9
    return rand()%10;
}

bool FoundIn(int value, int board[], int index) { // finds duplicates for making game space
    for (int i = 0; i < index; i ++) {
        if (value == board[i]) {
            // cout << "foundin index " << index << " true = " << value << " (duped)" << endl;//test
            return true;
        }
    }
    // cout << "foundin index " << index << " false = " << value << endl; //test
    return false;
}

void MakeBoard (int compBoard[]) { //computer picks
    for (int i = 0; i < BOARDSIZE; i++) { //iterate through board
        compBoard[i] = GetNum(); //update place with random number
        while (FoundIn(compBoard[i], compBoard, i)) { //while number is duplicate
            compBoard[i] = GetNum(); //reupdate
        }
    }    
} 

void CowInPlay(int index, int playerBoard[], int compBoard[], string scoreBoard[]) { //finds matches out of place
    for (int i = 0; i < BOARDSIZE; i++) { //for cows
        if (index != i) {
            if (playerBoard[index] == compBoard[i]) {
                scoreBoard[index] = "C";
            }
        }
    }
}

void BullInPlay(int index, int playerBoard[], int compBoard[], string scoreBoard[]) { //finds matches in place
    if (playerBoard[index] == compBoard[index]) { //for Bulls
        scoreBoard[index] = "B";
    }
}

void MissPlay(int index, string scoreBoard[]) { //default score, no matches
    if (scoreBoard[index] == "") {
        scoreBoard[index] = "!";
    }
}

string CheckWin (string scoreBoard[], string playState) { //checks user board v cpu board for win state
    playState = "win";
    for (int i = 0; i < BOARDSIZE; i++){
        if (scoreBoard[i] != "B") {
            playState = "non";
            // cout << "playstate " << i << " = " << playState << endl;
        }
    }
    // cout << "playstate final: " << playState << endl;
    return playState;
}

void EndPrint(string playState) { //prints results
    if (playState == "win") {
        cout << "WINNER!" << endl;
    }
    else {
        cout << "\nplease try again!\n";
    }
}

void ResetScore(string scoreBoard[]) { //prevents bad scorekeeping during game iterations
    for (int i = 0; i < BOARDSIZE; i++) {
        scoreBoard[i] = "";
    }
}

void sortScore(string scoreBoard[], int countScore[]) { //makes an array for sorted output
    for (int i = 0; i < BOARDSIZE; i++) {
        if (scoreBoard[i] == "B") {
            countScore[0] ++;
        }
        else if (scoreBoard[i] == "C") {
            countScore[1] ++;
        }
        else {
            countScore[2] ++;
        } 
    }            
}

void PrintScore(int countScore[]) { //endgame output
    cout << "Score this round: ";
    for (int i = 0; i < SCORESIZE; i++) {
        for (int j = 0; j < countScore[i]; j++) {
            switch (i) {
                case 0: {
                    cout << "B";
                    break;
                }
                case 1: {
                    cout << "C";
                    break;
                }
                case 2: {
                    cout << "!";
                    break;
                }
            }
            
        }
    }       
    cout << endl;     
}


int main() 
{
    int gameBoard[BOARDSIZE] {}; // 4 values, 0-9 nonrepeating
    int playerBoard[BOARDSIZE] {}; //array for player's input
    string scoreBoard[BOARDSIZE] {}; //scorekeeper, bull(B), cow(C), nil(!)
     
    string playState = ""; //conditional for win/lose

    srand(time(nullptr)); //obligatory random seed
    

    //0-9, length BOARDSIZE, no duplicates
    MakeBoard(gameBoard); //populates gameBoard with cpu picks, before game loop
    
    do { //play until playState == "win" at end

        cout << "\nGAME START\n";

        ResetScore(scoreBoard);//reset for accurate loops

        // debug print
        // cout << "Computer pick:\n"; //test
        // for (int slot : gameBoard) { //test output
        //     cout << slot << " ";
        // }
        // cout << endl;

        GetBoard(playerBoard); //get input from player

        PrintPlay(playerBoard); //prints players input

        for (int i = 0; i < BOARDSIZE; i++) { //reverse order for good overwrite
            MissPlay(i, scoreBoard); //assigns misses, de facto default
            CowInPlay(i, playerBoard, gameBoard, scoreBoard); //assigns cows moo, overwrites previous
            BullInPlay(i, playerBoard, gameBoard, scoreBoard); //assigns bulls MOO, overwrites previous
        }

        playState = CheckWin(scoreBoard, playState); //determines winning state

        //sortedScore
        // 0 = B, 1 = C, 2 = !
        int countScore[SCORESIZE] {};

        sortScore(scoreBoard, countScore);

        PrintScore(countScore);

        EndPrint(playState); //error message based on playState conditional
        
    } while (playState != "win");

    cout << "\n\nEND\n\n";
    return 0;
}



/* ===== SAMPLE OUTPUT =========

GAME START

Please enter positions[4][valid 0-9]: 1234
bad input, please try again: 1
2
3
4

Input:
1 2 3 4 
Score this round: BC!!

please try again!

GAME START

Please enter positions[4][valid 0-9]: 1 5 6 7

Input:
1 5 6 7 
Score this round: CC!!

please try again!

GAME START

Please enter positions[4][valid 0-9]: 5 2 6 7

Input:
5 2 6 7 
Score this round: BCC!

please try again!

GAME START

Please enter positions[4][valid 0-9]: 6 2 5 7

Input:
6 2 5 7 
Score this round: BBC!

please try again!

GAME START

Please enter positions[4][valid 0-9]: 8 2 9 7

Input:
8 2 9 7 
Score this round: BC!!

please try again!

GAME START

Please enter positions[4][valid 0-9]: 6 2 9 8

Input:
6 2 9 8 
Score this round: BB!!

please try again!

GAME START

Please enter positions[4][valid 0-9]: 6 2 7 3

Input:
6 2 7 3 
Score this round: BBBB
WINNER!


END
*/

/* =====CODE GRAVEYARD=====


*/

