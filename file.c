#include "hotel.h"


void saveData()
{
	FILE* fp = fopen("./hotel.dat", "wb");
	if(!fp)
	{
		printf("无法保存数据到文件！\n");
		return;
	}

	fwrite(&roomcount, sizeof(int), 1, fp);
	fwrite(Rooms, sizeof(Room), roomcount, fp);
	 printf("数据已成功保存到文件！\n");

	fwrite(&vipcount, sizeof(int), 1, fp);
	fwrite(VIPs, sizeof(VIP), vipcount, fp);

	fclose(fp);
}


void loadData()
{
	FILE* fp = fopen("./hotel.dat", "rb");
	if(!fp)
        {
                printf("未找到文件，将创建新文件！\n");
                return;
        }

	fread(&roomcount, sizeof(int), 1, fp);
	fread(Rooms, sizeof(Room), roomcount, fp);

	fread(&vipcount, sizeof(int), 1, fp);
	fread(VIPs, sizeof(VIP), vipcount, fp);
	printf("成功加载 %d 个房间和 %d 个VIP信息！\n", roomcount, vipcount);

	fclose(fp);
}
