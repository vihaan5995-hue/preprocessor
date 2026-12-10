#include"header.h"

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
                else if(ch=='/')
                {
                    next=fgetc(in);
                    if(next=='/')
                    {
                        state=LINE_COMMENT;
                    }
                    else if(next=='*')
                    {
                        fputc(' ',out);
                        state=BLOCK_COMMENT;
                    }
                    else{
                        fputc(ch,out);
                        if(next!=EOF)
                            ungetc(next,in);
                    }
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
                fputc(ch,out);
                if(ch=='\\')
                {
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
            case LINE_COMMENT:
                if(ch=='\n')
                {
                    fputc(ch,out);
                    state=NORMAL;
                }
                break;
            case BLOCK_COMMENT:
                if(ch=='\n')
                {
                    fputc(ch,out);
                }
                else if(ch=='*')
                {
                    next=fgetc(in);
                    if(next=='/')
                    {
                        state=NORMAL;
                    }
                    else if(next!=EOF)
                    {
                        ungetc(next,in);
                    }
                }
        }
    }
    if(state==BLOCK_COMMENT)
    {
        fprintf(stderr,"error: unterminated block comment\n");
    }
}