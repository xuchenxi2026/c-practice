#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define N 100000000


int main()
{
	/*
	// 位图算法
	char s[N];

	printf("请输入一个任意英文字符串：");
	scanf("%999999[^\n]", s);

	int char_cnt[128] = {0};
	
	for(int i = 0; i < strlen(s); i++)
	{
		char_cnt[s[i]]++;
	}

	int max_cnt = 0;

	for(int i = 0; i < 128; i++)
	{
		if(char_cnt[i] > char_cnt[max_cnt])
			max_cnt = i;
	}
	
	printf("出现次数最多的字符是 %c，出现次数是 %d\n", max_cnt, char_cnt[max_cnt]);
	*/
	
	srand(time(NULL));

	int* nums = malloc(sizeof(int) * N);

	if(nums == NULL)
	{
		perror("malloc fail");
		exit(EXIT_FAILURE);
	}


	int* num_cnt = calloc(99999 - 11111, sizeof(int));

	if(num_cnt == NULL)
	{
		perror("malloc fail");
		exit(EXIT_FAILURE);
	}

	for(int i = 0; i < N; i++)
	{
		nums[i] = rand() % (99999 - 11111) + 11111 + 1;

		num_cnt[nums[i] - 11112]++;
	}

	for(int i = 0; i < 99999 - 11111; i++)
	{
		for(int j = 0; j < num_cnt[i]; j++)
		{
			printf("%d\n", i + 11112);
		}
	}

	free(nums);
	free(num_cnt);

	return 0;
}
