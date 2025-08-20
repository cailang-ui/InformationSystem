#include "hotel.h"

//主菜单
void mainmenu()
{
	clear();
	char choice[3];

	do
	{
		Header("酒店信息管理系统");

		printf("\n1.管理员登陆");
		printf("\n2.用户菜单");
		printf("\n3.退出系统");
		printf("\n请输入>:");

		if(fgets(choice, sizeof(choice), stdin) == NULL)
			break;

		switch(choice[0])
		{
			case '1':
				if(admin_passwd())
				{
					adminmenu();
				}
				else
				{
					printf("\n管理员密码错误！\n");
					pressanyKey();
				}
				break;
			case '2':
				usermenu();
				break;
			case '3':
				printf("\n感谢您的使用，欢迎下次光临！\n");
				exit(0);
			default:
				printf("\n输入无效，请重新输入！\n");
				pressanyKey();
		}
	}while(1);
	saveData();
	pressanyKey();
}


//管理员列表
void adminmenu()
{
	clear();
	char choice[3];

	do
	{
		Header("管理员菜单");

		printf("\n1.房间信息管理");
		printf("\n2.VIP用户信息管理");
		printf("\n3.信息查询");
		printf("\n4.返回主菜单");
		printf("\n请输入>:");
		
		if(fgets(choice, sizeof(choice), stdin) == NULL)
                        break;
		
		switch(choice[0])
		{
			case '1':
				roommanagement();
				break;
			case '2':
				vipmanagement();
				break;
			case '3':
				searchInfo();
				break;
			case '4':
				return;
			default:
				printf("\n输入无效，请重新输入！\n");
				pressanyKey();
		}
	}
	while(1);
	saveData();
	pressanyKey();
}


//用户列表
void usermenu()
{
	clear();
	char choice[3];

	do
	{
		Header("用户菜单");

		printf("\n1.按房间号查询信息");
		printf("\n2.按VIP卡号查询信息");
		printf("\n3.返回主菜单");
		printf("\n请输入>:");

		if(fgets(choice, sizeof(choice), stdin) == NULL)
                        break;
		
		switch(choice[0])
		{
			case '1':
				searchroom();
				break;
			case '2':
				searchVIP();
				break;
			case '3':
				return;
			default:
				printf("\n输入无效，请重新输入！\n");
				pressanyKey();
		}
	}
	while(1);
	saveData();
	pressanyKey();
}
