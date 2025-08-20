#include "hotel.h"


Room Rooms[MAX_ROOMS];//声明房间结构体类型的全局变量
VIP VIPs[MAX_VIP];//声明VIP结构体类型的全局变量
int roomcount;//声明int型的房屋数量计数器
int vipcount;//声明int型的VIP数量计数器



//房间信息管理
void roommanagement()
{
	clear();
	char choice[3];

	do 
	{
		Header("房间管理");

		printf("\n1. 添加房间");
		printf("\n2. 修改房间信息");
		printf("\n3. 删除房间");
		printf("\n4. 显示所有房间");
		printf("\n5. 返回管理员菜单");
		printf("\n请选择>:");

		if (fgets(choice, sizeof(choice), stdin) == NULL)
			break;

		switch (choice[0])
		{
			case '1':
				addroom();
				break;
			case '2':
				modroom();
				break;
			case '3':
				deleteroom();
				break;
			case '4':
				displayrooms();
				break;
			case '5':
				return;
			default:
				printf("\n无效选择!\n");
				pressanyKey();
		}
	} while (1);
	saveData();
	pressanyKey();
}


//VIP信息管理
void vipmanagement()
{
	clear();
	char choice[3];

	do
	{
		Header("VIP用户管理");

		printf("\n1. 添加VIP用户");
		printf("\n2. 修改VIP信息");
		printf("\n3. 删除VIP用户");
		printf("\n4. 显示所有VIP");
		printf("\n5. 返回管理员菜单");
		printf("\n请选择:>");

		if (fgets(choice, sizeof(choice), stdin) == NULL)
			break;

		switch (choice[0])
		{
			case '1':
				addvip();
				break;
			case '2':
				modvip();
				break;
			case '3':
				deletevip();
				break;
			case '4':
				displayvips();
				break;
			case '5':
				return;
			default:
				printf("\n无效选择!\n");
				pressanyKey();
		}
	} while (1);
	saveData();
	pressanyKey();
}


//搜索列表
void searchInfo()
{
	clear();
	char choice[3];

	do 
	{
		Header("信息查询");

		printf("\n1. 按房间号查询");
		printf("\n2. 按VIP卡号查询");
		printf("\n3. 返回管理员菜单");
		printf("\n请选择:>");

		if (fgets(choice, sizeof(choice), stdin) == NULL)
			break;

		switch (choice[0]) 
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
				printf("\n无效选择!\n");
				pressanyKey();
		}
	} while (1);
	saveData();
	pressanyKey();
}


//以房间号搜索
void searchroom()
{
	clear();
	Header("按房间号查询");

	if(roomcount == 0) {
		printf("没有可查询的房间信息!\n");
		pressanyKey();
		return;
	}

	int roomNumber;
	printf("\n请输入要查询的房间号: ");
	scanf("%d", &roomNumber);
	clearInput();

	int found = 0;
	for (int i = 0; i < roomcount; i++) {
		if (Rooms[i].roomnumber == roomNumber) {
			found = 1;

			printf("\n房间信息:\n");
			printf("----------------------------------------\n");
			printf("房间号: %d\n", Rooms[i].roomnumber);
			printf("客人姓名: %s\n", Rooms[i].username);
			printf("身份证号: %s\n", Rooms[i].ID_card);
			printf("电话号码: %s\n", Rooms[i].phone);
			printf("VIP状态: %s\n", Rooms[i].isVIP ? "是" : "否");
			printf("入住状态: %s\n", Rooms[i].ischeck_in ? "已入住" : "空房");
			printf("----------------------------------------\n");

			// 如果是VIP用户，显示VIP信息
			if (Rooms[i].isVIP) {
				for (int j = 0; j < vipcount; j++) {
					if (strcmp(VIPs[j].ID_card, Rooms[i].ID_card) == 0) {
						printf("\nVIP信息:\n");
						printf("----------------------------------------\n");
						printf("VIP卡号: %d\n", VIPs[j].vipNumber);
						printf("姓名: %s\n", VIPs[j].VIPusername);
						printf("电话号码: %s\n", VIPs[j].phone);
						printf("积分: %d\n", VIPs[j].score);
						printf("注册日期: %s\n", VIPs[j].record_date);
						printf("----------------------------------------\n");
						break;
					}
				}
			}

			break;
		}
	}

	if (!found) {
		printf("\n未找到该房间号!\n");
	}
	saveData();
	pressanyKey();
}


//以VIP卡号进行搜索
void searchVIP()
{
	clear();
	Header("按VIP卡号查询");

	if (vipcount == 0) {
		printf("没有可查询的VIP信息!\n");
		pressanyKey();
		return;
	}

	int vipNumber;
	printf("\n请输入要查询的VIP卡号: ");
	scanf("%d", &vipNumber);
	clearInput();

	int found = 0;
	for (int i = 0; i < vipcount; i++) {
		if (VIPs[i].vipNumber == vipNumber) {
			found = 1;

			printf("\nVIP信息:\n");
			printf("----------------------------------------\n");
			printf("VIP卡号: %d\n", VIPs[i].vipNumber);
			printf("姓名: %s\n", VIPs[i].VIPusername);
			printf("电话号码: %s\n", VIPs[i].phone);
			printf("积分: %d\n", VIPs[i].score);
			printf("注册日期: %s\n", VIPs[i].record_date);
			printf("----------------------------------------\n");

			// 查找该VIP用户的房间信息
			int roomFound = 0;
			for (int j = 0; j < roomcount; j++) {
				if (strcmp(VIPs[i].ID_card, Rooms[j].ID_card) == 0) {
					roomFound = 1;
					printf("\n房间信息:\n");
					printf("----------------------------------------\n");
					printf("房间号: %d\n", Rooms[j].roomnumber);
					printf("客人姓名: %s\n", Rooms[j].username);
					printf("身份证号: %s\n", Rooms[j].ID_card);
					printf("电话号码: %s\n", Rooms[j].phone);
					printf("入住状态: %s\n", Rooms[j].ischeck_in ? "已入住" : "空房");
					printf("----------------------------------------\n");
				}
			}

			if (!roomFound) {
				printf("\n该VIP用户暂无房间信息.\n");
			}

			break;
		}
	}

	if (!found) {
		printf("\n未找到该VIP卡号!\n");
	}
	saveData();
	pressanyKey();
}
