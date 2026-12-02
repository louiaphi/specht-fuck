#include <stdio.h>
#include <stdlib.h>

// must match the words in the interpreter
static const char *words[1048576];

static void init_words(void)
{
    words['>'] = "Birthday";   // idp
    words['<'] = "Herr";   // ddp
    words['+'] = "Happy";   // inc
    words['-'] = "Dr";   // dec
    words['.'] = "Michael";   // out
    words[','] = "Specht";   // in
    words['['] = "Lieber";   // jmpf
    words[']'] = "Lehrer";   // jmpb
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "usage: %s input.bf output.bf\n", argv[0]);
        return 1;
    }

    FILE *in = fopen(argv[1], "rb");
    if (!in) { perror(argv[1]); return 1; }

    FILE *out = fopen(argv[2], "wb");
    if (!out) { perror(argv[2]); fclose(in); return 1; }

    init_words();

    int c;
    int count = 0;
    while ((c = fgetc(in)) != EOF)
    {
        const char *w = words[c];     // c is 0..255 here, so this is a safe index
        if (!w) continue;             // anything else is a comment

        if (count > 0) fputc(' ', out);
        fputs(w, out);
        count++;
    }
    fputc('\n', out);

    fclose(in);
    fclose(out);

    fprintf(stderr, "wrote %d instructions\n", count);
    if (count > 1048576)
        fprintf(stderr, "warning: exceeds the interpreter's  1048576 instruction limit\n");

    return 0;
}