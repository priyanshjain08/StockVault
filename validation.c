#include "stockvault.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

static int readLine(char input[], size_t size)
{
    int ch;
    size_t len;

    if (fgets(input, (int)size, stdin) == NULL)
        return 0;

    len = strlen(input);

    if (len > 0 && input[len - 1] == '\n')
        input[len - 1] = '\0';
    else
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
    return 1;
}

int getInteger(char message[], int min, int max)
{
    char input[100], *end;
    long value;

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readLine(input, sizeof(input)))
        {
            clearerr(stdin);
            printf("\nInput error. Please try again.\n");
            continue;
        }

        end = input;
        while (isspace((unsigned char)*end)) end++;
        if (*end == '\0')
        {
            printf("\nInput cannot be empty. Please try again.\n");
            continue;
        }

        errno = 0;
        value = strtol(end, &end, 10);
        while (isspace((unsigned char)*end)) end++;

        if (errno == ERANGE || end == input || *end != '\0')
        {
            printf("\nPlease enter a valid whole number.\n");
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

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readLine(input, sizeof(input)))
        {
            clearerr(stdin);
            printf("\nInput error. Please try again.\n");
            continue;
        }

        end = input;
        while (isspace((unsigned char)*end)) end++;
        if (*end == '\0')
        {
            printf("\nInput cannot be empty. Please try again.\n");
            continue;
        }

        errno = 0;
        value = strtof(end, &end);
        while (isspace((unsigned char)*end)) end++;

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

void getString(char message[], char input[], int size)
{
    int i, hasText;

    while (1)
    {
        if (message && message[0])
            printf("%s", message);

        if (!readLine(input, (size_t)size))
        {
            clearerr(stdin);
            printf("\nInput error. Please try again.\n");
            continue;
        }

        hasText = 0;
        for (i = 0; input[i] != '\0'; i++)
        {
            if (!isspace((unsigned char)input[i]))
            {
                hasText = 1;
                break;
            }
        }

        if (!hasText)
        {
            printf("\nInput cannot be empty. Please try again.\n");
            continue;
        }
        return;
    }
}


/* Read one visible menu/confirmation character and consume the rest of its line.
   This keeps scanf-style menu input from leaving a newline for fgets(). */
char readCharInput(void)
{
    int ch;
    int choice;

    do
    {
        ch = getchar();
    } while (ch != EOF && (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n'));

    if (ch == EOF)
        return '\0';

    choice = ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;

    return (char)choice;
}
