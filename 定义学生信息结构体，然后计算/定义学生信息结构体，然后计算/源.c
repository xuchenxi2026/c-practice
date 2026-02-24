#define _CRT_SECURE_NO_WARNINGS


#include <stdio.h>
#include <string.h>

typedef struct
{
    int id;
    char name[50];
    char gender[10];
    float score;
} Student;

int main()
{
    int n;
    printf("请输入学生人数: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("人数必须大于0!\n");
        return 1;
    }

    Student students[100];
    float sum = 0;
    int fail_male_count = 0;

    printf("\n请输入学生信息:\n");
    for (int i = 0; i < n; i++) {
        printf("\n学生 %d:\n", i + 1);
        printf("  学号: ");
        scanf("%d", &students[i].id);
        printf("  姓名: ");
        scanf("%s", students[i].name);
        printf("  性别: ");
        scanf("%s", students[i].gender);
        printf("  成绩: ");
        scanf("%f", &students[i].score);

        sum += students[i].score;

        if (students[i].score < 60 && strcmp(students[i].gender, "男") == 0) {
            fail_male_count++;
        }
    }

    float avg = sum / n;

    printf("\n════════════════════════════\n");
    printf("统计结果:\n");
    printf("════════════════════════════\n");
    printf("学生总数: %d\n", n);
    printf("平均成绩: %.2f\n", avg);
    printf("挂科男生人数: %d\n", fail_male_count);
    printf("════════════════════════════\n");

    printf("\n学生列表:\n");
    printf("%-8s %-12s %-8s %-8s\n", "学号", "姓名", "性别", "成绩");
    printf("----------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-8d %-12s %-8s %-8.1f\n",
            students[i].id,
            students[i].name,
            students[i].gender,
            students[i].score);
    }

    return 0;
}