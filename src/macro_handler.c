#include "header.h"

#define MAX_PARAMS 8
#define BUF_SIZE   4096
#define MAX_DEPTH  10

typedef struct Macro {
    char name[64];
    int  is_func;                    /* 1 for NAME(args), 0 for simple */
    int  nparams;
    char params[MAX_PARAMS][64];
    char body[1024];
    struct Macro *next;
} Macro;

static Macro *macros = NULL;         /* head of the linked list */

static void expand(const char *s, char *dst, size_t cap, int depth);

static Macro *find_macro(const char *name, size_t len)
{
    for (Macro *m = macros; m; m = m->next)
        if (strlen(m->name) == len && strncmp(m->name, name, len) == 0)
            return m;
    return NULL;
}

/* append n chars of s to dst without overflowing cap */
static void put(char *dst, size_t cap, const char *s, size_t n)
{
    size_t len = strlen(dst);
    if (len + n >= cap)
        n = cap - len - 1;
    memcpy(dst + len, s, n);
    dst[len + n] = '\0';
}

/* p points just after "#define" */
static void define_macro(const char *p)
{
    Macro *m = calloc(1, sizeof *m);
    if (m == NULL)
        return;

    while (*p == ' ' || *p == '\t')
        p++;
    size_t n = 0;
    while ((isalnum((unsigned char)*p) || *p == '_') && n < sizeof m->name - 1)
        m->name[n++] = *p++;

    if (*p == '(')                   /* macro with arguments */
    {
        m->is_func = 1;
        p++;
        while (*p && *p != ')')
        {
            while (*p == ' ' || *p == '\t' || *p == ',')
                p++;
            size_t k = 0;
            while ((isalnum((unsigned char)*p) || *p == '_') && k < 63)
                m->params[m->nparams][k++] = *p++;
            if (k == 0)
                break;
            if (++m->nparams == MAX_PARAMS)
                break;
        }
        while (*p && *p != ')')
            p++;
        if (*p == ')')
            p++;
    }

    while (*p == ' ' || *p == '\t')
        p++;
    strncpy(m->body, p, sizeof m->body - 1);
    size_t len = strlen(m->body);
    while (len > 0 && isspace((unsigned char)m->body[len - 1]))
        m->body[--len] = '\0';       /* trim trailing newline/spaces */

    m->next = macros;
    macros = m;
}

/* q points at '('. Expands the call into dst, returns the position
   just after the matching ')', or NULL if the call is not complete. */
static const char *expand_call(Macro *m, const char *q, char *dst, size_t cap, int depth)
{
    char args[MAX_PARAMS][256] = {{0}};
    int nargs = 0, level = 1;
    size_t k = 0;

    q++;                                         /* skip '(' */
    while (*q)
    {
        if (*q == '(')
            level++;
        else if (*q == ')' && --level == 0)
            break;

        if (*q == ',' && level == 1)
        {
            nargs++;
            k = 0;
        }
        else if (!(k == 0 && (*q == ' ' || *q == '\t')) && nargs < MAX_PARAMS && k < 255)
            args[nargs][k++] = *q;
        q++;
    }
    if (*q != ')')
        return NULL;

    char sub[BUF_SIZE] = "";
    const char *b = m->body;
    while (*b)
    {
        if (isalpha((unsigned char)*b) || *b == '_')
        {
            const char *bs = b;
            while (isalnum((unsigned char)*b) || *b == '_')
                b++;
            int found = -1;
            for (int i = 0; i < m->nparams; i++)
                if (strlen(m->params[i]) == (size_t)(b - bs) &&
                    strncmp(m->params[i], bs, b - bs) == 0)
                    found = i;
            if (found >= 0)
                put(sub, sizeof sub, args[found], strlen(args[found]));
            else
                put(sub, sizeof sub, bs, b - bs);
        }
        else
        {
            put(sub, sizeof sub, b, 1);
            b++;
        }
    }
    expand(sub, dst, cap, depth + 1);            /* rescan for nested macros */
    return q + 1;
}

static void expand(const char *s, char *dst, size_t cap, int depth)
{
    while (*s)
    {
        if (*s == '"' || *s == '\'')             /* string/char literal: copy untouched */
        {
            char quote = *s;
            const char *start = s++;
            while (*s && *s != quote)
            {
                if (*s == '\\' && s[1])
                    s++;
                s++;
            }
            if (*s)
                s++;
            put(dst, cap, start, s - start);
        }
        else if (isdigit((unsigned char)*s))     /* number: copy whole (e.g. 0x1F) */
        {
            const char *start = s;
            while (isalnum((unsigned char)*s) || *s == '.')
                s++;
            put(dst, cap, start, s - start);
        }
        else if (isalpha((unsigned char)*s) || *s == '_')   /* identifier */
        {
            const char *start = s;
            while (isalnum((unsigned char)*s) || *s == '_')
                s++;
            size_t len = s - start;
            Macro *m = (depth < MAX_DEPTH) ? find_macro(start, len) : NULL;

            if (m == NULL)
                put(dst, cap, start, len);
            else if (!m->is_func)
                expand(m->body, dst, cap, depth + 1);
            else
            {
                const char *q = s;
                while (*q == ' ' || *q == '\t')
                    q++;
                const char *after = (*q == '(') ? expand_call(m, q, dst, cap, depth) : NULL;
                if (after)
                    s = after;
                else
                    put(dst, cap, start, len);   /* name without a call: leave as is */
            }
        }
        else
        {
            put(dst, cap, s, 1);
            s++;
        }
    }
}

void process_macros(FILE *in, FILE *out)
{
    char line[BUF_SIZE];
    char result[BUF_SIZE];

    while (fgets(line, sizeof line, in))
    {
        const char *p = line;
        while (*p == ' ' || *p == '\t')
            p++;

        if (strncmp(p, "#define", 7) == 0 && (p[7] == ' ' || p[7] == '\t'))
        {
            define_macro(p + 7);             /* store it; the line is not copied */
            continue;
        }
        result[0] = '\0';
        expand(line, result, sizeof result, 0);
        fputs(result, out);
    }

    while (macros)                           /* free the list */
    {
        Macro *next = macros->next;
        free(macros);
        macros = next;
    }
}