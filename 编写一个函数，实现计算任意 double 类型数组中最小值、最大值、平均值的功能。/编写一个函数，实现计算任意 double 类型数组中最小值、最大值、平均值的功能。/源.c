#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

void calc_stats(double* arr, int size, double* min, double* max, double* avg) 
{
    if (size <= 0 || arr == NULL) return;

    *min = arr[0];
    *max = arr[0];
    double sum = 0;

    for (int i = 0; i < size; i++) 
    {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
        sum += arr[i];
    }

    *avg = sum / size;
}

int main() {
    double arr[] = { 3.5, 7.2, 1.8, 9.4, 5.6, 2.1, 8.3, 4.7 };
    int size = sizeof(arr) / sizeof(arr[0]);

    double min, max, avg;

    calc_stats(arr, size, &min, &max, &avg);

    printf("数组元素: ");
    for (int i = 0; i < size; i++) 
    {
        printf("%.1f ", arr[i]);
    }

    printf("\n\n最小值: %.2f\n", min);
    printf("最大值: %.2f\n", max);
    printf("平均值: %.2f\n", avg);

    return 0;
}