#define _CRT_SECURE_NO_WARNINGS
//编写一个函数，实现将一个 float 类型数组循环右移 n 次的功能。

#include <stdio.h>
#include <stdlib.h>
int circularRightShift(float* arr, const int size, int n);

int main()
{
	float arr[] = { 0.1, 1.13, 2.34, 3.3, 4.34, 5.45, 6.56 };
	int n = 0;
	printf("循环右移几位？\n");
	scanf("%d", &n);
	int size = sizeof(arr) / sizeof(arr[0]);

	int t = circularRightShift(arr, size, n);
	if (t)
	{
		printf("循环右移成功！\n");
		for (int i = 0; i < size; i++)
		{
			printf("%f ", arr[i]);
		}
	}

	return 0;
}


int circularRightShift(float* arr, const int size, int n)
{
    n = n % size;
    float* temp = (float*)malloc(size * sizeof(float));
   
    for (int i = 0; i < size; i++) temp[(i + n) % size] = arr[i];

    for (int i = 0; i < size; i++) arr[i] = temp[i];

    free(temp);
    return 1;
}