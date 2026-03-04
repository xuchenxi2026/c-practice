#include <stdlib.h>
#include <stdio.h>
#include "queue.h"



// 创建队列
queue* create_queue(int cap)  // 参数 cap 表示初始容量
{
	queue* q = malloc(sizeof(queue));   // 创建队列对象

	if(q == NULL)
	{
		perror("malloc fail");
	}

	q->data = malloc(sizeof(elem_type) * cap);  // 给所有数据元素分配堆区空间

	if(q->data == NULL)
	{
		perror("malloc fail");
	}

	q->len = 0;
	q->cap = cap;
	q->head = -1;
	q->tail = 0;

	return q;
}


// 销毁队列
void destroy_queue(queue* q)
{
	free(q->data);
	free(q);
}


// 清空
void clear(queue* q)
{
	q->head = -1;
	q->tail = 0;	
	q->len = 0;
}


// 判空
int empty(queue* q)
{
	return !q->len;
}


// 判满
int full(queue* q)
{
	return q->len == q->cap;
}


// 求长度
int size(queue* q)
{
	return q->len;
}


// 入队（即尾插，时间复杂度为 O(1)，空间复杂度为 O(1)）
int push_back(queue* q, elem_type data)
{
	if(q->len == q->cap) return 0;  // 如果队列已满，就入队失败，返回 0

	q->data[q->tail] = data;
	if(q->len == 0) q->head = q->tail;

	q->tail = (q->tail + 1) % q->cap;
	q->len++;

	return 1;  // 入队成功返回 1
}


// 出队（删除 head 指向的元素，时间复杂度为 O(1)，空间复杂度为 O(1)）
void pop_front(queue* q)
{
	// 调用本函数必须保证队列非空，否则会导致不可预知的结果！
	// 删除队头元素
	q->head = (q->head + 1) % q->cap;
	q->len--;
}


// 访问队头元素
elem_type* front(queue* q)
{
	// 调用本函数必须保证队列非空，否则会导致不可预知的结果！
	return q->data + q->head;
}


// 访问队尾元素
elem_type* back(queue* q)
{
	// 调用本函数必须保证队列非空，否则会导致不可预知的结果！
	return q->data + (q->tail ? q->tail - 1 : q->cap - 1);
}


// 修改(更新)
int update(queue* q, elem_type old_data, elem_type new_data)
{
	int i;

	for(i = 0; i < q->len; i++)
	{
		if(q->data[i] == old_data)
		{
			q->data[i] = new_data;
			return 1;
		}
	}		

	return 0;
}


// 正向遍历
void traverse(queue* q, int(*visit)(elem_type*))
{
	for(int i = 0; i < q->len; i++)
	{
		if(!visit(q->data + (i + q->head) % q->cap)) break;
	}
}


// 反向遍历
void reverse_traverse(queue* q, int(*visit)(elem_type*))
{
	for(int i = 0; i < q->len; i++)
	{
		if(!visit(q->data + (q->tail - 1 - i + q->cap) % q->cap)) break;
	}
}
