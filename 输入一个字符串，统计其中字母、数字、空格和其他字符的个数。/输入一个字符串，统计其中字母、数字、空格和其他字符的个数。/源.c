#define _CRT_SECURE_NO_WARNINGS
//输入一个字符串，统计其中字母、数字、空格和其他字符的个数。
#include <stdio.h>
#include <stdlib.h>



int main()
{
	int n = 0;
	printf("输入字符串长度：");
	scanf("%d", &n);
	printf("\n");
	char* arr = (char*)malloc(n * sizeof(char));
	arr[n - 1] = '\0';
	printf("尽情输入吧，别一下输多了！\n");
	for (int i = 0; '\0' != arr[i]; i++)
	{
		char tmp = '0';
		getchar();
		printf("输入第 %d 个字符\n", i + 1);
		scanf("%c", &tmp);
		arr[i] = tmp;
		
	}
	for (int i = 0; '\0' != arr[i]; i++)
	{
		printf("第 %d 个字符为：%c\t", i + 1, arr[i]);
	}
	int letter = 0;
	int number = 0;
	int space = 0;
	int other = 0;
	for (int i = 0; '\0' != arr[i]; i++)
	{
		if ((arr[i] >= 'a' && arr[i] <= 'z') || (arr[i] >= 'A' && arr[i] <= 'Z'))
			letter++;
		else if (arr[i] >= '0' && arr[i] <= '9')
			number++;
		else if (' ' == arr[i])
			space++;
		else if ('\n' == arr[i])
			continue;
		else
			other++;
	}
	printf("字母：%d，数字：%d，空格：%d，其他：%d\n", letter, number, space, other);

	return 0;
}