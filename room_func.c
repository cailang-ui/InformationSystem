#include "hotel.h"


void addroom() //添加房间信息函数
{
	clear();
	Header("添加房间");//调用peintHeader函数，显示添加房间标题

	if (roomcount >= MAX_ROOMS) 
	{//检测房间数是否已达到上限，如果达到上限，显示提示信息，并返回
		printf("房间数量已达上限!\n");
		pressanyKey();
		return;
	}

	Room newRoom;//创建Room结构体变量newRoom
	printf("\n房间号: ");
	scanf("%d", &newRoom.roomnumber);
	clearInput();

	// 检查房间号是否已存在
	for (int i = 0; i < roomcount; i++) //遍历数组检测房间号是否存在
	{
		if (Rooms[i].roomnumber == newRoom.roomnumber) //如果房间号存在，显示提示信息并返回
		{
			printf("该房间号已存在!\n");
			pressanyKey();
			return;
		}
	}
	//输入客户信息，并去除末尾的'\n'
	printf("客人姓名: ");
	fgets(newRoom.username, sizeof(newRoom.username), stdin);
	newRoom.username[strcspn(newRoom.username, "\n")] = '\0';
	printf("身份证号: ");
	fgets(newRoom.ID_card, sizeof(newRoom.ID_card), stdin);
	newRoom.ID_card[strcspn(newRoom.ID_card, "\n")] = '\0';
	printf("电话号码: ");
	fgets(newRoom.phone, sizeof(newRoom.phone), stdin);
	newRoom.phone[strcspn(newRoom.phone, "\n")] = '\0';
	printf("VIP用户(1是/0否): ");
	scanf("%d", &newRoom.isVIP);
	clearInput();//清屏
	newRoom.ischeck_in = 1;//房间占用状态改为1
	Rooms[roomcount++] = newRoom;//将新房间添加到数组//房间计数器增加
	printf("\n房间添加成功!\n");
	saveData();
	pressanyKey();
}


//修改房间信息
void modroom()
{
	clear();
	Header("修改房间信息");

	if(roomcount == 0) {
		printf("没有可修改的房间信息!\n");
		pressanyKey();
		return;
	}

	int roomNumber;
	printf("\n请输入要修改的房间号: ");
	scanf("%d", &roomNumber);
	clearInput();

	int index = -1;
	for (int i = 0; i < roomcount; i++) {
		if (Rooms[i].roomnumber == roomNumber) {
			index = i;
			break;
		}
	}

	if (index == -1) {
		printf("未找到该房间号!\n");
		pressanyKey();
		return;
	}

	printf("\n当前房间信息:\n");
	printf("房间号: %d\n", Rooms[index].roomnumber);
	printf("客人姓名: %s\n", Rooms[index].username);
	printf("身份证号: %s\n", Rooms[index].ID_card);
	printf("电话号码: %s\n", Rooms[index].phone);
	printf("VIP状态: %s\n", Rooms[index].isVIP ? "是" : "否");
	printf("\n请输入新的信息(直接回车保持原值):\n");

	char input[50];
	printf("客人姓名: ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		input[strcspn(input, "\n")] = '\0';
		strcpy(Rooms[index].username, input);
	}

	printf("身份证号: ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		input[strcspn(input, "\n")] = '\0';
		strcpy(Rooms[index].ID_card, input);
	}

	printf("电话号码: ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		input[strcspn(input, "\n")] = '\0';
		strcpy(Rooms[index].phone, input);
	}

	printf("VIP状态(1/0): ");
	if (fgets(input, sizeof(input), stdin) != NULL && input[0] != '\n') {
		Rooms[index].isVIP = atoi(input);
	}
	printf("\n房间信息修改成功!\n");
	saveData();
	pressanyKey();

}


//删除房间信息
void deleteroom() {
    clear();
    Header("删除房间");

    if (roomcount == 0) {
        printf("没有可删除的房间信息!\n");
        pressanyKey();
        return;
    }

    int roomNumber;
    printf("\n请输入要删除的房间号: ");
    scanf("%d", &roomNumber);
    clearInput();

    int index = -1;
    for (int i = 0; i < roomcount; i++) {
        if (Rooms[i].roomnumber == roomNumber) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("未找到该房间号!\n");
        pressanyKey();
        return;
    }

    printf("\n确认删除房间 %d 的信息? (y/n): ", roomNumber);
    char confirm = getchar();
    clearInput();


    if (confirm == 'Y' || confirm == 'y') {
        for (int i = index; i < roomcount - 1; i++) {
            Rooms[i] = Rooms[i + 1];
        }
        roomcount--;
        printf("房间信息已删除!\n");
    } else {
        printf("取消删除操作!\n");
    }
	saveData();
	pressanyKey();
}



void displayrooms() {
    clear();
    Header("所有房间信息");

    if (roomcount == 0) {
        printf("没有房间信息可显示!\n");
        pressanyKey();
        return;
    }

    printf("\n%-8s %-15s %-20s %-15s %-6s\n",
           "房间号", "姓名", "身份证号", "电话", "VIP");
    printf("********************\n");

    for (int i = 0; i < roomcount; i++) {
        printf("%-8d %-15s %-20s %-15s %-6s\n",
               Rooms[i].roomnumber,
               Rooms[i].username,
               Rooms[i].ID_card,
               Rooms[i].phone,
               Rooms[i].isVIP ? "是" : "否"
              );
    }

    printf("\n共 %d 个房间\n", roomcount);
    saveData();
	pressanyKey();
}
