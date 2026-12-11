#define _CRT_SECURE_NO_WARNINGS
#define MAX_data 1000
#include<stdio.h>
struct Student {
	int id;
	char name[20];
	double score;
};
void saveData(struct Student S[], int count)
{
	FILE* fp = fopen("scores.txt", "w");
	if (fp != NULL)
	{
		for (int i = 0;i < count;i++)
		{
			fprintf(fp, "%d %s %lf\n", S[i].id, S[i].name, S[i].score);
		}
		fclose(fp);
		printf("【系统】数据已同步！\n");
	}
}
void loadData(struct Student S[], int *count)
{
	FILE* fp = fopen("scores.txt", "r");
	if (fp != NULL)
	{
		*count = 0;
		while (fscanf(fp, "%d %s %lf", &S[*count].id, S[*count].name, &S[*count].score) == 3)
		{
			(*count)++;
		}
		printf("【系统】读取成功，有 %d 个学生数据。", *count);
	}
	else
	{
		printf("【系统】未读取到数据！");
	}
}
int main()
{
	struct Student S[MAX_data];
	int count = 0;
	int choice;
	loadData(S, &count);
	while (1)
	{
		printf("\n---欢迎使用信息管理系统---\n");
		printf("1.添加新的学生\n");
		printf("2.修改学生的成绩\n");
		printf("3.删除学生的数据\n");
		printf("4.查看全部学生数据\n");
		printf("0.退出\n");
		printf("请选择：");
		scanf("%d", &choice);
		if (choice == 1)
		{
			printf("请输入学生学号：");
			scanf("%d", &S[count].id);
			printf("请输入学生姓名：");
			scanf("%s", S[count].name);
			printf("请输入学生成绩：");
			scanf("%lf", &S[count].score);
			count++;
			saveData(S, count);
		}
		else if (choice == 2)
		{
			int ID;
			int found = 0;
			printf("请输入你要修改的学生学号：");
			scanf("%d", &ID);
			for (int i = 0;i < count;i++)
			{
				if (ID == S[i].id)
				{
					found = 1;
					printf("请输入修改后的成绩：");
					scanf("%lf", &S[i].score);
					printf("修改成功！");
					saveData(S, count);
					break;
				}
			}
			if (found == 0)
			{
				printf("未找到该学号的数据！请确认后再来！");
			}
		}
		else if (choice == 3)
		{
			int ID;
			int found=0;
			printf("请输入要删除的学生学号：");
			scanf("%d", &ID);
			for (int i = 0;i < count;i++)
			{
				if (ID == S[i].id)
				{
					found = 1;
					for (int j = i;j < count-1;j++)
					{
						S[j] = S[j + 1];
					}
					count--;
					printf("删除成功");
					saveData(S, count);
					break;
				}
			}
			if (found == 0)
			{
				printf("未找到该学生！请确认后再来");
			}
		}
		else if (choice == 4)
		{
			printf("\n---成绩列表如下---\n");
			if (count == 0)
			{
				printf("暂无历史数据");
			}
			else
			{
				for (int i = 0;i < count;i++)
				{
					printf("学号：%d|姓名：%s|成绩：%.1f\n", S[i].id, S[i].name, S[i].score);
				}
			}
		}
		else if (choice == 0)
		{
			break;
		}
	}
	return 0;
}