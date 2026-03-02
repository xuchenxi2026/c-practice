#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

typedef void* slist_elem_t;

typedef struct
{
    size_t id;
    char* name;
} person;

typedef struct slist_node
{
    slist_elem_t data;
    struct slist_node* next;
} slist_node_t;

typedef struct
{
    slist_node_t* head;
    slist_node_t* tail;
    size_t size;
} slist_t;

static int g_current_count = 0;
static int g_step = 0;

int slist_init(slist_t* list)
{
    if (NULL == list) return -1;

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return 0;
}

int slist_push_back(slist_t* list, slist_elem_t data)
{
    if (NULL == list) return -1;

    slist_node_t* node = malloc(sizeof(slist_node_t));
    if (NULL == node)
    {
        perror("malloc");
        return -1;
    }

    node->data = data;
    if (list->size)
    {
        list->tail->next = node;
        node->next = list->head;
        list->tail = node;
    }
    else
    {
        list->head = node;
        list->tail = node;
        node->next = node;
    }

    list->size++;
    return 0;
}

int slist_traverse(slist_t* list, void (*action)(void* data))
{
    if (NULL == list || 0 == list->size) return -1;
    if (NULL == action) return -1;

    slist_node_t* curr = list->head;

    do
    {
        action(curr->data);
        curr = curr->next;
    } while (curr != list->head);

    return 0;
}

void person_dump(void* data)
{
    if (NULL == data) return;

    person* p = (person*)data;
    printf("[%zu]%s ", p->id, p->name ? p->name : "NULL");
}

void person_destroy(void* data)
{
    if (NULL == data) return;

    person* p = (person*)data;

    if (p->name) free(p->name);
    free(p);
}

int slist_destroy(slist_t* list, void (*action)(void* data))
{
    if (NULL == list) return -1;
    if (NULL == list->head)
    {
        list->tail = NULL;
        list->size = 0;
        return 0;
    }

    slist_node_t* curr = list->head->next;
    slist_node_t* next_node;

    while (curr != list->head)
    {
        next_node = curr->next;
        if (action) action(curr->data);
        free(curr);
        curr = next_node;
    }

    if (action) action(curr->data);
    free(curr);

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return 0;
}

int slist_remove_if(slist_t* list, int (*predicate)(void* data), void (*data_destroy)(void* data))
{
    if (NULL == list || NULL == list->head || NULL == predicate) return 0;

    int removed_count = 0;
    slist_node_t* curr;
    slist_node_t* prev;
    slist_node_t* next_node;

    while (list->size > 0 && predicate(list->head->data))
    {
        slist_node_t* to_delete = list->head;
        if (list->size == 1)
        {
            list->head = NULL;
            list->tail = NULL;
        }
        else
        {
            list->head = to_delete->next;
            if (list->tail) list->tail->next = list->head;
        }

        if (data_destroy) data_destroy(to_delete->data);
        free(to_delete);
        list->size--;
        removed_count++;

        if (list->size == 0) return removed_count;
    }

    if (list->size == 0) return removed_count;

    prev = list->head;
    curr = list->head->next;

    while (curr != list->head)
    {
        if (predicate(curr->data))
        {
            next_node = curr->next;
            prev->next = next_node;
            if (curr == list->tail) list->tail = prev;

            if (data_destroy) data_destroy(curr->data);
            free(curr);
            list->size--;
            removed_count++;
            curr = next_node;
        }
        else
        {
            prev = curr;
            curr = curr->next;
        }
    }

    return removed_count;
}

char* my_strdup(const char* p)
{
    if (NULL == p) return NULL;
    char* s = (char*)malloc(strlen(p) + 1);
    if (NULL == s) return NULL;
    strcpy(s, p);
    return s;
}

int josephus_predicate(void* data)
{
    g_current_count++;

    if (g_current_count == g_step)
    {
        g_current_count = 0;
        return 1;
    }
    return 0;
}

int main()
{
    int n = 41;
    int m = 3;

    printf("=== Josephus Problem (N=%d, M=%d, Survivors=2) ===\n", n, m);

    slist_t circle;
    slist_init(&circle);

    for (int i = 1; i <= n; i++)
    {
        person* p = (person*)malloc(sizeof(person));
        p->id = i;

        char buffer[64];
        sprintf(buffer, "%dºÅÓÌÌ«", i);
        p->name = my_strdup(buffer);

        slist_push_back(&circle, p);
    }

    printf("Initial Circle:\n");
    slist_traverse(&circle, person_dump);
    printf("\n\nStart Killing...\n");

    g_step = m;
    g_current_count = 0;

    while (circle.size > 2)
    {
        slist_remove_if(&circle, josephus_predicate, person_destroy);
    }

    printf("\n=== Game Over ===\n");
    printf("The 2 Survivors are:\n");
    slist_traverse(&circle, person_dump);
    printf("\n");

    slist_destroy(&circle, person_destroy);

    return 0;
}