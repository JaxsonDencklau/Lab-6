/*
Jaxson Dencklau
Computer Science 1
Lab 6
11/27/2026
This program reads binary numbers from a file and converts them to decimal. It handles invalid characters and formats the output neatly.
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
//stores one character at a time from the input file
char ch;
//decimal(base - 10) equivalent of the binary number
int decimal = 0;
//tracks whether the program has started reading a binary number
bool started = false;
//tracks whether an invalid character has been found in the current number.
bool bad = false;
//stores the original binary number as text
string binary = "";


int main()
{
    ifstream inputfile;
    inputfile.open("C:/Users/Jdenc/source/repos/Lab 6/BinaryIn.dat");

    // Checking whether the file opened successfully.
    if (!inputfile)
    {
        cout << "Cannot open file" << endl;
        return 1;
    }
	cout << left << setw(30) << "Binary" << setw(10) << "Decimal" << endl;
    //reads one character from the file and stores it in ch
    while (inputfile.get(ch))
    {
        //Checks whether the character currently being read is a newline
        if (ch == '\n')
        {
            //Checks whether the program actually started reading a number
            if (started)
            {

                if (bad)
                {
                    cout << "Bad digit on input" << endl;
                }
                else
                {
					// Displays the binary number and its decimal equivalent in a presentable way
                    cout << left << setw(30) << binary << decimal << endl;
                }
            }

            // Reset variables for the next number
            decimal = 0;
            binary = "";
            started = false;
            bad = false;
        }
        //means the program has not started reading a number yet
        //checks whether the current character is a space
        else if (!started && ch == ' ')
        {
            // Ignore spaces before the number
        }
        else
        {
            //tells the program that it has begun reading a number
            started = true;
            //Checks whether the current character is a valid binary digit (1 or 0)
            if (ch == '0' || ch == '1')
            {
                //Checks whether an invalid character has already been found
                if (!bad)
                {
                    //Adds the current character to the end of the binary string
                    binary += ch;
                    //converts the binary number into its decimal equivalent
                    //converts the char to a number
                    decimal = decimal * 2 + (ch - '0');
					//multiplies the current decimal value by 2 and adds the new digit to it
                }
            }
            else
            {
                //tells the program that the current number contains an invalid character
                bad = true;
            }
        }
    }
	// After the loop, check if a number was being read when the file ended
    if (started)
    {
        if (bad)
        {
            cout << "Bad digit on input" << endl;
        }
        else
        {
            cout << left << setw(30) << binary << decimal << endl;
        }
    }

    inputfile.close();

    return 0;
}