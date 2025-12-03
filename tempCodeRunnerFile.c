#include <stdio.h>

struct Book {
    int id;
    int pop;
    int recent;
};

int main()
{
    int cap, q;
    scanf("%d %d", &cap, &q);

    struct Book s[100];
    int size = 0, time = 1;

    while (q--)
    {
        char op[10];
        scanf("%s", op);

        if (op[0] == 'A' && op[1] == 'D')
        {
            int id, pop;
            scanf("%d %d", &id, &pop);

            int f = -1;
            for (int i = 0; i < size; i++)
                if (s[i].id == id)
                    f = i;

            if (f != -1)
            {
                s[f].pop = pop;
                s[f].recent = time++;
                continue;
            }

            if (size == cap)
            {
                int L = 0;
                for (int i = 1; i < size; i++)
                    if (s[i].recent < s[L].recent)
                        L = i;

                for (int i = L; i < size - 1; i++)
                    s[i] = s[i + 1];

                size--;
            }

            s[size].id = id;
            s[size].pop = pop;
            s[size].recent = time++;
            size++;
        }
        else
        {
            int id;
            scanf("%d", &id);

            int f = -1;
            for (int i = 0; i < size; i++)
                if (s[i].id == id)
                {
                    f = i;
                    s[i].recent = time++;
                }

            if (f == -1) printf("-1\n");
            else printf("%d\n", s[f].pop);
        }
    }
}
