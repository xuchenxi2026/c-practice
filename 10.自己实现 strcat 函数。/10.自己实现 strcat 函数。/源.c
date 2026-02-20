#define _CRT_SECURE_NO_WARNINGS
//10.自己实现 strcat 函数。


#include <stdio.h>
char* strcat(char* arr1, char* arr2);

int main()
{
	char arr1[50] = { '0', '1', '2', '3', '\0' };
	char arr2[] = "4567";
	strcat( arr1, arr2);
	printf("%s\n", arr1);




	return 0;
}


char* strcat(char* arr1, char* arr2)
{
	int i = 0;
	while ('\0' != arr1[i]) i++;
	
	for (int j = 0; '\0' != arr2[j]; j++, i++)
	{
		arr1[i] = arr2[j];
	}
	arr1[i] = '\0';

	return arr1;
}