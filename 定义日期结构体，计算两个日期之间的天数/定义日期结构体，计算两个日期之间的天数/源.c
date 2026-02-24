#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

typedef struct
{
    int year;
    int month;
    int day;
} Date;

int is_leap(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int year, int month) 
{
    int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && is_leap(year)) return 29;
    return days[month];
}

long date_to_days(Date d) 
{
    long total = 0;

    for (int y = 1; y < d.year; y++) 
    {
        total += is_leap(y) ? 366 : 365;
    }

    for (int m = 1; m < d.month; m++) 
    {
        total += days_in_month(d.year, m);
    }

    total += d.day;

    return total;
}

int days_between(Date d1, Date d2)
{
    long days1 = date_to_days(d1);
    long days2 = date_to_days(d2);

    int diff = (int)(days2 - days1);
    return diff < 0 ? -diff : diff;
}

int main()
{
    Date d1, d2;

    printf("请输入第一个日期 (年 月 日): ");
    scanf("%d %d %d", &d1.year, &d1.month, &d1.day);

    printf("请输入第二个日期 (年 月 日): ");
    scanf("%d %d %d", &d2.year, &d2.month, &d2.day);

    int days = days_between(d1, d2);

    printf("\n%d-%02d-%02d 到 %d-%02d-%02d\n",
        d1.year, d1.month, d1.day, d2.year, d2.month, d2.day);
    printf("相差 %d 天\n", days);

    return 0;
}