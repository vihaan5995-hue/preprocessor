#include"header.h"
 
int main(int argc, char **argv)
{
    if(argc < 2)
    {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    FILE *in = fopen(argv[1], "r");
    if(in==0)
    {
        fprintf(stderr, "error: could not open input file %s\n",argv[1]);
        return 1;
    }

    char op[256];
    char *dot = strrchr(argv[1], '.');
    if(dot)
        snprintf(op, sizeof op, "%.*s.i", (int)(dot - argv[1]), argv[1]);
    else
        snprintf(op, sizeof op, "%s.i", argv[1]);

    FILE *out = fopen(op, "w");
    if(out==0)
    {
        fprintf(stderr, "error: could not create output file %s\n", op);
        fclose(in);
        return 1;
    }

    strip_comment(in, out);
    fclose(in);
    fclose(out);
    return 0;
}