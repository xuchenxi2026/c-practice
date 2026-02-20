#define _CRT_SECURE_NO_WARNINGS
//自己实现 atoi 函数

#include <stdio.h>
int atoi(const char* arr);

int main()
{
	
    printf("%d", atoi("   -874- 34"));

	return 0;
}


int atoi(const char* arr)
{
    if (!arr) return 0;

    while (' ' == *arr)
    {
        arr++;
    }

    int toi = 0;
    int sign = 1;

    if (*arr == '-')
    {
        sign = -1;
        arr++;
    }
    else if (*arr == '+')
    {
        arr++;
    }

    while (*arr >= '0' && *arr <= '9')
    {
        toi = toi * 10 + (*arr - '0');
        arr++;
    }

    return sign * toi;
}