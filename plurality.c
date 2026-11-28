#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX 9

typedef struct
{
    char *name;
    int votes;
} candidate;

candidate candidates[MAX];
int candidate_count;

bool vote(char *name);
void print_winner(void);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        return 1;
    }

    candidate_count = argc - 1;

    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }

    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
    }

    int voter_count;

    printf("Voters: ");
    if (scanf("%d", &voter_count) != 1 || voter_count < 0)
    {
        printf("Invalid number of voters.\n");
        return 1;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    for (int i = 0; i < voter_count; i++)
    {
        char name[256];

        printf("Name of candidate: ");

        if (fgets(name, sizeof(name), stdin) == NULL)
        {
            return 1;
        }

        name[strcspn(name, "\r\n")] = '\0';

        if (!vote(name))
        {
            printf("Invalid vote.\n");
        }
    }

    print_winner();
    return 0;
}

bool vote(char *name)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i].name, name) == 0)
        {
            candidates[i].votes++;
            return true;
        }
    }

    return false;
}

void print_winner(void)
{
    int max_votes = 0;

    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes > max_votes)
        {
            max_votes = candidates[i].votes;
        }
    }

    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes == max_votes)
        {
            printf("%s\n", candidates[i].name);
        }
    }
}