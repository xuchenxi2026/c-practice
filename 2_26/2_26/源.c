#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
//无头链表操作

typedef int elem_type;

//声明节点类型
typedef struct node
{
	elem_type data;
	struct node* next;
}node;

//声明链表信息结构体
typedef struct
{
	node* tail;
	node* head;
	int len;
}list;

// 初始化链表（无头链表）
void init(list* l)
{
	l->head = NULL;
	l->tail = NULL;
	l->len = 0;
}

// 销毁链表
void destroy(list* l)
{
	node* p = l->head;

	while (p != NULL)
	{
		node* tem = NULL;
		tem = p->next;
		free(p);
		p = tem;
	}
	l->head = l->tail = NULL;
	l->len = 0;
}

// 清空（删除所有存放数据元素的节点，对于无头链表，就是销毁链表）
void clear(list* l)
{
	destroy(l);
}

//// 尾插（时间复杂度为 O(1)，空间复杂度为 O(1)）
void push_back(list* l, elem_type data)
{
	node* n = (node*)malloc(sizeof(node));

	if (n == NULL)
	{
		perror("malloc");
		return;
	}

	n->data = data;
	n->next = NULL;

	if (l->head != NULL)
	{
		l->tail->next = n;

		l->tail = n;
	}
	else
	{
		l->head = l->tail = n;
	}
	l->len++;
}

// 头插（时间复杂度为 O(1)，空间复杂度为 O(1)）
void push_front(list* l, elem_type data)
{
	node* n = (node*)malloc(sizeof(node));

	if (n == NULL)
	{
		perror("malloc");
		return;
	}

	n->data = data;

	if (l->head != NULL)
	{
		n->next = l->head;

		l->head = n;
	}
	else
	{
		n->next = NULL;

		l->head = l->tail = n;
	}
	l->len++;
}

// 中插（在某个指定节点之后插入新节点）
void insert(list* l, node* pos, elem_type data)  // pos 参数表示插入位置（在该指针指向的节点之后插入）
{
	if (pos == NULL)
	{
		printf("空指针");
		return;
	}
	node* n = (node*)malloc(sizeof(node));

	if (n == NULL)
	{
		perror("malloc");
		return;
	}


	if (pos->next == NULL)
	{
		l->tail = n;
	}
	n->data = data;
	n->next = pos->next;
	pos->next = n;



	l->len++;
}

// 删除（根据节点指针删除，时间复杂度为 O(1)，空间复杂度为 O(1)）
void erase(list* l, node* pos)  // 删除 pos 指向节点的后继节点
{
	if (pos == NULL)
	{
		printf("空指针");
		return;
	}
	else if (pos->next == NULL)
	{
		printf("尾指针后面没有节点");
		return;
	}

	node* tim = pos->next;
	pos->next = pos->next->next;
	free(tim);

	l->len--;
	if (pos->next == NULL)
	{
		l->tail = pos;
	}
}

// 删除（根据节点的数据域删除）
void remove_first(list* l, elem_type data)
{
	if (empty(l)) return;

	node* p = l->head;
	node* f = p;

	while (p != NULL && p->data != data)
	{
		f = p;
		p = p->next;
	}
	if (p == NULL)
	{
		printf("不存在");
		return;
	}

	if (p == l->head && l->tail != p)
	{
		l->head = p->next;
	}
	else if (p == l->head && l->tail == p)
	{
		destroy(l);
		return;
	}
	else if (p == l->tail && p != l->head)
	{
		f->next = p->next;
		l->tail = f;
	}
	else
	{
		f->next = p->next;
	}

	free(p);
	l->len--;
}

// 遍历链表，打印链表中的所有数据元素
void show_all(list* l)
{
	node* p = l->head;

	while (p != NULL)
	{
		printf("%d ", p->data);
		p = p->next;
	}
	printf("\n");
}

// 求长度（时间复杂度为 O(1)，空间复杂度为 O(1)）
int size(list* l)
{
	printf("%d\n", l->len);
}

// 判空
int empty(list* l)
{
	if (l == NULL)
	{
		printf("空指针");
		return -1;
	}
	return (l->head == NULL);
}


int main()
{


	return 0;
}
