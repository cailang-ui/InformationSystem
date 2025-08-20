#include "hotel.h"
#include <unistd.h>
//管理员密码验证
int admin_passwd()
{
	char password[15];

	printf("\n请输入管理员密码: ");

	if(fgets(password, sizeof(password), stdin) == NULL) 
	{
		return 0;
	}

	// 去除换行符
	password[strcspn(password, "\n")] = '\0';
	return strcmp(password, ADMIN_PASSWORD) == 0;
}


//清屏函数
void clear()
{
	sleep(1);
	system("clear");
}


//清空输入缓冲区
void clearInput()
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);//遇到\n返回
}


//等待用户输入
void pressanyKey() 
{
	printf("\n请按任意键返回...\n");
        // 关闭终端行缓冲和回显功能
        system("stty -icanon -echo");
        getchar();
        // 恢复终端行缓冲和回显功能
        system("stty icanon echo");
        clear();
}



//标题装饰
void Header(const char* title)
{
	printf("\n********************\n");
	printf("| %s |\n", title);
	printf("********************\n");
}
