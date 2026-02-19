#define _CRT_SECURE_NO_WARNINGS
//输入一段英文字符，找出其中出现次数最多的字符。


#include <stdio.h>
#include <stdlib.h>

char maxNumChar(char* p);
int main()
{
	int n = 0;
	printf("输入多少英文字符？\n");
	scanf("%d", &n);
	n++;
	char* arr = (char*)malloc(n * sizeof(char));
	for (int i = 0; i < n; i++)
	{
		char letter = '0';
		getchar();
		printf("第%d个英文字符是 ", i + 1);
		scanf("%c", &letter);
		if ((letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z'))
		{
			arr[i] = letter;
		}
		else
		{
			printf("这不是英文字符！\n");
			i--;
		}
	}
	arr[n - 1] = '\0';
	printf("英文字符串如：");
	for (int i = 0; i < n; i++)
	{
		printf("%c", arr[i]);
	}
	printf("\n");

	printf("最多出现的字符为：%c", maxNumChar(arr));
	free(arr);
	return 0;
}

char maxNumChar(char* p)
{
	int maxcount = 0;
	char maxchar = '0';
	int count[128] = { 0 };


	for (int i = 0; '\0' != p[i]; i++)
	{
		count[(int)p[i]]++;
	}
	for (int i = 0; i < 128; i++)
	{
		if (count[i] > maxcount)
		{
			maxcount = count[i];
			maxchar = (char)i;
		}
	}
	return maxchar;
}