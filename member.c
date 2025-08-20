#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <time.h>
#include "member.h"
#include "common.h"


#define MEMBER_INFO_FILE "data/member_info.dat"
#define MEMBER_ID_BASE   100001


void print_member_info(const member_info* mi);


static unsigned int get_new_mid(void)
{
	member_info mi;
	unsigned int mid;

	FILE* fp = fopen(MEMBER_INFO_FILE, "rb");

	if(fp == NULL)
	{
		return MEMBER_ID_BASE;
	}

	fseek(fp, -sizeof(mi), SEEK_END);
	
	if(fread(&mi, sizeof(mi), 1, fp) == 1)
	{
		mid = mi.mid + 1;
	}
	else
	{
		mid = MEMBER_ID_BASE;
	}

	fclose(fp);

	return mid;
}


void member_reg(void)
{
	member_info mi;
	member_info existing_mi;
	int is_existing = 0;
	long overwrite_pos = -1;  // 如果要覆盖，记录文件位置

	system("clear");

	printf("\n\n请按照如下提示输入会员信息。\n\n");
	while(1)
	{
		is_existing = 0;
		overwrite_pos = -1;
		printf("\n卡号：");
		scanf("%s", mi.card_num);
		getchar();

		FILE* fp = fopen(MEMBER_INFO_FILE, "r+b");

		while(fread(&existing_mi, sizeof(existing_mi), 1, fp) == 1)
		{
			if(strcmp(mi.card_num, existing_mi.card_num) ==0)
			{
				overwrite_pos = ftell(fp) - sizeof(existing_mi);
				is_existing = 1;
				break;
			}
		}

		fclose(fp);
		if(is_existing)
		{
			if(existing_mi.delete_state == 1)
			{
				printf("\n该卡号已属于已注销会员，将覆盖原有信息!\n");
				break;
			}
			else 
			{
				printf("\n该卡号已被使用，请重新输入！\n");
			}
		}
		else
		{
			break;
		}


	}
	printf("\n姓名：");
	scanf("%s", mi.name);
	printf("\n性别（1-女,2-男）：");
	scanf("%d", (int*)&mi.s);
	while(1)
	{
		is_existing = 0;

		printf("\n手机号：");
		scanf("%s", mi.phone);	
		FILE* fp = fopen(MEMBER_INFO_FILE, "r+b");

		while(fread(&existing_mi, sizeof(existing_mi), 1, fp) == 1)
		{
			if(strcmp(mi.phone, existing_mi.phone) == 0)
			{
				overwrite_pos = ftell(fp) - sizeof(existing_mi);
				is_existing = 1;
				break;
			}
		}
		fclose(fp);
		if(is_existing)
		{
			if(existing_mi.delete_state == 1)
			{
				printf("\n该手机号属于注销会员，将覆盖原有信息!\n");
				break;
			}
			else
			{
				printf("\n该手机号已被使用，请重新输入!\n");
			}	
		}
		else
		{
			break;
		}


	}

	printf("\n会员类型（1-次卡,2-月卡,3-年卡）：");
	scanf("%d", (int*)&mi.mt);
	getchar();

	if(mi.mt == cika)
	{
		printf("\n剩余次数：");
		scanf("%d", &mi.remain_cnt);
		getchar();
	}

	mi.reg_time = time(NULL);  // 获取时间戳

	if(mi.mt == yueka)
		mi.expire_time = mi.reg_time + 30 * 24 * 60 * 60;
	else
		mi.expire_time = mi.reg_time + 365 * 24 * 60 * 60;

	mi.mid = get_new_mid();
	mi.delete_state = 0;
	
	FILE* fp = fopen(MEMBER_INFO_FILE, overwrite_pos == -1 ? "ab" : "rb+");
	
	if(fp == NULL)
	{
		perror("会员注册失败\n");
		return;
	}
	if(overwrite_pos != -1)
	{
		fseek(fp, overwrite_pos, SEEK_SET);  // 定位到要覆盖的位置
	}

	if(fwrite(&mi, sizeof(mi), 1, fp) != 1)
	{
		perror("会员注册失败！");
		fclose(fp);
		return;
	}

	fclose(fp);
	
	if(overwrite_pos == -1)
	{
	printf("\n注册会员成功！");
	}
	else
	{
		printf("\n会员信息已更新！");
	}
	press_any_key();
	sleep(1);
	system("clear");

}

void member_show(void)
{
	member_info mi;
	char card_num[11];

	system("clear");  // 清屏

	printf("\n会员请刷卡！\n");
	scanf("%s",card_num);
	getchar();

	system("clear");

	FILE* fp = fopen(MEMBER_INFO_FILE, "rb");

	if(fp == NULL)
	{
		printf("\n卡片未注册，请联系工作人员处理！\n");
		return;
	}

	while(fread(&mi, sizeof(mi), 1, fp) == 1)
	{
		if(strcmp(mi.card_num, card_num) == 0)
			break;
	}

	if(feof(fp))
	{
		printf("\n卡片未注册，请联系工作人员处理！\n");
	}
	else
	{
		if(mi.delete_state == 1)
		{
			printf("\n此卡已注销，请联系工作人员处理！\n");
		}
		else
		{
			printf("\n尊贵的会员，您的个人信息如下：\n\n");
			print_member_info(&mi);
		}
	}

	fclose(fp);
	
	press_any_key();

	system("clear");
}



void member_del(void)
{
	char num[50];
	member_info mi;
	int found = 0;  // 标记是否找到会员
	long record_pos = 0;  // 记录文件位置
	
	system("clear");
	printf("\n请输入要注销的会员的卡号/会员ID/手机号：");
	scanf("%s", num);
	getchar();

	FILE* fp = fopen(MEMBER_INFO_FILE, "r+");

	while(fread(&mi, sizeof(mi), 1, fp) == 1)
	{
		if(!mi.delete_state && (strcmp(num, mi.card_num) == 0 || strcmp(num, mi.phone) == 0 || atol(num) == mi.mid))
		{
			found = 1;
			record_pos = ftell(fp) - sizeof(mi);
			break;
		}
	}

	if(!found)
	{
		
		printf("\n未找到该会员或会员已注销！\n");
		press_any_key();
		sleep(1);
		system("clear");
		fclose(fp);
		return;
	}
	
	char select;
	printf("\n要注销的会员信息如下：\n");
	print_member_info(&mi);

	printf("\n是否确定要注销此会员(Y/N):");

	select = getchar();
	getchar();

	if(select == 'Y' || select == 'y')
	{
		mi.delete_state = 1;

		fseek(fp, record_pos, SEEK_SET);

		fwrite(&mi, sizeof(mi), 1, fp);

		printf("\n会员已注销！\n");
	}
	else
	{
		printf("\n已取消注销操作！\n");
	}

	fclose(fp);
	press_any_key();

	system("clear");
}


void print_member_info(const member_info* mi)
{
	printf("卡号：%s\n", mi->card_num);
	printf("会员ID：%u\n", mi->mid);
	printf("姓名：%s\n", mi->name);
	printf("性别：%s\n", mi->s == female ? "女" : "男");
	printf("手机号：%s\n", mi->phone);

	printf("会员类型：");
	if(mi->mt == cika)
	{
		printf("次卡\n剩余次数：%d\n", mi->remain_cnt);
	}
	else if(mi->mt == yueka)
	{
		printf("月卡\n");
	}
	else if(mi->mt == nianka)
	{
		printf("年卡\n");	
	}


	struct tm* dt;

	dt = localtime(&mi->expire_time);

	printf("到期时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);

	dt = localtime(&mi->reg_time);

	printf("注册时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);
}


