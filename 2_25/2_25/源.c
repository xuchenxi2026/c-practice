#define _CRT_SECURE_NO_WARNINGS



#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int* a, int* b);
void buttle_sort(int* data, int sz);
void select_sort(int* data, int sz);void insert_sort(int* data, int sz);
void quick_sort(int* data, int sz);

int main()
{
	//int count = 100000000;
	int count = 100000;
	int* arr = (int*)malloc(count * sizeof(int));
	if (arr == NULL)
	{
		perror("malloc");
		return -1;
	}
	int max = 99999, min = 11111;
	int range = max - min + 1;

	srand(time(NULL));


	for (int i = 0; i < count; i++)
	{
		arr[i] = rand() % range + min;
	}

	time_t start, end;
	time(&start);
	buttle_sort(arr, count);
	//select_sort(arr, count);
	//insert_sort(arr, count);
	//quick_sort(arr, count);
	time(&end);
	for (int i = 0; i < count; i++)
	{
		printf("%d ", arr[i]);
	}
	free(arr);
	printf("%ld", -start + end);
	return 0;
}

void swap(int* a, int* b)
{
	int tem = *a;
	*a = *b;
	*b = tem;
}

//降序
void buttle_sort(int* data, int sz)
{
	int flag;
	for (int i = 0; i < sz - 1; i++)
	{
		flag = 1;
		for (int j = 0; j < sz - i - 1; j++)
		{
			if (data[j] < data[j + 1])
				swap(data + j, data + j + 1);
			flag = 0;
		}
		if (flag) break;
	}
}


//降序
void select_sort(int *data, int sz)
{
	for (int i = 0; i < sz - 1; i++)
	{
		int mintem = i;
		for (int j = i; j < sz; j++)
		{
			if (data[mintem] < data[j]) mintem = j;
		}
		if (data[mintem] != data[i])
		{
			swap(data + mintem, data + i);
		}
	}


}

//降序
void insert_sort(int* data, int sz)
{
	for (int i = 1; i < sz; i++)
	{
		int j;
		int tem = data[i];
		for (j = i - 1; j >= 0; j--)
		{
			if (data[j] > tem) break;
			data[j + 1] = data[j];
		}
		data[j + 1] = tem;
	}


}

//降序
void quick_sort(int* data, int sz)
{
	int i = 0, j = sz - 1, key = data[0];
	if (sz <= 1) return;
	while (i < j)
	{
		while (i < j &&  data[j] <= key) j--;

		data[i] = data[j];

		while (i < j && data[i] >= key) i++;

		data[j] = data[i];
	}

	data[i] = key;
	quick_sort(data, i);
	quick_sort(data + i + 1, sz - i - 1);
}
