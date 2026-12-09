#include<stdio.h>
int processor(FILE *in, FILE *out);
void strip_comment(FILE *in, FILE *out); 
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
    strip_comment(in, stdout);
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

typedef enum{
    NORMAL,
    IN_STRING,
    IN_CHAR,
    LINE_COMMENT,
    BLOCK_COMMENT 
}mode;

void strip_comment(FILE *in, FILE *out)
{
    int ch,next;
    mode state= NORMAL;
    while((ch=fgetc(in))>-1)
    {
        switch(state){
            case NORMAL: 
                if(ch=='"'){
                    fputc(ch,out);
                    state= IN_STRING;
                }
                else if(ch=='\'')
                {
                    fputc(ch,out);
                    state=IN_CHAR;
                }
                else{
                    fputc(ch,out);
                }
                break;
            case IN_STRING: 
                fputc(ch,out);
                if(ch=='\\')
                {
                    next = fgetc(in);
                    if(next!=EOF)
                    {
                        fputc(next,out);
                    }
                }
                else if(ch=='"')
                {
                    state=NORMAL;
                }
                break;
            case IN_CHAR:
                if(ch=='\\')
                {
                    fputc(ch,out);
                    next=fgetc(in);
                    if(next!=EOF)
                    {
                        fputc(next,out);
                    }
                }
                else if(ch=='\'')
                {
                    state = NORMAL;
                }
                break;
        }
        //fputc(ch,out);
    }

}