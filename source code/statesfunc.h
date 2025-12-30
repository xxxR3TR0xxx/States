// Juan Montoya
// statesfunc.h
// Purpose: Public interface (struct + prototypes) for US States program.

#include <stdio.h>   // FILE*, printf
#include <stdlib.h>  // atoi
#include <string.h>  // strlen, strcpy, strtok
#include <ctype.h>   // toupper

#define MAX_STATE 100      // max number of states (also used as line buffer in .c)
#define MAX_CAPITAL 30     // max chars for capital string (incl. '\0')
#define MAX_ABB 3          // "AL" + '\0'

// Data record for one state (per spec: 3 strings + 1 int)
typedef struct 
{
    char abb[MAX_ABB];         // state abbreviation (2 chars)
    char state[MAX_STATE];     // state name (fixed-size buffer)
    char capital[MAX_CAPITAL]; // capital name
    int year;                  // year joined the union
} State;

// Utility: remove trailing '\n' from an fgets() string
void cleanup(char input[]);

// Menu: show options and return a valid choice [1..4]
int displaychoice();

// File I/O: read CSV lines into states[], return count of records read
int readstates(FILE *fp, State states[]);

// Actions: list all records
void listalldata(State states[], int count);

// Actions: show one state's full info by abbreviation (user input)
void liststateinfo(State states[], int count, int choice);

// Actions: show a state's capital by abbreviation (user input)
void listcapital(State states[], int count, int choice);

// Output: print one State as CSV
void display(State x);
