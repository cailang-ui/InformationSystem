#include "hotel.h"


//添加vip用户
void addvip() {
    clear();
    Header("添加VIP用户");

    if (vipcount >= MAX_VIP) {
        printf("VIP用户数量已达上限!\n");
        pressanyKey();
        return;
    }

    VIP newVIP;
    printf("\nVIP卡号: ");
    scanf("%d", &newVIP.vipNumber);
    clearInput();

    // 检查VIP卡号是否已存在
    for (int i = 0; i < vipcount; i++) {
        if (VIPs[i].vipNumber == newVIP.vipNumber) {
            printf("该VIP卡号已存在!\n");
            pressanyKey();
            return;
        }
    }

    printf("姓名: ");
    fgets(newVIP.VIPusername, sizeof(newVIP.VIPusername), stdin);
    newVIP.VIPusername[strcspn(newVIP.VIPusername, "\n")] = '\0';

    printf("电话号码: ");
    fgets(newVIP.phone, sizeof(newVIP.phone), stdin);
    newVIP.phone[strcspn(newVIP.phone, "\n")] = '\0';

    printf("身份证号: ");
    fgets(newVIP.ID_card, sizeof(newVIP.ID_card), stdin);
    newVIP.ID_card[strcspn(newVIP.ID_card, "\n")] = '\0';

    printf("初始积分: ");
    scanf("%d", &newVIP.score);
    clearInput();
    VIPs[vipcount++] = newVIP;
    printf("\nVIP用户添加成功!\n");
    saveData();
    pressanyKey();
}



//修改VIP用户信息
void modvip() {
	clear();
	Header("修改VIP信息");

	if (vipcount == 0) {
		printf("没有可修改的VIP信息!\n");
		pressanyKey();
		return;
	}

	int vipNumber;
	printf("\n请输入要修改的VIP卡号: ");
	scanf("%d", &vipNumber);
	clearInput();

	int index = -1;
	for (int i = 0; i < vipcount; i++) {
		if (VIPs[i].vipNumber == vipNumber) {
			index = i;
			break;
		}
	}

	if (index == -1) {
		printf("未找到该VIP卡号!\n");
		pressanyKey();
		return;
	}

	printf("\n当前VIP信息:\n");
	printf("VIP卡号: %d\n", VIPs[index].vipNumber);
	printf("姓名: %s\n", VIPs[index].VIPusername);
	printf("电话号码: %s\n", VIPs[index].phone);
	printf("身份证号: %s\n", VIPs[index].ID_card);
	printf("积分: %d\n", VIPs[index].score);
	printf("\n请输入新的信息(直接回车保持原值):\n");

	char input[50];
	printf("姓名: ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		input[strcspn(input, "\n")] = '\0';
		strcpy(VIPs[index].VIPusername, input);
	}

	printf("电话号码: ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		input[strcspn(input, "\n")] = '\0';
		strcpy(VIPs[index].phone, input);
	}

	printf("身份证号: ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		input[strcspn(input, "\n")] = '\0';
		strcpy(VIPs[index].ID_card, input);
	}

	printf("积分: ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		VIPs[index].score = atoi(input);
	}
	printf("\nVIP信息修改成功!\n");
	saveData();
	pressanyKey();
}


//删除vip用户信息
void deletevip()
{
	clear();
	Header("删除VIP用户");

	if (vipcount == 0) {
		printf("没有可删除的VIP信息!\n");
		pressanyKey();
		return;
	}

	int vipNumber;
	printf("\n请输入要删除的VIP卡号: ");
	scanf("%d", &vipNumber);
	clearInput();

	int index = -1;
	for (int i = 0; i < vipcount; i++) {
		if (VIPs[i].vipNumber == vipNumber) {
			index = i;
			break;
		}
	}

	if (index == -1) {
		printf("未找到该VIP卡号!\n");
		pressanyKey();
		return;
	}

	printf("\n确认删除VIP卡号 %d 的信息? (y/n): ", vipNumber);
	char confirm = getchar();
	clearInput();

	if (confirm == 'Y' || confirm == 'y') {
		// 更新关联房间的VIP状态
		for (int i = 0; i < roomcount; i++) {
			if (strcmp(Rooms[i].ID_card, VIPs[index].ID_card) == 0) {
				Rooms[i].isVIP = 0;
			}
		}

		// 删除VIP记录
		for (int i = index; i < vipcount - 1; i++) {
			VIPs[i] = VIPs[i + 1];
		}
		vipcount--;

		printf("VIP信息已删除!\n");
	} else {
		printf("取消删除操作!\n");
	}
	saveData();
	pressanyKey();
}


//陈列vip信息
void displayvips()
{
	clear();
	Header("所有VIP用户信息");

	if (vipcount == 0) {
		printf("没有VIP信息可显示!\n");
		pressanyKey();
		return;
	}

	printf("\n%-8s %-15s %-15s %-20s %-8s\n", 
			"VIP卡号", "姓名", "电话", "身份证号", "积分");
	printf("********************\n");

	for (int i = 0; i < vipcount; i++) {
		printf("%-8d %-15s %-15s %-20s %-8d\n",
				VIPs[i].vipNumber,
				VIPs[i].VIPusername,
				VIPs[i].phone,
				VIPs[i].ID_card,
				VIPs[i].score
		      );
	}

	printf("\n共 %d 个VIP用户\n", vipcount);
	saveData();
	pressanyKey();
}
