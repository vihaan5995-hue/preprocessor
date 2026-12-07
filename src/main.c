#include<stdio.h>
int processor(FILE *in, FILE *out);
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
    
    processor(in, stdout);
    fclose(in);
    return 0;
}

int processor(FILE *in, FILE *out)
{
    int ch;
    while((ch=fgetc(in))>-1)
    {
        fputc(ch,out);
    }
    return 0;
}