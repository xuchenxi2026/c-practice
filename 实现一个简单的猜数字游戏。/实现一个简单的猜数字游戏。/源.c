#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int target, guess, count = 0;
    int min = 1, max = 100;

    srand((unsigned int)time(NULL));
    target = rand() % 100 + 1;

    printf("猜数字游戏 (1-100)\n\n");

    while (1) {
        printf("请输入猜测: ");

        if (scanf("%d", &guess) != 1) {
            printf("请输入有效数字!\n");
            while (getchar() != '\n');
            continue;
        }

        count++;

        if (guess < target) {
            printf("太小了! (第%d次)\n", count);
            if (guess > min) min = guess;
        }
        else if (guess > target) {
            printf("太大了! (第%d次)\n", count);
            if (guess < max) max = guess;
        }
        else {
            printf("\n恭喜猜对了! 答案是 %d\n", target);
            printf("共猜了 %d 次\n", count);

            if (count <= 5) printf("太厉害了!\n");
            else if (count <= 10) printf("不错哦!\n");
            else printf("继续加油!\n");
            break;
        }

        printf("范围: %d - %d\n\n", min, max);
    }

    return 0;
}