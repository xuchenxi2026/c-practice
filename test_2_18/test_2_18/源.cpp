#include <stdio.h>



int main()
{
	int x, y;
	x = y = 3;

	switch (x % 2)
	{
		case 1:
			switch (y)
			{
			case 1: 
				printf("y1");
					
			case 2:
				printf("y1");
				break;

			case 3:
				printf("hello\n");
		//		break;
			}
		//	break;
		case 2:
			printf("case 2\n");

		default:
			printf("default");

	}




}


