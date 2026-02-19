#define _CRT_SECURE_NO_WARNINGS
//输入一个n×n矩阵，求对角线上的所有元素之和（n从键盘输入）。

#include <stdio.h>
#include <stdlib.h>


int main()
{	
	int n = 0;
	scanf("%d", &n);
	int* arr = (int*)malloc(n * n * sizeof(int));

	
	for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
		{
			getchar();
			printf("第%d行第%d列元素输入: \n", i + 1, j + 1);
			scanf("%d", &arr[i * n + j]);
	
		}
	

	/*for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			printf("第%d行第%d列元素为%d \n", i + 1, j + 1, arr[i * n + j]);
		}
	}*/

	int sum = 0;
	for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i == j) sum += arr[i * n + j];
		
	printf("%d\n", sum);

	return 0;
}