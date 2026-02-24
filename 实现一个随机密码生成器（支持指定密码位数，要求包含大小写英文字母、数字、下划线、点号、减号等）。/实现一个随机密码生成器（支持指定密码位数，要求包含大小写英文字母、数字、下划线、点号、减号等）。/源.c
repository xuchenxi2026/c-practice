#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int length;
    char password[128];

    const char lower[] = "abcdefghijklmnopqrstuvwxyz";
    const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char digit[] = "0123456789";
    const char special[] = "_.-";
    const char all[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

    printf("³¤¶È: ");
    scanf("%d", &length);

    if (length < 4) length = 4;
    if (length > 127) length = 127;

    srand((unsigned int)time(NULL));
    password[0] = lower[rand() % 26];
    password[1] = upper[rand() % 26];
    password[2] = digit[rand() % 10];
    password[3] = special[rand() % 3];


    for (int i = 4; i < length; i++)
    {
        password[i] = all[rand() % 65];
    }
    password[length] = '\0';

    for (int i = length - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    printf("%s\n", password);

    return 0;
}