#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "check.h"
#include "member.h"
#include "common.h"

#define MEMBER_INFO_FILE "data/member_info.dat"
#define RECORD_FILE "data/record.dat"

void check_in()
{
	char num[50] = {0};
	member_info mi;
	system("clear");
	printf("\n\n请输入会员的卡号/会员ID/手机号：");
	scanf("%s", num);
	getchar();
	system("clear");

	// 1.检查会员是否存在且有效
	FILE* fp = fopen(MEMBER_INFO_FILE, "r+");
	if(fp == NULL)
	{
		perror("无法打开会员信息文件！\n");
		return;
	}
	int found = 0;
	long record_pos = 0;  // 记录目标会员的文件位置
	while(fread(&mi, sizeof(mi), 1, fp) == 1)
	{
		if(!mi.delete_state && (strcmp(num, mi.card_num) == 0 || strcmp(num, mi.phone) == 0 || (num[0] >= '0' && num[0] <= '9' &&atol(num) == mi.mid)))
		{
			found = 1;
			record_pos = ftell(fp) - sizeof(mi);  // 保存位置
			break;
		}

	}


	if(!found)
	{
		printf("\n不存在此会员\n");
		printf("请重新刷卡\n");
		fclose(fp);
		press_any_key();

		return;
	}
	
	// 2.检查会员状态
	if(mi.mt == cika && mi.remain_cnt <= 0)
	{
		printf("您的次卡剩余次数为 0 \n");
		fclose(fp);
		press_any_key();
		return;
	}	
	time_t now = time(NULL);  // 获取系统当前时间
	if(now > mi.expire_time)
	{
		printf("您的会员已到期！\n");
		fclose(fp);
		press_any_key();
		return;
	}


	
	// 3. 检查是否已有未离场记录
	FILE* fp_rec = fopen(RECORD_FILE, "r+");
	if(fp_rec == NULL)
	{
		perror("无法打开入场记录文件！\n");
		return;
	}
	checkrecord existing_record;
	int has_checkin = 0;
	while(fread(&existing_record, sizeof(existing_record), 1, fp_rec) ==1) 
	{
		if(strcmp(existing_record.card_num, mi.card_num) == 0 && existing_record.checkout_time == 0)
		{
			has_checkin = 1;
			break;
		}
	}

	if(has_checkin)
	{
		printf("\n 该会员已入场，未离场！\n");
		struct tm* dl;
		dl = localtime(&existing_record.checkin_time);
		printf("入场时间：%d年%d月%d日 %02d:%02d\n", dl->tm_year + 1900, dl->tm_mon + 1, dl->tm_mday, dl->tm_hour, dl->tm_min);
		fclose(fp_rec);
		press_any_key();
		return;

	}

	// 4.记录新的入场信息
	checkrecord record;
	memset(&record, 0, sizeof(record));
	strcpy(record.card_num, mi.card_num);
	
	record.checkin_time = now;
	record.checkout_time = 0;

	fseek(fp_rec, 0, SEEK_END);  // 移动到文件末尾

	if(fwrite(&record, sizeof(record), 1, fp_rec) != 1)
	{
		perror("写入记录失败！\n");
	}

	fclose(fp_rec);
	
	// 4.更新次卡次数
	if(mi.mt == cika)
	{
		mi.remain_cnt--;

		fseek(fp, record_pos, SEEK_SET);

		if(fwrite(&mi, sizeof(mi), 1, fp) != 1)
		{
			perror("更新会员信息失败！\n");
		}
		printf("\n 入场成功! \n");

		struct tm* dt;
		dt = localtime(&record.checkin_time);
		printf("入场时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);
		printf("\n尊贵的会员，您的个人信息如下：\n\n");
		print_member_info(&mi);


	}
	press_any_key();


	fclose(fp);



}

void check_out()
{
	char num[50] = {0};
        member_info mi;
	
	system("clear");

        printf("\n\n请输入会员的卡号/会员ID/手机号：");
        scanf("%s", num);
        getchar();
        system("clear");
	// 1. 查找会员信息
        FILE* fp = fopen(MEMBER_INFO_FILE, "r+");
        if(fp == NULL)
        {
                perror("无法打开会员信息文件！\n");
                return;
        }
        int found = 0;
        while(fread(&mi, sizeof(mi), 1, fp) == 1)
        {
                if(!mi.delete_state && (strcmp(num, mi.card_num) == 0 || strcmp(num, mi.phone) == 0 || (num[0] >= '0' && num[0] <= '9' &&atol(num) == mi.mid)))
                {
                        found = 1;
                        break;
                }

        }
        if(!found)
        {
                printf("\n不存在此会员\n");
                printf("请重新刷卡\n");
		press_any_key();
                fclose(fp);
                return;
        }

	if(mi.delete_state)
        {
                printf("\n此卡已注销，请联系工作人员处理\n");
                fclose(fp);
                return;
        }
	
	// 2. 查找最近的入场记录（未离场会员）
	FILE* fp1 = fopen(RECORD_FILE, "r+");

        if(fp1 == NULL)
        {
                perror("无法打开入场记录文件！\n");
                fclose(fp);
                return;
        }

	checkrecord record;
	long record_pos = 0;
	int has_checkin = 0;
	
	while(fread(&record, sizeof(checkrecord), 1, fp1) == 1)
	{
		if(strcmp(record.card_num, mi.card_num) == 0 && record.checkout_time == 0)
		{
			record_pos = ftell(fp1) - sizeof(record);
			has_checkin = 1;
			break;
		}	
	}
	if(!has_checkin)
	{
		printf("该会员没有入场记录！\n");
		press_any_key();
		fclose(fp1);
		return;
	}

	// 更新离场时间
	time_t now = time(NULL);
	fseek(fp1, record_pos, SEEK_SET);
	record.checkout_time = now;
	
	if(fwrite(&record, sizeof(record), 1, fp1) != 1)
	{
		perror("更新离场时间失败！\n");
	}
	else
	{
		printf("\n离场成功！\n");
		struct tm* dt;
		dt = localtime(&record.checkin_time);

		printf("入场时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);

		dt = localtime(&record.checkout_time);

		printf("离场时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);

		// 计算停留时长（秒）
		double duration = difftime(now, record.checkin_time);
		int hours = (int)duration / 3600;
		int mins = ((int)duration % 3600) / 60;
		printf("停留时长: %d小时%d分钟\n", hours, mins);
	}
	getchar();
	press_any_key();
	fclose(fp);

	fclose(fp1);

	
}
