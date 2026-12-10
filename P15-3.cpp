#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

const int SIZE = 5;
const int FREE = 0;
const int NUM_BALLS = 75;

void randomize(int arr[], int size);
void makeCard(int card[][SIZE]);
void printCard(int card[][SIZE]);
 
char bingoLetter(int number); 
bool onCard(int card[][SIZE], int number); 

int main()
{
    srand(time(0));

    int card[SIZE][SIZE];
    makeCard(card);
    printCard(card);

    int calls[NUM_BALLS];

    for (int i = 0; i < NUM_BALLS; i++)
        calls[i] = i + 1;

    randomize(calls, NUM_BALLS);

    string line;

    cout << "\nPress Enter for the next call, "
        << "A for all the rest, or Q to quit:\n";

    bool autoPlay = false;
    int callsMade = 0;
    int onYourCard = 0;

    for (int i = 0; i < NUM_BALLS; i++)
    {
        if (!autoPlay)
        {
            getline(cin, line);

            if (line == "Q" || line == "q")
                break;

            if (line == "A" || line == "a")
                autoPlay = true;
        }

        int number = calls[i];

        cout << "Call " << (i + 1) << ": "
            << bingoLetter(number)
            << "-" << number;

        if (onCard(card, number))
        {
            cout << "  On your card!";
            onYourCard++;
        }

        cout << endl;

        callsMade++;
    }

    cout << "\nCalls made: " << callsMade << endl;
    cout << "On your card: " << onYourCard << endl;

    return 0;
}

void randomize(int arr[], int size)
{
    for (int i = size - 1; i >= 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = arr[j];
        arr[j] = arr[i];
        arr[i] = temp;
    }
}

void makeCard(int card[][SIZE])
{
    int nums[15];

    for (int c = 0; c < SIZE; c++)
    {
        for (int i = 0; i < 15; i++)
            nums[i] = 15 * c + i + 1;

        randomize(nums, 15);

        for (int r = 0; r < SIZE; r++)
            card[r][c] = nums[r];
    }

    card[2][2] = FREE;
}

void printCard(int card[][SIZE])
{
    cout << "\n";
    cout << setw(5) << "B"
        << setw(5) << "I"
        << setw(5) << "N"
        << setw(5) << "G"
        << setw(5) << "O" << endl;

    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if (r == 2 && c == 2)
                cout << setw(5) << "FREE";
            else
                cout << setw(5) << card[r][c];
        }

        cout << endl;
    }
}

char bingoLetter(int number)
{
    return "BINGO"[(number - 1) / 15];
}

bool onCard(int card[][SIZE], int number)
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if (card[r][c] == number)
                return true;
        }
    }

    return false;
}