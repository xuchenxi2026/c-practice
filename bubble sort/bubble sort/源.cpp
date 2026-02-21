#define _CRT_SECURE_NO_WARNINGS
//bubble sort


#include<stdio.h>
int bubbleSort(int* arr, const int size);
int main()
{
	int arr[] = { 2, 4, 5, 3, 43, 56, 123, 1, 555 };
	int size = sizeof(arr) / sizeof(arr[0]);
	bubbleSort(arr, size);
	for (int i = 0; i < size; i++)
	{
		printf("%d ", arr[i]);
	}

	return 0;
}

int bubbleSort(int* arr, const int size)
{
	for (int i = 0; i < size - 1; i++)
	{

		for (int j = 0; j < size - 1 - i; j++)
		{
			if (arr[j] > arr[j + 1])
			{
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}


	return 0;
}