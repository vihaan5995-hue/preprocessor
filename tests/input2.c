#include <stdio.h>

// line comment at the start
int main(void) {
    int a = 1; // trailing comment
    /* single-line block */ int b = 2;
    /* multi-line
       block comment */
    printf("http://not-a-comment.com\n");
    printf("say \"hi\" // still a string\n");
    char c = '"'; /* a quote char above */
    char *s = "a\\"; int z = 3;
    char q = '\''; int w = 4;
    return a/b;
}
