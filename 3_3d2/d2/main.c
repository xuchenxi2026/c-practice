#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

typedef int queue_elem_t;

// 队列节点
typedef struct queue_node 
{
    queue_elem_t data;
    struct queue_node* next;
    struct queue_node* prev;
} queue_node_t;

// 队列结构 无头
typedef struct 
{
    size_t cap;
    size_t size;
    queue_node_t* head;
    queue_node_t* tail;
} queue_t;

// 初始化
void queue_init(queue_t* q, size_t capacity)
{
    q->cap = capacity;
    q->size = 0;
    q->head = NULL;
    q->tail = NULL;
}

// 判空
int queue_is_empty(queue_t* q) 
{
    return q->size == 0 ? 1 : 0;
}

// 入队 (尾插): 
int queue_enqueue(queue_t* q, queue_elem_t data)
 {

    if (q->size == q->cap) 
    {
        return 0;
    }

    queue_node_t* new_node = (queue_node_t*)malloc(sizeof(queue_node_t));
    if (NULL == new_node) 
    {
        return 0; 
    }
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;


    if (queue_is_empty(q)) 
    {
        q->head = new_node;
        q->tail = new_node;
    } else 
    {
        new_node->prev = q->tail;   
        q->tail->next = new_node;    
        q->tail = new_node;       
    }

    q->size++;
    return 1;
}

// 出队 头删
int queue_dequeue(queue_t* q)
{
    if (queue_is_empty(q))
    {
        return 0;
    }

    queue_node_t* delete_node = q->head;

    if (q->head == q->tail) 
    {
        q->head = NULL;
        q->tail = NULL;
    } 
    else 
    {
        q->head = delete_node->next;
        q->head->prev = NULL;
    }

    free(delete_node);
    q->size--;
    return 1; 
}

// 销毁
void queue_destroy(queue_t* q) 
{
    while (queue_dequeue(q));
    q->cap = 0;
    q->size = 0;
}

// 打印
void print(void* data) 
{
        printf("%d ", *(int*)data);
}

// 正向遍历
int queue_traverse(queue_t* q, void(*action)(void* data))
{
    if (queue_is_empty(q)) 
    {
        return 0;
    }


    queue_node_t* current = q->head;

    while (current != NULL) 
    {
        action(&current->data);
        current = current->next;
    }

    return 1;
}

int main() 
{
    queue_t queue;
    queue_t* q = &queue;
    queue_init(q, 10);
    queue_is_empty(q); 
    queue_enqueue(q, 1);
    queue_dequeue(q);
    queue_enqueue(q, 2);
    queue_enqueue(q, 3);
    queue_dequeue(q);
    queue_enqueue(q, 4);
    queue_enqueue(q, 1);
    queue_dequeue(q);
    queue_traverse(q, print);
    printf("\n");
    queue_enqueue(q, 1);
    queue_enqueue(q, 1);
    queue_enqueue(q, 1);
    queue_enqueue(q, 1);
    queue_enqueue(q, 1);
    queue_enqueue(q, 1);
    queue_traverse(q, print);
    queue_destroy(q);
    return 0;
}