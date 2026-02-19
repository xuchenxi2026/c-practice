#define _CRT_SECURE_NO_WARNINGS
//编写一个函数，实现对任意 double 类型数组逆序的功能。
#include <stdio.h>
#include <stdlib.h>
double* reversedArray(double* p, int size);
int main()
{
	int n = 5;
	double* arr = (double*)malloc(n * sizeof(double));
	printf("%d\n", sizeof(arr));
	printf("%d\n", sizeof(arr[0]));
	for (int i = 0; i < n; i++)
	{
		double a = 0;
		scanf("%lf", &a);
		getchar();
		arr[i] = a;
	}
	double* p = reversedArray(arr, n);
	for (int i = 0; i < n; i++)
	{
		printf("%g\n", p[i]);
	}


	
}



double* reversedArray(double* p, int size)
{
	double* left = &p[0];
	double* right = &p[size - 1];
	
	while (right - left > 0)
	{
		double temp = *left;
		*left = *right;
		*right = temp;

		left++;
		right--;
	}


	return p;
}