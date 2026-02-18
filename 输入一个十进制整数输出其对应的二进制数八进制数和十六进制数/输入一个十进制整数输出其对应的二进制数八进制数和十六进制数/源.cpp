#define _CRT_SECURE_NO_WARNINGS
//输入一个十进制整数，输出其对应的二进制数、八进制数和十六进制数
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int cbit(int a);
int* binary(int a, const int n);
int octonary(int* arr, int n);
void hexadecimal(int* arr, int n, char* result);
int main()
{
	int i = 0;
	printf("输入一个十进制数\n");
	scanf("%d", &i);
	int n = cbit(i);
	int* p = binary(i, n);
	for (int i = 0; i < n; i++)
	{
		printf("%d", p[i]);
	}
	printf("\n");
	printf("%d", octonary(p, n));
	printf("\n");
	char hex[64];
	hexadecimal(p, n, hex);
	printf("%s", hex);
	return 0;
}


int cbit(int a)
{
	int count = 0;
	if (0 == a) return 1;
	if (0 > a) a = -a;

	while (a)
	{
		count++;
		a >>= 1;
	}
	return (count + 1);
}

int* binary(int a, int n)
{
	int t = 0;
	int* arr = (int*)malloc(n * sizeof(int));
	if (a < 0)
	{
		a = -a;
		t = 1;
	}
	
	for (int c = n - 2, i = 1; c >= 0; c--, i++)
	{
		int bit = (a >> c) & 1;
		arr[i] = bit;
	}
	arr[0] = t;
	return arr;
}

int octonary(int* arr, int n)
{
	int bits = n - 1;      
	int oct[64];           
	int count = 0;

	
	for (int i = bits - 1; i >= 0; i -= 3)
	{
		int val = 0;
		
		if (i >= 0)     val += arr[1 + i] * 1;
		if (i - 1 >= 0) val += arr[1 + i - 1] * 2;
		if (i - 2 >= 0) val += arr[1 + i - 2] * 4;

		oct[count++] = val;
	}


	int sum = 0;
	for (int i = count - 1; i >= 0; i--)
	{
		sum = sum * 10 + oct[i];
	}

	return sum;
}


void hexadecimal(int* arr, int n, char* result)
{
	int bits = n - 1;
	int hex[32];
	int count = 0;

	for (int i = bits - 1; i >= 0; i -= 4)
	{
		int val = 0;
		if (i >= 0)     val += arr[1 + i] * 1;
		if (i - 1 >= 0) val += arr[1 + i - 1] * 2;
		if (i - 2 >= 0) val += arr[1 + i - 2] * 4;
		if (i - 3 >= 0) val += arr[1 + i - 3] * 8;

		hex[count++] = val;
	}

	
	int pos = 0;
	for (int i = count - 1; i >= 0; i--)
	{
		if (hex[i] < 10)
			result[pos++] = '0' + hex[i];
		else
			result[pos++] = 'A' + (hex[i] - 10);  
	}
	result[pos] = '\0';
}