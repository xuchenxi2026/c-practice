#define _CRT_SECURE_NO_WARNINGS


#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
//输出 10000 以内所有素数的和。

bool primeNumber(int p);
int main()
{
	int sum = 0;
	int* arr = (int*)malloc(10000 * sizeof(int));
	if (NULL == arr)
	{
		printf("失败");
		return 1;
	}
	for (int i = 0; i < 10000; i++)
	{
		arr[i] = i;
	}
	for (int i = 0; i < 10000; i++)
	{
		primeNumber(arr[i]) ? sum += arr[i] : sum += 0;
	}
	free(arr);
	printf("%d\n", sum);

	return 0;
}



bool primeNumber(int p)  //没加偶数优化
{
	switch (p)
	{
	case 0:
		return false;
	case 1:
		return false;
	case 2:
		return true;
	default:
		for (int i = 2; i * i <= p; i++)
		{
			if (0 == p % i) return false;
		}
		return true;

	}

}