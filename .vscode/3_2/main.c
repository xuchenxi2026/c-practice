#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define Cap 5
typedef int stack_elem_t;

typedef struct stack
{
    stack_elem_t* data;
    size_t size;
    size_t cap;
    size_t top;
}stack_t;

//初始化栈
stack_t* init(stack_t* s)
{
    stack_elem_t* data = malloc(Cap * sizeof(stack_elem_t));
    if(NULL == data)
    {
        return NULL;
    }
    s->data = data;
    s->cap = Cap;
    s->size = 0;
    s->top = 0;
    return s;
}

//判满
int stack_fill(stack_t* s)
{
    return s->cap == s->size;
}

//判空
int stack_empty(stack_t* s)
{
    return s->size == 0;
}
//入栈
int stack_push(stack_t* s, stack_elem_t data)
{
    if(stack_fill(s)) return 0;
   *(s->data + s->top) = data;
   
    s->size++;
    s->top++;
    return 1;
}

//出栈
int stack_pop(stack_t* s)
{
    if(stack_empty(s)) return 0;
     s->size--;
    s->top--;
}

//打印
void print(void* data)
{
    stack_elem_t* p = (stack_elem_t*)data;
    printf("%d\t", *p);
}
//访问栈顶
int stack_top(stack_t* s, void(*action)(void* data))
{
     if(stack_empty(s)) return 0;
     print(s->data + s->top - 1);
     return 1;
}

//销毁
void destroy(stack_t* s) 
{
        free(s->data);
        s->data = NULL;
        s->size = 0;
        s->top = 0;
        s->cap = 0;
}

main()
{   
    stack_t my_stack; 
    stack_t* s1 = &my_stack; 
    if (init(s1) == NULL) 
    {
        printf("错误 内存分配失败！\n");
        return 1;
    }
    stack_push(s1, 4);
    stack_push(s1, 1);
    stack_push(s1, 2);
    stack_push(s1, 3);
    stack_push(s1, 1);
    stack_push(s1, 4);

    printf("当前栈顶元素:\n   "); //容量为5 4失败了
    stack_top(s1, print);

 
    printf(" \n测试出栈 出栈 6 次...\n");
    for (int i = 0; i < 6; i++) 
    {
        if (stack_pop(s1)) 
        {
            printf("成功 出一个元素\n");
            printf("新栈顶: ");
            stack_top(s1, print);
        } else 
        {
            printf("失败 出栈失败 (栈空)\n");
        }
    }
    printf("\n");
    stack_empty(s1);
    printf("对空栈查看栈顶: ");
    stack_top(s1, print);
    destroy(s1);
    printf("成功 内存已释放。\n");

    return 0;
}