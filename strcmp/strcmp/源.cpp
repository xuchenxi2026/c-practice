#define _CRT_SECURE_NO_WARNINGS
//strcmp

#include <stdio.h>

int strcmp(char* arr1, char* arr2);
int main()
{
	char arr1[] = "abcdefzf";
	char arr2[] = "abcdefzafed";

	printf("%d\n", strcmp(arr1, arr2));

	return 0;
}


int strcmp(char* arr1, char* arr2)
{
	while (*arr1 && (*arr1 == *arr2))
	{
		arr1++;
		arr2++;
	}

	return (int)(*arr1 - *arr2);
}