#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#include "admin.h"
#include "common.h"
#include "member.h"

#define MEMBER_INFO_FILE "data/member_info.dat"
#define MEMBER_ID_BASE   100001

void revice_menu(void);
void revice_phone(member_info* mi, FILE* fp);
void revice_mt(member_info* mi, FILE* fp);


int admin_login(void)
{
	char admin_name[10];
	char admin_pwd[10];
	// 管理员账号及密码
	system("clear");
	printf("\n\n请输入管理员账号：");
	scanf("%s", admin_name);
	getchar();
	printf("\n请输入管理员密码：");
	system("stty -echo"); // 关闭回显
	scanf("%s", admin_pwd);
	system("stty echo"); // 关闭回显
	getchar();
	if(strcmp(admin_name, "赖丽") == 0 && strcmp(admin_pwd, "20040117") == 0)
	{
		printf("\n管理员登录成功...\n");
		sleep(1);
		system("clear");
		return 1;
	}
	else
	{
		printf("\n\n您输入的账号或密码不正确\n");

	}
	press_any_key();

	return 0;

}

void admin_revise_member(void)
{
	char num[50];
        member_info mi;
	system("clear");
        printf("\n请输入要修改的会员的卡号/会员ID/手机号：");
        scanf("%s", num);
        getchar();
	system("clear");
        FILE* fp = fopen(MEMBER_INFO_FILE, "r+");

        while(fread(&mi, sizeof(mi), 1, fp) == 1)
        {
                if(!mi.delete_state && strcmp(num, mi.card_num) == 0 || strcmp(num, mi.phone) == 0 || atol(num) == mi.mid)
                {
                        break;
                }
        }

        if(feof(fp))
        {
		printf("\n不存在此会员，修改失败！\n");

		press_any_key();
		system("clear");

        }
	 else
        {
                char select;
                printf("\n要修改的会员信息如下：\n");
                print_member_info(&mi);

                printf("\n是否确定要修改此会员(Y/N):");
		

                select = getchar();

                if(select == 'Y' || select == 'y')
                {
						
			revice_menu();
			getchar();
			int a;
			while(1)
			{
				scanf("%d", &a);

				switch(a)
				{
					case 1:
						revice_phone(&mi, fp);
						break;
					case 2:
						revice_mt(&mi, fp);
						break;
					case 0:
						printf("退出修改会员信息界面！\n");
						system("clear");
						return;
					default:
						printf("无效选择！请重新选择：\n");

				}
			}

		}
		else
		{
			printf("\n已取消修改该会员信息！\n");
			
		}

	}
	 getchar();
	 press_any_key();
	 system("clear");
	 fclose(fp);
}

void admin_seek_member()
{
	int op;
	system("clear");
	printf("\n管理员查询界面\n");
	printf("1.所有会员信息\n");
	printf("2.查看某个会员的信息\n");
	printf("0.回到管理员界面\n");
	printf("请选择你要进行的操作(0-2)：");

	scanf("%d", &op);
	getchar();
	switch(op)
	{
		case 1:
			all_member();
			break;
		case 2:
			member_show();
			break;
		case 0:
			return;
		default:
			printf("无效选择，请重新选择！\n");
	}

}

void all_member()
{
	member_info mi;
	system("clear");
	printf("\n下面是所有会员的信息\n");

	FILE* fp = fopen(MEMBER_INFO_FILE, "rb");

	if(fp == NULL)
	{
		printf("保存会员信息的文件未打开或还没有注册会员！\n");
		return;
	}
	while(fread(&mi, sizeof(mi), 1, fp))
	{
		print_member_info(&mi);
		printf("\n");

		if(feof(fp))
		{
			break;
		}
	}
	fclose(fp);
	press_any_key();
	system("clear");
}

void check_expiration() {
    time_t now = time(NULL);  // 获取系统当前时间
    time_t warning = now + 7*24*60*60; // 7天后
    
    FILE *fp = fopen(MEMBER_INFO_FILE, "rb");
    
    member_info mi;
    int count = 0;
    system("clear");
    printf("\n即将到期会员列表:\n");
    printf("================================\n");

    while(fread(&mi, sizeof(mi), 1, fp)) {
	    if(!mi.delete_state && mi.expire_time <= warning )
	    {
		    struct tm* dt;
		    dt = localtime(&mi.expire_time);

		    printf("卡号: %s\n", mi.card_num);
		    printf("姓名: %s\n", mi.name);
		    printf("手机: %s\n", mi.phone);
		    printf("到期时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);
		    printf("--------------------------------\n");
		    count++;
	    }
    }
    
    fclose(fp);
    
    if(count == 0) {
        printf("近期没有即将到期的会员\n");
    } else {
        printf("共 %d 位会员即将到期\n", count);
    }
    getchar();
    press_any_key();
    system("clear");

}

void revice_phone(member_info* mi, FILE* fp)
{
	printf("\n请输入手机号：");
	scanf("%s", mi->phone);
	getchar();
	printf("%s\n", mi->phone);

	fseek(fp, -sizeof(*mi), SEEK_CUR);

	fwrite(mi, sizeof(*mi), 1, fp);
	system("clear");
	printf("\n手机号修改成功！");

	press_any_key();
	system("clear");
	revice_menu();
	
	return;
}

void revice_mt(member_info* mi, FILE* fp)
{
	printf("\n请输入会员类型（1-次卡,2-月卡,3-年卡）：");
        scanf("%d", (int*)&(mi->mt));
	getchar();	
        if(mi->mt == cika)
        {
                printf("\n剩余次数：");
                scanf("%d", &(mi->remain_cnt));
                getchar();
        }

        mi->reg_time = time(NULL);  // 获取时间戳

        if(mi->mt == yueka)
                mi->expire_time = mi->reg_time + 30 * 24 * 60 * 60;
        else
                mi->expire_time = mi->reg_time + 365 * 24 * 60 * 60;

	fseek(fp, -sizeof(*mi), SEEK_CUR);

        fwrite(mi, sizeof(*mi), 1, fp);


	printf("\n修改成功！");
	press_any_key();
	system("clear");
	printf("\n更新会员信息：\n");
	print_member_info(mi);
	press_any_key();
        system("clear");
        revice_menu();

}

void revice_menu(void)
{
	
	printf("\n请选择要修改的信息：\n");

	printf("1.手机号修改\n");
	printf("2.会员类型修改\n");
	printf("0.退出修改界面\n");

	printf("请输入操作选项(0-2)：");
}
