#include <stdio.h>
#include <stdlib.h>

struct Node
{
    char value;
    struct Node *next;
};

struct Node *top = NULL;
struct Node *head = NULL;
struct Node *tail = NULL;

int stack_is_empty() { return top == NULL; }
int stack_is_full() { return 0; }
int queue_is_empty() { return head == NULL; }
int queue_is_full() { return 0; }

int push(char c)
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) return 0;
    node->value = c;
    node->next = top;
    top = node;
    return 1;
}

int pop(char *c)
{
    struct Node *node = top;
    if (stack_is_empty()) return 0;
    *c = node->value;
    top = node->next;
    free(node);
    return 1;
}

int peek(char *c)
{
    if (stack_is_empty()) return 0;
    *c = top->value;
    return 1;
}

int enqueue(char c)
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) return 0;
    node->value = c;
    node->next = NULL;
    if (tail == NULL) head = node;
    else tail->next = node;
    tail = node;
    return 1;
}

int dequeue(char *c)
{
    struct Node *node = head;
    if (queue_is_empty()) return 0;
    *c = node->value;
    head = node->next;
    if (head == NULL) tail = NULL;
    free(node);
    return 1;
}

int peek_front(char *c)
{
    if (queue_is_empty()) return 0;
    *c = head->value;
    return 1;
}

#define TEST_COUNT 105

void clear_all()
{
    char c;
    while (!stack_is_empty()) pop(&c);
    while (!queue_is_empty()) dequeue(&c);
}

int is_palindrome(char text[])
{
    int i, letters = 0, result = 1;
    char c, a, b;

    clear_all();
    for (i = 0; text[i] != '\0'; i++)
    {
        c = text[i];
        if ((unsigned char)c > 127) return -1;
        if (c != ' ' && c != '\n')
        {
            if (c >= 'A' && c <= 'Z') c = c + 32;
            if (push(c) == 0 || enqueue(c) == 0) return -1;
            letters++;
        }
    }
    if (letters == 0) return -1;

    while (!stack_is_empty())
    {
        peek(&a);
        peek_front(&b);
        if (a != b) result = 0;
        pop(&a);
        dequeue(&b);
    }
    return result;
}

void test_empty()
{
    char c;
    clear_all();
    if (pop(&c) == 0) printf("pop: stek porozhnii, element vydalyty nemozhlyvo\n");
    if (dequeue(&c) == 0) printf("dequeue: cherha porozhnia, element vydalyty nemozhlyvo\n");
}

void test_full()
{
    char c;
    int k, n = 0;

    clear_all();
    for (k = 0; k < TEST_COUNT; k++)
    {
        if (push('x') == 0)
        {
            printf("push: stek povnyi pislya %d elementiv\n", k);
            break;
        }
    }
    if (k == TEST_COUNT) printf("push: dodano vsi %d elementiv, obmezhennya nemaye\n", k);
    for (k = 0; k < TEST_COUNT; k++)
    {
        if (enqueue('x') == 0)
        {
            printf("enqueue: cherha povna pislya %d elementiv\n", k);
            break;
        }
    }
    if (k == TEST_COUNT) printf("enqueue: dodano vsi %d elementiv, obmezhennya nemaye\n", k);

    for (k = 1; k <= 3; k++) dequeue(&c);
    for (k = 1; k <= 3; k++) n = n + enqueue('y');
    printf("Pislya 3 dequeue dodano 3 elementy znovu: uspishno %d z 3\n", n);
    clear_all();
}

int main()
{
    char line[200];
    int r;

    while (1)
    {
        printf("\n1 - pereviryty frazu na palindrom\n2 - test: porozhnya struktura\n3 - test: povna struktura\n0 - vyhid\nVybir: ");
        if (fgets(line, 200, stdin) == NULL || line[0] == '0') break;
        if (line[0] == '1')
        {
            printf("Vvedit frazu (latynkoyu): ");
            if (fgets(line, 200, stdin) == NULL) break;
            r = is_palindrome(line);
            if (r == 1) printf("Tak, tse palindrom\n");
            else if (r == 0) printf("Ni, tse ne palindrom\n");
            else printf("Nekorektna fraza (porozhnya, ne latynka abo zadovha)\n");
        }
        else if (line[0] == '2') test_empty();
        else if (line[0] == '3') test_full();
    }
    clear_all();
    return 0;
}