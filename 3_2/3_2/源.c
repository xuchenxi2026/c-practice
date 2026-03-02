#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

typedef struct 
{
    char name[50];
    int id;
    float vision;
} student_t;

typedef student_t dlist_elem_t;

typedef struct dlist_node 
{
    dlist_elem_t data;
    struct dlist_node* prev;
    struct dlist_node* next;
} dlist_node_t;

typedef struct
{
    dlist_node_t* head;
    dlist_node_t* tail;
    size_t size;
} dlist_t;

int dlist_init(dlist_t* list) 
{
    if (NULL == list) return -1;
    dlist_node_t* sentinel = (dlist_node_t*)malloc(sizeof(dlist_node_t));
    if (NULL == sentinel) 
    {
        perror("malloc");
        return -1;
    }
    sentinel->prev = NULL;
    sentinel->next = NULL;
    list->head = sentinel;
    list->tail = sentinel;
    list->size = 0;
    return 0;
}

int dlist_push_back(dlist_t* list, dlist_elem_t data)
{
    if (NULL == list) return -1;
    dlist_node_t* new_node = (dlist_node_t*)malloc(sizeof(dlist_node_t));
    if (NULL == new_node) 
    {
        perror("malloc");
        return -1;
    }
    new_node->data = data;
    new_node->prev = list->tail;
    new_node->next = NULL;
    list->tail->next = new_node;
    list->tail = new_node;
    list->size++;
    return 0;
}

int dlist_remove(dlist_t* list, dlist_node_t* node) 
{
    if (NULL == list || NULL == node || NULL == list->head) return -1;
    if (node == list->head) return -1;

    if (node->prev) 
    {
        node->prev->next = node->next;
    }

    if (node->next) 
    {
        node->next->prev = node->prev;
    }
    else 
    {
        list->tail = node->prev;
    }

    free(node);
    list->size--;
    return 0;
}

void dlist_print_forward(dlist_t* list)
{
    if (NULL == list || NULL == list->head) return;
    if (NULL == list->head->next)
    {
        printf("链表为空\n");
        return;
    }

    dlist_node_t* current = list->head->next;
    printf("当前学生列表有%zu 人:\n", list->size);
    printf("%s %s %s\n", "姓名", "学号", "视力");
    while (current != NULL)
    {
        printf("%-10s %-10d %-10.1f\n",
            current->data.name,
            current->data.id,
            current->data.vision);
        current = current->next;
    }
    printf("\n");
}

int dlist_destroy(dlist_t* list) 
{
    if (NULL == list || NULL == list->head) return -1;
    dlist_node_t* current = list->head->next;
    while (NULL != current) 
    {
        dlist_node_t* next_node = current->next;
        free(current);
        current = next_node;
    }
    free(list->head);
    list->head = list->tail = NULL;
    list->size = 0;
    return 0;
}

int main() {
    dlist_t students;
    if (dlist_init(&students) != 0) 
    {
        return 1;
    }


    for (int i = 0; i < 10; i++) 
    {
        student_t s;
        printf("请输入第 %d 位学生的 姓名 学号 视力: ", i + 1);

        if (scanf("%s %d %f", s.name, &s.id, &s.vision) != 3) 
        {
            printf("输入格式错误。\n");
            while (getchar() != '\n');
            dlist_destroy(&students);
            return 1;
        }

        if (dlist_push_back(&students, s) != 0) 
        {
            printf("添加学生失败!\n");
            dlist_destroy(&students);
            return 1;
        }
    }


    dlist_print_forward(&students);

    printf("正在筛选并删除视力低于 4.5 的学生...\n");

    dlist_node_t* current = students.head->next;
    while (current != NULL) 
    {
        dlist_node_t* next_node = current->next;

        if (current->data.vision < 4.5f) 
        {
            dlist_remove(&students, current);
        }

        current = next_node;
    }

    printf("\n--- 筛选后 ---\n");
    dlist_print_forward(&students);

    if (students.size == 0)
    {
        printf("所有学生视力均低于 4.5，列表已空。\n");
    }
    else 
    {
        printf("剩余合格学生人数: %zu\n", students.size);
    }

    dlist_destroy(&students);

    return 0;
}