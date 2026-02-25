#define _CRT_SECURE_NO_WARNINGS


#include <stdio.h>

//时间复杂度O(n) 空间复杂度O(1)
int main()
{
	int arr[] = { 1, 2, 3, 4, 5, 6 };

	int tim = 3;
	int i = 0;

	for (i = 0; i < sizeof(arr) / sizeof(arr[0]); i++)
	{
		if (arr[i] == tim) break;
	}
	printf("%d", i);
	return 0;
}