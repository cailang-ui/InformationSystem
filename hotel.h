#ifndef HOTEL_H
#define HOTEL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_ROOMS 50
#define MAX_VIP 20
#define ADMIN_PASSWORD "20251100"
#define DATA_FILE "hotel_data.dat"


//房间结构体Room
typedef struct
{
	int roomnumber;//房间号
	char username[20];//客户姓名
	char ID_card[20];//身份证号
	char phone[15];//电话号
	int ischeck_in;//房间是否入住
	int isVIP;//是否为VIP
}Room;


//VIP会员结构体
typedef struct
{
	int vipNumber;//会员编号
	char VIPusername[20];//VIP用户姓名
	char phone[15];//电话号
	int score;//积分
	char ID_card[20];//身份证号
	char record_date[20];//注册时间
}VIP;


extern Room Rooms[MAX_ROOMS];//声明房间结构体类型的全局变量
extern VIP VIPs[MAX_VIP];//声明VIP结构体类型的全局变量
extern int roomcount;//声明int型的房屋数量计数器
extern int vipcount;//声明int型的VIP数量计数器



void mainmenu();//主菜单列表
void adminmenu();//管理员列表
void usermenu();//用户列表
void roommanagement();//房间信息管理
void vipmanagement();//VIP信息管理
void searchInfo();//搜索函数




void addroom();//添加房间信息
void modroom();//修改房间信息
void deleteroom();//删除房间信息
void displayrooms();//陈列房间信息



void addvip();//添加vip用户信息
void modvip();//修改vip用户信息
void deletevip();//删除vip用户信息
void displayvips();//陈列vip信息



void searchroom();//根据房间号进行搜索
void searchVIP();//根据VIP卡号进行搜索



int admin_passwd();//管理员密码验证
void pressanyKey();//提示用户等待函数
void clear();//清屏函数
void clearInput();//清理输入缓冲区
void Header(const char* title);//标题函数


void saveData();//将数据保存到文件
void loadData();//读取文件数据


#endif
