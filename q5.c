#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 5

char **lines = NULL;
int count = 0;
int capacity = 0;

void initialize_buffer();
void freeAll();
void printAllLines();
int grow_buffer();
void insertLine(int index, const char *text);
void deleteLine(int index);
void shrinkToFit();
int saveBuffer(const char *filename);
int loadBuffer(const char *filename);
int get_line_input(char *buffer, size_t max_len);

void initialize_buffer()
{
    lines = (char **)malloc(INITIAL_CAPACITY * sizeof(char *));
    if (lines == NULL)
    {
        perror("Error allocating initial buffer");
        exit(EXIT_FAILURE);
    }
    capacity = INITIAL_CAPACITY;
    count = 0;
}

void freeAll()
{
    for (int i = 0; i < count; i++)
    {
        free(lines[i]);
    }
    free(lines);
    lines = NULL;
    count = 0;
    capacity = 0;
}

int grow_buffer()
{
    if (count < capacity)
    {
        return 1;
    }

    int new_capacity = capacity * 2;
    char **new_lines = (char **)realloc(lines, new_capacity * sizeof(char *));

    if (new_lines == NULL)
    {
        perror("Error growing buffer");
        return 0;
    }

    lines = new_lines;
    capacity = new_capacity;
    return 1;
}

void printAllLines()
{
    if (count == 0)
    {
        printf("--- Buffer is empty ---\n");
        return;
    }
    printf("--- Current Buffer (%d lines, Capacity %d) ---\n", count, capacity);
    for (int i = 0; i < count; i++)
    {
        printf("[%d]: %s\n", i + 1, lines[i]);
    }
    printf("--------------------------------------------\n");
}

void insertLine(int index, const char *text)
{
    if (index < 1 || index > count + 1)
    {
        printf("Error: Index out of bounds (1 to %d)\n", count + 1);
        return;
    }

    if (!grow_buffer())
        return;

    size_t len = strlen(text);
    char *new_line = (char *)malloc(len + 1);
    if (new_line == NULL)
    {
        perror("Error allocating memory for new line");
        return;
    }
    strcpy(new_line, text);

    int actual_index = index - 1;
    if (actual_index < count)
    {
        memmove(&lines[actual_index + 1], &lines[actual_index], (count - actual_index) * sizeof(char *));
    }

    lines[actual_index] = new_line;
    count++;
    printf("Line inserted at position %d.\n", index);
}

void deleteLine(int index)
{
    if (index < 1 || index > count)
    {
        printf("Error: Index out of bounds (1 to %d)\n", count);
        return;
    }

    int actual_index = index - 1;

    free(lines[actual_index]);

    if (actual_index < count - 1)
    {
        memmove(&lines[actual_index], &lines[actual_index + 1], (count - 1 - actual_index) * sizeof(char *));
    }

    count--;
    printf("Line %d deleted.\n", index);
}

void shrinkToFit()
{
    if (count == capacity)
    {
        printf("Buffer is already optimally sized (count == capacity).\n");
        return;
    }

    if (count == 0)
    {
        free(lines);
        lines = NULL;
        capacity = 0;
        printf("Buffer freed and set to zero capacity.\n");
        return;
    }

    char **new_lines = (char **)realloc(lines, count * sizeof(char *));

    if (new_lines == NULL)
    {
        perror("Error shrinking buffer (realloc failed)");
        return;
    }

    lines = new_lines;
    capacity = count;
    printf("Buffer shrunk to fit: capacity is now %d.\n", capacity);
}

int saveBuffer(const char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        perror("Error opening file for saving");
        return 0;
    }

    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);
    printf("Buffer saved to %s successfully.\n", filename);
    return 1;
}

int loadBuffer(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        perror("Error opening file for loading");
        return 0;
    }

    freeAll();
    initialize_buffer();

    char line_buffer[1024];

    while (fgets(line_buffer, sizeof(line_buffer), fp) != NULL)
    {
        size_t len = strlen(line_buffer);
        if (len > 0 && line_buffer[len - 1] == '\n')
        {
            line_buffer[len - 1] = '\0';
        }

        insertLine(count + 1, line_buffer);
    }

    fclose(fp);
    printf("Buffer loaded from %s successfully. Total lines: %d.\n", filename, count);
    return 1;
}

int get_line_input(char *buffer, size_t max_len)
{
    if (fgets(buffer, max_len, stdin) == NULL)
    {
        return 0;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    return 1;
}

int main()
{
    initialize_buffer();
    int choice, index;
    char text[1024];
    const char *data_file = "editor_data.txt";

    do
    {
        printf("\n--- Editor Menu ---\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Print All Lines\n");
        printf("4. Shrink To Fit\n");
        printf("5. Save Buffer to File\n");
        printf("6. Load Buffer from File\n");
        printf("7. Exit (Frees Memory)\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n')
            ;

        switch (choice)
        {
        case 1:
            printf("Enter line text (max 1023 chars): ");
            if (!get_line_input(text, sizeof(text)))
                break;
            printf("Enter position to insert (1 to %d): ", count + 1);
            scanf("%d", &index);
            while (getchar() != '\n')
                ;
            insertLine(index, text);
            break;
        case 2:
            printf("Enter line number to delete (1 to %d): ", count);
            scanf("%d", &index);
            while (getchar() != '\n')
                ;
            deleteLine(index);
            break;
        case 3:
            printAllLines();
            break;
        case 4:
            shrinkToFit();
            break;
        case 5:
            saveBuffer(data_file);
            break;
        case 6:
            loadBuffer(data_file);
            break;
        case 7:
            printf("Exiting program. Freeing all memory...\n");
            freeAll();
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}