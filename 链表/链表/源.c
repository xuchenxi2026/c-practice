#define _CRT_SECURE_NO_WARNINGS
#define Exit_FAILURE 1
#include <stdio.h>
#include <stdlib.h>
typedef int elem_type;  //声明数据元素类型

//声明节点类型
typedef struct node
{
	elem_type data;

	struct node* Next;  //node* Next 不可以因为编译器还没看到重命名为node了；
}node;

// 声明链表信息结构体
typedef struct
{
	node *head;  // 头节点指针，核心属性
	node *tail;  // 尾节点指针
	int len;     // 长度(数据元素的个数)

}list;

//创建有头链表
node* create(void)   // 返回值为新链表的头节点指针
{
	//创建一个新链表
	node* n = malloc(sizeof(node));
	if (n == NULL)
	{
		perror("malloc");
		exit(Exit_FAILURE);
	}
	n->Next = NULL;  // 此时头节点也是尾节点
	return n;
}

// 销毁链表
void destroy(node* l)  //参数 l 表示要销毁的目标链表的头节点指针
{
	// 遍历链表所有节点，将它们都释放掉
	node* p = l;
	while (p != NULL)
	{
		node* tem = p->Next;  // l = p->Next;
		free(p);    //p 指向的空间释放了 它的Next在这个时候已经没有了，需要在之前把它的Next保存起来。
		p = tem;     //p = l;
	}
}

// 插入节点(尾插)
void push_back(node* l, elem_type data)
{
	// 创建一个新节点
	node* n = malloc(sizeof(node));

	if (n == NULL)
	{
		perror("malloc");
	}
	// 该节点成为尾节点
	n->data = data;
	n->Next = NULL;

	// 遍历链表找到尾节点
	node* p = l;
	while (p->Next != NULL)
	{
		p = p->Next;
	}
	//让新节点成为旧尾节点的后继
	p->Next = n;
}

// 求长度
int size(node* l)
{
	node* p = l->Next; // 头节点不算，因为是有头链表，头节点没数据元素。
	int cnt = 0;

	while (p != NULL)
	{
		cnt++;
		p = p->Next;
	}
	return cnt;
}



int main()
{
	node* l1, * l2;
	l1 = create();
	l2 = create();


	printf("链表 l1 的长度：%d\n", size(l1));
	printf("链表 l2 的长度：%d\n", size(l2));

	push_back(l1, 2);
	push_back(l1, 1);
	push_back(l1, 5);
	push_back(l1, 7);
	push_back(l2, 2);
	push_back(l2, 6);
	push_back(l2, 9);


	printf("链表 l1 的长度：%d\n", size(l1));
	printf("链表 l2 的长度：%d\n", size(l2));

	destroy(l1);
	destroy(l2);



	return 0;
}
