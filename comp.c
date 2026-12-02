#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <ctype.h>
#include <stdbool.h>


// commands are replaced by words with spaces between them
// names: 
char idp[] = "Birthday"; // inc data pointer
char ddp[] = "Herr"; // dec data pointer
char inc[] = "Happy"; // inc val at dp
char dec[] = "Dr"; // dec val at dp
char out[] = "Michael"; // output byte at dp
char  in[] = "Specht"; // set dp to input
char jmpf[] = "Lieber";
char jmpb[] = "Lehrer";

char *dictionary[8];

int instructions[1048576];
char *code_path;
FILE* f;

int dp = 0;
int ip = 0;
uint8_t data[1048576];

int instruction_count = 0;
int jump[ 1048576];   // jump[i] = index of the matching bracket for instruction i

// returns the opcode (index into dictionary) or -1 if the word is unknown
int lookup_command(const char *word)
{
    for (int i = 0; i < 8; i++)
        if (strcmp(dictionary[i], word) == 0)
            return i;
    return -1;
}

void read_code()
{
    f = fopen(code_path, "rb");
    if (!f)
    {
        perror("fopen");
        exit(1);
    }

    char word[64];
    int len = 0;
    int c;

    do
    {
        c = fgetc(f);

        if (c == EOF || isspace(c))      // separator: spaces, tabs, newlines
        {
            if (len > 0)                 // a word just ended
            {
                word[len] = '\0';
                int op = lookup_command(word);
                if (op < 0)
                {
                    fprintf(stderr, "unknown command: '%s'\n", word);
                    exit(1);
                }
                if (instruction_count >= 1024)
                {
                    fprintf(stderr, "program too long\n");
                    exit(1);
                }
                instructions[instruction_count++] = op;
                len = 0;
            }
        }
        else
        {
            if (len >= (int)sizeof(word) - 1)
            {
                fprintf(stderr, "word too long\n");
                exit(1);
            }
            word[len++] = (char)c;
        }
    } while (c != EOF);

    fclose(f);
}

void parse_code()
{
    int stack[1048576];
    int sp = 0;

    for (int i = 0; i < instruction_count; i++)
    {
        if (instructions[i] == 6)            // jmpf: remember where the loop opens
        {
            stack[sp++] = i;                 // can't overflow: at most 1024 instructions
        }
        else if (instructions[i] == 7)       // jmpb: pair with the most recent open
        {
            if (sp == 0)
            {
                fprintf(stderr, "unmatched jmpb at instruction %d\n", i);
                exit(1);
            }
            int open = stack[--sp];
            jump[open] = i;
            jump[i] = open;
        }
    }

    if (sp != 0)
    {
        fprintf(stderr, "unmatched jmpf at instruction %d\n", stack[sp - 1]);
        exit(1);
    }
}

void run_code()
{
    while (ip < instruction_count)
    {
        int opcode = instructions[ip];
        switch (opcode)
        {
            case (0):
                dp++;
                break;
            case (1):
                dp--;
                break;
            case (2):
                data[dp]++;
                break;
            case (3):
                data[dp]--;
                break;
            case (4):
                putchar(data[dp]);
                break;
            case (5):
                data[dp] = (uint8_t)getchar();
                break;
            case (6):
                if (data[dp] == 0) ip = jump[ip];
                break;
            case (7):
                if (data[dp] != 0) ip = jump[ip];
            default:
                exit(1);
        }
        ip++;
        if (dp < 0 || dp > 1048576)
        {
            fprintf(stderr, "data pointer out of range: %d\n", dp);
            exit(1);
        }
    }
}

void start()
{
    // probably a faster way but...
    dictionary[0] = idp;
    dictionary[1] = ddp;
    dictionary[2] = inc;
    dictionary[3] = dec;
    dictionary[4] = out;
    dictionary[5] = in;
    dictionary[6] = jmpf;
    dictionary[7] = jmpb;
}

int main(int argc, const char** argv)
{
    code_path = argv[1];
    start();
    read_code();
    parse_code();
    run_code();
    return 0;
}