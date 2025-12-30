//Juan Montoya
//statesfunc.c
// Purpose: Implement helpers for input cleanup, menu, CSV parsing, and lookups.

#include "statesfunc.h"

void cleanup(char input[])
{

    int len = strlen(input);

    // Removes '\n' or '\r' left by fgets() so input ends cleanly for comparisons
    if (len > 0 && input[len-1] == '\n') { input[--len] = '\0'; }
    if (len > 0 && input[len-1] == '\r') { input[--len] = '\0'; }


}

// Show menu, read a line, validate 1–4, loop until valid.
// Returns the numeric option.
int displaychoice()
{
    char choice[32];
    int option = 0;

    while(1)
    {

        printf("Tasks you can perform:\n");
        printf("1. Show all states\n");
        printf("2. List a state's info\n");
        printf("3. List states capital\n");
        printf("4. Quit\n");
        printf("Choice?  ");

        printf("\n"); // prints a blank line before reading
        
        fgets(choice, sizeof(choice), stdin);
        cleanup(choice); //Removes \n from choice

        // Accept exactly one digit between '1' and '4'
        if(strlen(choice) == 1 && choice[0] >= '1' && choice[0] <= '4')
        {
            option = choice[0] - '0'; // char digit -> int
            break;
        }

        else
        {
            printf("Invalid options, please try again\n\n");
        }

    }

    return option;

}



// Read states from CSV lines: "AB,State,Capital,Year"
// Uses strtok() to split on commas; converts last token to int with atoi.
// Returns number of records read
int readstates(FILE *fp, State states[])
{
    char readfile[MAX_STATE];
    int count = 0;

    while(1)
    {
        fgets(readfile, 50, fp);
        if(feof(fp)) break;

        strcpy(states[count].abb, strtok(readfile,",")); // "AB"
        strcpy(states[count].state, strtok(NULL,","));   // "Alabama"
        strcpy(states[count].capital, strtok(NULL,","));  // "Montgomery"
        states[count].year = atoi(strtok(NULL, "\n"));    // "1819" -> 1819
        count++;
    }

    return count;

}

// Iterate and print all records (CSV format)
void listalldata(State states[], int count)
{
    for(int i = 0; i < count; i++)
    {
        display(states[i]);
    }
    printf("\n"); // extra space after full listing
}


// Prompt for 2-letter abbreviation and print the matching capital.
// Case-insensitive: converts input to uppercase before search.
void listcapital(State states[], int count, int choice)
{

    char stateEntry[MAX_CAPITAL]; // buffer for user input (enough for "AL")
    choice = 0; 
    
    printf("What state (abbreviation)\n");
    fgets(stateEntry, sizeof(stateEntry), stdin);
    cleanup(stateEntry);

    if(strlen(stateEntry) == 2)
    {
        // Uppercase user input for case-insensitive compare
        for(int j = 0; j < strlen(stateEntry); j++)
        {
            stateEntry[j] = toupper(stateEntry[j]);
        }
                
        int a = 0; // Flag counter
        for(int i = 0; i < count; i++)
        {
            // Substring check against abb (e.g., "AL" in "AL")
            if(strstr(states[i].abb, stateEntry))
            {
                printf(states[i].capital); //print capital only
                printf("\n\n");
                a += 1; //If a match was found, update a to 1 and DONT activate the if statement below
                //If no match was found, then activate the if statement below
                continue;
            }

        }

        if (a == 0)
        {
            printf("Nothing was found\n\n");
        }

    }

    else
    {
        // Non-2-char input reported as not found
        printf("Nothing was found\n\n");
        return;
            
    }

}

// Prompt for 2-letter abbreviation and print full row (CSV).
// Case-insensitive: converts input to uppercase before search
void liststateinfo(State states[], int count, int choice)
{

    char stateEntry[MAX_CAPITAL]; // buffer for user input (enough for "AL")
    printf("What state (enter abbreviation only)?\n");
    fgets(stateEntry, sizeof(stateEntry), stdin);
    cleanup(stateEntry);
            
    // Uppercase user input for case-insensitive compare
    if(strlen(stateEntry) == 2)
    {
        for(int j = 0; j < strlen(stateEntry); j++)
        {
            stateEntry[j] = toupper(stateEntry[j]);
        }

        int b = 0; // Flag counter
        for(int i = 0; i < count; i++)
        {
            // Substring check against abb; if found, print full record
            if(strstr(states[i].abb, stateEntry))
            {
                display(states[i]);
                printf("\n");
                b += 1; //If a match was found, update a to 1 and DONT activate the if statement below
                //If no match was found, then activate the if statement below
                continue;

            } 
                        
        }

        if(b == 0)
        {
            printf("Nothing was found\n\n");
        }

    }

    else
    {
        // Non-2-char input reported as not found
        printf("Nothing was found\n\n");
        return;
        
    }

}

// Print one state's data in CSV order: abb,state,capital,year
void display(State x)
{
    printf("%s,%s,%s,%d\n", x.abb, x.state, x.capital, x.year);
}

