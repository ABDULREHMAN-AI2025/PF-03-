#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int id;
    int popularity;
    int recent;
} Book;

Book shelf[100];
int size = 0;
int capacity = 0;
int time_counter = 1;

int find_book_index(int id)
{
    for (int i = 0; i < size; i++)
    {
        if (shelf[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

int find_lru_index()
{
    if (size == 0)
        return -1;

    int lru_index = 0;
    for (int i = 1; i < size; i++)
    {
        if (shelf[i].recent < shelf[lru_index].recent)
        {
            lru_index = i;
        }
    }
    return lru_index;
}

void add_book(int id, int pop)
{
    int index = find_book_index(id);

    if (index != -1)
    {
        shelf[index].popularity = pop;
        shelf[index].recent = time_counter++;
        return;
    }

    if (size == capacity)
    {
        int lru_index = find_lru_index();

        if (lru_index != -1)
        {
            for (int i = lru_index; i < size - 1; i++)
            {
                shelf[i] = shelf[i + 1];
            }
            size--;
        }
    }

    shelf[size].id = id;
    shelf[size].popularity = pop;
    shelf[size].recent = time_counter++;
    size++;
}

void access_book(int id)
{
    int index = find_book_index(id);

    if (index == -1)
    {
        printf("-1\n");
    }
    else
    {
        printf("%d\n", shelf[index].popularity);
        shelf[index].recent = time_counter++;
    }
}

int main()
{
    int Q;
    char op[10];

    if (scanf("%d %d", &capacity, &Q) != 2 || capacity <= 0 || capacity > 100)
    {
        return 1;
    }

    while (Q--)
    {
        if (scanf("%s", op) != 1)
            continue;

        if (strcmp(op, "ADD") == 0)
        {
            int id, pop;
            if (scanf("%d %d", &id, &pop) == 2)
            {
                add_book(id, pop);
            }
        }
        else if (strcmp(op, "ACCESS") == 0)
        {
            int id;
            if (scanf("%d", &id) == 1)
            {
                access_book(id);
            }
        }
    }

    return 0;
}