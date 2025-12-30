//Juan Montoya
//usastates.c

#include "statesfunc.h"   // include function prototypes and struct definition

int main()
{
    FILE *fp = NULL;          // file pointer for input file
    char infile[40];          // buffer to store filename from user

    printf("What is the name of the file? "); // prompt user for file name
    fgets(infile, sizeof(infile), stdin);     // read file name from user
    cleanup(infile);                          // remove newline at end of input
    fp = fopen(infile, "r");                  // attempt to open file in read mode

    // check if file could not be opened
    if(fp == NULL)
    {
        printf("File not found (due to incorrect reference)\n");
        return 1;  // exit program with error code
    }

    State states[MAX_STATE];        // array of State structs

    int count = readstates(fp, states); // read data from file into struct array
    fclose(fp);                         // close file after reading

    int choice = displaychoice();       // display menu and get first choice from user

    // loop until user chooses option 4 (Quit)
    while(choice != 4)
    {
        if(choice == 1)                 // option 1: list all states
        {
            listalldata(states, count);
        }

        else if(choice == 2)            // option 2: list info for a state
        {
            liststateinfo(states, count, choice);
        }

        else if(choice == 3)            // option 3: list capital of a state
        {
            listcapital(states, count, choice);
        }

        choice = displaychoice();       // prompt user again after each action
    }

    // when user selects Quit
    printf("You just quit the program, goodbye!\n");
    return 0;   // normal program termination
}
