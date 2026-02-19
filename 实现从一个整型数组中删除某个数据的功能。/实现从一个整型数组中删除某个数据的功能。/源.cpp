#define _CRT_SECURE_NO_WARNINGS
//实现从一个整型数组中删除某个数据的功能。

#include <stdio.h>
#include <stdlib.h>
int delarr(int* arr, int size, int n);
int main()
{
	int size = 0;
	printf("输入数组长度: \n");
	scanf("%d", &size);
	int *arr = (int*)malloc(size * sizeof(int));  
	for (int i = 0; i < size; i++)
	{
		int tmp = 0;
		getchar();
		printf("输入第 %d 个元素", i + 1);
		scanf("%d", &tmp);
		arr[i] = tmp;
	}
	int n = 0;
	printf("删除第几个元素： ");
	getchar();
	scanf("%d", &n);
	n--;
	int t = delarr(arr, size, n);
	if (n)
	{
		printf("成功删除!\n");
		size--;
	}
	for (int i = 0; i < size; i++)
	{
		printf("第 %d 个元素: %d", i + 1, arr[i]);
	}

	return 0;
}

int delarr(int* arr, int size, int n)
{
	int* right = arr + size - 1;
	while (n < size - 1)
	{
		arr[n] = arr[n + 1];
		n++;
	}

	return 1;
}
