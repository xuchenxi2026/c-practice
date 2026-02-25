#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define Stumax 10
#define Tempmax 50
typedef struct
{
	char name[50];
	int age;
}stu;

//int main()
//{
//	printf("请输入姓名与年龄\n按q退出！\n");
//
//	stu student[Stumax];
//	int count = 0;
//	char temparr[Tempmax];
//
//	while (count < Stumax)
//	{
//		printf("请输入姓名(按q退出)：");
//		if(fgets(temparr, sizeof(temparr), stdin) == NULL)
//		break;
//
//		temparr[strcspn(temparr, "\n")] = '\0';
//
//		if(0 == strcmp(temparr,"q") || 0 == strcmp(temparr, "Q"))
//			break;
//
//		strncpy(student[count].name, temparr, 49);
//		student[count].name[49] = '\0';
//
//		printf("输入%s的年龄：", student[count].name);
//		scanf("%d", &student[count].age);
//
//		int c;
//		while ((c = getchar()) != '\n' && c != EOF);
//		printf("-> 成功录入: %s (%d岁)\n\n", student[count].name, student[count].age);
//		count++;
//	}
//
//	FILE* pf = fopen("student.txt", "w");
//	if (pf == NULL)
//	{
//		perror("fopen");
//		return 1;
//	}
//
//	for (int i = 0; i < count; i++)
//	{
//		fprintf(pf, "%s\t%d\n", student[i].name, student[i].age);
//	}
//	fclose(pf);
//
//
//
//	return 0;
//}


int main()
{
	FILE* pf = fopen("student.txt", "r");
	if (NULL == pf)
	{
		perror("fopen");
		return 1;
	}

	stu min;
	int mage = 150;
	char mname[50];
	char name[Tempmax];
	int age;
	int count = 0;

	while (fscanf(pf, "%s%d", name, &age) == 2)
	{
		count++;

		if (age < mage)
		{
			mage = age;
			strcpy(min.name, name);
			min.age = mage;
		}
	}

	fclose(pf);
	printf("%s %d", min.name, min.age);
	return 0;
}
