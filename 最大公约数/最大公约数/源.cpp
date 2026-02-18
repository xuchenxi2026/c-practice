#define _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>



int main()
{
	int x = 0, y = 0, c;
	scanf("%d%d", &x, &y);
	int min = x < y ? x : y;
	int max = x > y ? x : y;
	while (c = max % min)
	{
		max = min;
		min = c;
	}
	printf("%d\n", min);

	return 0;
}