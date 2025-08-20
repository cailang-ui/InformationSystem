#include "hotel.h"
#include <gtk/gtk.h>
#include <string.h>

// 登录按钮点击事件
void on_login_clicked(GtkWidget *button, gpointer data) {
    const gchar *username = gtk_entry_get_text(GTK_ENTRY(data)); // 获取用户名输入框内容
    const gchar *password = gtk_entry_get_text(GTK_ENTRY(data + 1)); // 获取密码输入框内容

    // 验证逻辑（替换为你的C语言登录验证函数）
    if (strcmp(username, "admin") == 0 && strcmp(password, "123456") == 0) {
        gtk_widget_destroy(gtk_widget_get_toplevel(button)); // 关闭登录窗口
        gtk_show_uri_on_window;

    } else {
        gtk_label_set_text(GTK_LABEL(data + 2), "用户名或密码错误！"); // 显示错误提示
    }
}

// 创建登录窗口
void show_login_window() {
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "酒店信息管理系统 - 登录");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 300);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // 创建布局容器（垂直盒子）
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    // 添加标题标签
    GtkWidget *title = gtk_label_new("酒店信息管理系统");
    gtk_box_pack_start(GTK_BOX(vbox), title, FALSE, FALSE, 10);

    // 用户名输入框
    GtkWidget *user_label = gtk_label_new("用户名：");
    GtkWidget *user_entry = gtk_entry_new();
    gtk_box_pack_start(GTK_BOX(vbox), user_label, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), user_entry, FALSE, FALSE, 5);

    // 密码输入框（隐藏明文）
    GtkWidget *pass_label = gtk_label_new("密码：");
    GtkWidget *pass_entry = gtk_entry_new();
    gtk_entry_set_visibility(GTK_ENTRY(pass_entry), FALSE); // 隐藏输入
    gtk_box_pack_start(GTK_BOX(vbox), pass_label, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), pass_entry, FALSE, FALSE, 5);

    // 错误提示标签
    GtkWidget *error_label = gtk_label_new("");
    gtk_box_pack_start(GTK_BOX(vbox), error_label, FALSE, FALSE, 5);

    // 登录按钮
    GtkWidget *login_btn = gtk_button_new_with_label("登录");
    g_signal_connect(login_btn, "clicked", G_CALLBACK(on_login_clicked), 
                    (gpointer)(user_entry, pass_entry, error_label)); // 传递输入框指针
    gtk_box_pack_start(GTK_BOX(vbox), login_btn, FALSE, FALSE, 20);

    gtk_widget_show_all(window);
}

int main(int argc, char *argv[]) {
	/*loadData();
	saveData();
	mainmenu();*/
    gtk_init(&argc, &argv);
    show_login_window();
    gtk_main(); // 启动GTK主循环
    return 0;
}

/*int main()
{
	
	loadData();
	saveData();
	mainmenu();
	clear();
	return 0;
}*/
