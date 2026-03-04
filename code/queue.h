#ifndef _QUEUE_H_
#define _QUEUE_H_


#define CAPACITY_INCREMENT 100


// 声明节点类型
typedef struct node
{
        char data;

        // 二叉链表
        struct node* left, *right;
        
} node;



// 声明数据元素类型
typedef node* elem_type;


// 声明队列信息结构体
typedef struct
{
	elem_type* data;  // 首元素指针
	int head, tail;   // 队头位置、队尾位置
	int len;          // 队列长度（即数据元素的个数）
	int cap;	  	  // 队列容量

} queue;



queue* create_queue(int cap);
void destroy_queue(queue* q);
void clear(queue* q);
int empty(queue* q);
int full(queue* q);
int size(queue* q);
int push_back(queue* q, elem_type data);
void pop_front(queue* q);
elem_type* front(queue* q);
elem_type* back(queue* q);
int update(queue* q, elem_type old_data, elem_type new_data);
void traverse(queue* q, int(*visit)(elem_type*));
void reverse_traverse(queue* q, int(*visit)(elem_type*));



#endif
