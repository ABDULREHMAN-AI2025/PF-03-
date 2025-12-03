#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int id;
    char name[100];
    char batch[20];
    char type[20];
    char regDate[20];
    char dob[20];
    char interest[20];
} Student;

Student *list = NULL;
int size = 0;
int cap = 2;

void grow()
{
    cap *= 2;
    list = realloc(list, cap * sizeof(Student));
}

int findIndex(int id)
{
    for (int i = 0; i < size; i++)
        if (list[i].id == id)
            return i;
    return -1;
}

void load()
{
    FILE *fp = fopen("members.txt", "r");
    if (!fp)
        return;

    Student s;
    while (fscanf(fp, "%d %s %s %s %s %s %s",
                  &s.id, s.name, s.batch, s.type,
                  s.regDate, s.dob, s.interest) == 7)
    {
        if (size == cap)
            grow();
        list[size++] = s;
    }
    fclose(fp);
}

void save()
{
    FILE *fp = fopen("members.txt", "w");
    for (int i = 0; i < size; i++)
        fprintf(fp, "%d %s %s %s %s %s %s\n",
                list[i].id, list[i].name, list[i].batch, list[i].type,
                list[i].regDate, list[i].dob, list[i].interest);
    fclose(fp);
}

void add()
{
    Student s;

    printf("Enter ID: ");
    scanf("%d", &s.id);
    if (findIndex(s.id) != -1)
        return;

    printf("Enter Name: ");
    scanf("%s", s.name);

    printf("Enter Batch: ");
    scanf("%s", s.batch);

    printf("Enter Membership Type: ");
    scanf("%s", s.type);

    printf("Enter Registration Date: ");
    scanf("%s", s.regDate);

    printf("Enter DOB: ");
    scanf("%s", s.dob);

    printf("Enter Interest: ");
    scanf("%s", s.interest);

    if (size == cap)
        grow();
    list[size++] = s;

    save();
}

void update()
{
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);

    int i = findIndex(id);
    if (i == -1)
        return;

    printf("Enter new Batch: ");
    scanf("%s", list[i].batch);

    printf("Enter new Type: ");
    scanf("%s", list[i].type);

    save();
}

void del()
{
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    int i = findIndex(id);
    if (i == -1)
        return;

    for (int j = i; j < size - 1; j++)
        list[j] = list[j + 1];

    size--;
    save();
}

void view()
{
    for (int i = 0; i < size; i++)
        printf("%d %s %s %s %s %s %s\n",
               list[i].id, list[i].name, list[i].batch, list[i].type,
               list[i].regDate, list[i].dob, list[i].interest);
}

void report()
{
    char batch[20], type[20];
    printf("Enter Batch: ");
    scanf("%s", batch);

    printf("Enter Membership Type: ");
    scanf("%s", type);

    for (int i = 0; i < size; i++)
        if (strcmp(list[i].batch, batch) == 0 &&
            strcmp(list[i].type, type) == 0)
            printf("%d %s %s %s\n",
                   list[i].id, list[i].name, list[i].batch, list[i].type);
}

int main()
{
    list = malloc(cap * sizeof(Student));
    load();

    int ch;

    while (1)
    {
        printf("\n1 Add\n2 Update\n3 Delete\n4 View All\n5 Report\n6 Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        if (ch == 1)
            add();
        else if (ch == 2)
            update();
        else if (ch == 3)
            del();
        else if (ch == 4)
            view();
        else if (ch == 5)
            report();
        else if (ch == 6)
            break;
    }

    save();
}
