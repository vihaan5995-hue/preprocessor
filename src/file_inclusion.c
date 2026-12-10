#include"header.h"

void process_includes(FILE *in, FILE *out)   // returns 0 on success, 1 on error
{
    char line[1024];

    while (fgets(line, sizeof line, in))
    {
        char *p = line;
        while (*p == ' ' || *p == '\t')
            p++;

        if (strncmp(p, "#include", 8) != 0)
        {
            fputs(line, out);              
            continue;
        }

        char *start = strchr(p, '<');
        char *end = start ? strchr(start, '>') : NULL;
        if (start == NULL || end == NULL)
        {
            fputs(line, out);            
            continue;
        }

        char name[256];
        size_t len = end - start - 1;
        if (len >= sizeof name)
            len = sizeof name - 1;
        memcpy(name, start + 1, len);
        name[len] = '\0';

        FILE *inc = fopen(name, "r");
        if (inc == NULL)
        {
            fprintf(stderr, "warning: could not open include file %s, line kept\n", name);
            fputs(line, out);
            continue;
        }
        strip_comment(inc, out);
        fclose(inc);
    }
}
