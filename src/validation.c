#include "stockvault.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

/* ------------------------------------------------------------------
   Low level helpers
   ------------------------------------------------------------------ */

static int lineTooLong = 0;

/* Reads one full line from stdin. Newline is removed. Anything that does
   not fit in the buffer is discarded and lineTooLong is set. */
static int readLine(char input[], size_t size)
{
    int ch;
    size_t len;

    lineTooLong = 0;

    if (fgets(input, (int)size, stdin) == NULL)
        return 0;

    len = strlen(input);

    if (len > 0 && input[len - 1] == '\n')
        input[len - 1] = '\0';
    else
    {
        lineTooLong = 1;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }

    /* tolerate Windows style line endings */
    len = strlen(input);
    if (len > 0 && input[len - 1] == '\r')
        input[len - 1] = '\0';

    return 1;
}

/* Removes leading and trailing whitespace in place. */
static void trim(char s[])
{
    size_t start = 0, len;

    while (s[start] != '\0' && isspace((unsigned char)s[start]))
        start++;

    if (start > 0)
        memmove(s, s + start, strlen(s + start) + 1);

    len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';
}

/* Reads a line into a temporary buffer, trims it and rejects empty input.
   Returns 1 on success. Prints its own error message otherwise. */
static int readNonEmpty(char buf[], size_t size)
{
    if (!readLine(buf, size))
    {
        if (feof(stdin))
            exit(0);   /* input stream closed (e.g. Ctrl+Z / Ctrl+D): quit instead of looping forever */
        clearerr(stdin);
        printf("\nInput error. Please try again.\n");
        return 0;
    }

    trim(buf);

    if (buf[0] == '\0')
    {
        printf("\nInput cannot be empty. Please try again.\n");
        return 0;
    }

    return 1;
}

/* ------------------------------------------------------------------
   Menu choices (single character, read as a full line)
   ------------------------------------------------------------------ */

char getMenuChoice(char message[])
{
    char buf[100];

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readNonEmpty(buf, sizeof(buf)))
            continue;

        /* more than one character can never be a valid menu choice */
        if (buf[1] != '\0' || lineTooLong)
            return '\0';

        return buf[0];
    }
}

/* ------------------------------------------------------------------
   Numbers
   ------------------------------------------------------------------ */

int getInteger(char message[], int min, int max)
{
    char input[100], *end;
    long value;

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readNonEmpty(input, sizeof(input)))
            continue;

        if (lineTooLong)
        {
            printf("\nPlease enter a valid whole number.\n");
            continue;
        }

        errno = 0;
        value = strtol(input, &end, 10);

        if (errno == ERANGE || end == input || *end != '\0')
        {
            printf("\nPlease enter a valid whole number (digits only).\n");
            continue;
        }
        if (value < min || value > max)
        {
            printf("\nEnter a number between %d and %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

float getFloat(char message[], float min, float max)
{
    char input[100], *end;
    float value;
    int i, dots, digits;

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readNonEmpty(input, sizeof(input)))
            continue;

        /* only plain decimals such as 25 or 25.50 are accepted */
        dots = 0;
        digits = 0;
        for (i = 0; input[i] != '\0'; i++)
        {
            if (isdigit((unsigned char)input[i]))
                digits++;
            else if (input[i] == '.')
                dots++;
            else
            {
                digits = 0;
                dots = 99;
                break;
            }
        }

        if (lineTooLong || digits == 0 || dots > 1)
        {
            printf("\nPlease enter a valid number (digits and one decimal point only).\n");
            continue;
        }

        errno = 0;
        value = strtof(input, &end);

        if (errno == ERANGE || end == input || *end != '\0' || !isfinite(value))
        {
            printf("\nPlease enter a valid number.\n");
            continue;
        }
        if (value < min || value > max)
        {
            printf("\nEnter a value between %.2f and %.2f.\n", min, max);
            continue;
        }
        return value;
    }
}

/* ------------------------------------------------------------------
   Text
   kind: 0 = any text, 1 = name, 2 = person name, 3 = category, 4 = code
   ------------------------------------------------------------------ */

static int validText(const char s[], int kind, const char **why)
{
    int i, hasLetter = 0, hasAlnum = 0;

    for (i = 0; s[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)s[i];

        if (c == '|' || c < 32 || c > 126)
        {
            *why = "Only normal printable characters are allowed (no | symbol).";
            return 0;
        }
        if (isalpha(c)) hasLetter = 1;
        if (isalnum(c)) hasAlnum = 1;

        switch (kind)
        {
        case 1:
            if (!isalnum(c) && !strchr(" .,'-&()/#+", c))
            {
                *why = "Use only letters, numbers, spaces and . , ' - & ( ) / # +";
                return 0;
            }
            break;
        case 2:
            if (!isalpha(c) && !strchr(" .'-", c))
            {
                *why = "Use only letters, spaces and . ' - (no digits).";
                return 0;
            }
            break;
        case 3:
            if (!isalpha(c) && !strchr(" &-/,", c))
            {
                *why = "Use only letters, spaces and & - / , (no digits).";
                return 0;
            }
            break;
        case 4:
            if (!isalnum(c) && !strchr("-/_", c))
            {
                *why = "Use only letters, numbers and - / _ (no spaces).";
                return 0;
            }
            break;
        }
    }

    if ((kind == 2 || kind == 3) && !hasLetter)
    {
        *why = "It must contain at least one letter.";
        return 0;
    }
    if ((kind == 1 || kind == 4) && !hasAlnum)
    {
        *why = "It must contain at least one letter or number.";
        return 0;
    }
    return 1;
}

static void getText(char message[], char input[], int size, int kind)
{
    char buf[256];
    const char *why = "";

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readNonEmpty(buf, sizeof(buf)))
            continue;

        if (lineTooLong || (int)strlen(buf) >= size)
        {
            printf("\nInput is too long (maximum %d characters). Please try again.\n", size - 1);
            continue;
        }

        if (!validText(buf, kind, &why))
        {
            printf("\nInvalid input. %s\n", why);
            continue;
        }

        strcpy(input, buf);
        return;
    }
}

void getString(char message[], char input[], int size)   { getText(message, input, size, 0); }
void getName(char message[], char input[], int size)     { getText(message, input, size, 1); }
void getPersonName(char message[], char input[], int size) { getText(message, input, size, 2); }
void getCategory(char message[], char input[], int size) { getText(message, input, size, 3); }
void getCode(char message[], char input[], int size)     { getText(message, input, size, 4); }

/* Phone: optional leading +, then 10 to 13 digits. Digits only, no letters. */
void getPhone(char message[], char input[], int size)
{
    char buf[100];
    int i, digits;

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readNonEmpty(buf, sizeof(buf)))
            continue;

        digits = 0;
        for (i = (buf[0] == '+') ? 1 : 0; buf[i] != '\0'; i++)
        {
            if (!isdigit((unsigned char)buf[i]))
            {
                digits = -1;
                break;
            }
            digits++;
        }

        if (lineTooLong || digits < 0)
        {
            printf("\nInvalid phone number. Use digits only (an optional + at the start is allowed).\n");
            continue;
        }
        if (digits < 10 || digits > 13)
        {
            printf("\nInvalid phone number. It must have 10 to 13 digits.\n");
            continue;
        }
        if ((int)strlen(buf) >= size)
        {
            printf("\nPhone number is too long. Please try again.\n");
            continue;
        }

        strcpy(input, buf);
        return;
    }
}

/* Email: name@domain.tld with a restricted set of characters. */
void getEmail(char message[], char input[], int size)
{
    char buf[100];
    char *at, *dot;
    int i, ok;

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readNonEmpty(buf, sizeof(buf)))
            continue;

        ok = !lineTooLong && (int)strlen(buf) < size;
        at = strchr(buf, '@');

        if (ok && (at == NULL || at == buf || strchr(at + 1, '@') != NULL))
            ok = 0;

        if (ok)
        {
            for (i = 0; buf[i] != '\0'; i++)
            {
                unsigned char c = (unsigned char)buf[i];
                if (buf[i] == '@') continue;
                if (!isalnum(c) && !strchr("._%+-", c)) { ok = 0; break; }
            }
        }

        if (ok)
        {
            dot = strrchr(at + 1, '.');
            if (at[1] == '.' || dot == NULL || dot[1] == '\0' || strlen(dot + 1) < 2
                || at[1] == '-' || buf[0] == '.' || strstr(buf, "..") != NULL)
                ok = 0;
        }

        if (!ok)
        {
            printf("\nInvalid email address. Use the format name@example.com (max %d characters).\n", size - 1);
            continue;
        }

        strcpy(input, buf);
        return;
    }
}
