#define _CRT_SECURE_NO_WARNINGS


#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) 
{
    if (argc != 2)
    {
        printf("用法: %s <n>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0) 
    {
        printf("n必须是正整数!\n");
        return 1;
    }

    long long sum = 0;
    long long factorial = 1;

    for (int i = 1; i <= n; i++)
    {
        factorial *= i;
        sum += factorial;
    }

    printf("1! + 2! + ... + %d! = %lld\n", n, sum);

    return 0;
}
