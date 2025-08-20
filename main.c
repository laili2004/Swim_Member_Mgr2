#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "member.h"
#include "admin.h"
#include "check.h"
//#include "function.h"

void user_menu();
void admin_menu();

const char* greeting()
{
	time_t now = time(NULL);
	struct tm* tm = localtime(&now);
	int hour = tm->tm_hour;
	if(hour >= 5 && hour < 11) return "早上好！";
	else if(hour >= 11 && hour < 13) return "中午好！";
	else if(hour >= 13 && hour < 18) return "下午好！";
	else if(hour >= 18 && hour < 23) return "晚上好！";
	else return "夜深了";
}

void system_title()
{
	time_t now = time(NULL);
	struct tm* dt;
	dt = localtime(&now);
	printf("\n%s\n", greeting());
	printf("\n当前时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);

}

int main()
{
	int op, choice;
		
	while(1)
	{	
		system("clear");
		system_title();
		user_menu();
		if(scanf("%d", &op) != 1)
		{
			printf("请输入数字选项！\n");
			getchar();
			continue;
		}
		switch (op)
		{
			case 1:
				member_show();
				break;
			case 2:
				check_in();
				break;
			case 3:
				check_out();
				break;
			case 4:
				if(admin_login())
				{
					do
					{
						system_title();
						admin_menu();
						if(scanf("%d", &choice) != 1)
						{
							printf("请输入数字选项！\n");
							getchar();
							continue;
						}
						switch(choice)
						{
							case 1:
								
								member_reg();
								break;
							case 2:
								admin_seek_member();
								break;
							case 3:
								admin_revise_member();
								break;
							case 4:
								check_expiration();
								break;
							case 5:
								member_del();
								break;
							case 0:
								break;
							default:
								printf("无效选择！请重新选择：\n");

						}
					}
					while(choice != 0);
				}
				break;
			case 0:
				printf("感谢您的使用！\n");
				return 0;
			default:
				printf("无效选择！请重新选择：\n");


		}
	}

	return 0;
}


// 用户界面
void user_menu()
{

	printf("\n会员管理系统 - 用户菜单\n");
	printf("1.会员自助查询\n");  // member_show();
	printf("2.会员入场\n");  // check_in();
        printf("3.会员离场\n");  // check_out();
        printf("4.管理员登录\n");  // login
        printf("0.退出系统\n");

        printf("请选择你要进行的操作(0-4)：");

}

// 管理员界面
void admin_menu()
{
        printf("\n会员管理系统 - 管理员菜单\n");
        printf("1.会员注册与发卡\n");  // member_reg();
        printf("2.会员信息查询\n");  // member_show();
        printf("3.会员信息修改\n");  // admin_revise_member();
        printf("4.会员到期提醒\n");  // check_expiration();
        printf("5.会员注销\n");  // member_del();
        printf("0.退出管理员界面\n");

        printf("请选择你要进行的操作(0-5)：");
}


