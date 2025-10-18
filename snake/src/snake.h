#ifndef SNAKE_H  // 防止头文件重复包含
#define SNAKE_H

#define MAX_ROW 10// 边框总行数（0~10），有效游戏区域行：1~9
#define MAX_COL 20// 边框总列数（0~20），有效游戏区域列：1~19

// 声明全局变量（供其他文件访问）
extern int current_dir;  // 添加这一行

// 函数声明
void init_snake();//初始化蛇
int is_snake_body(int , int );//判断是否蛇身
void creat_food();//创建食物
void draw_all();//绘制边框、蛇、食物
void check_key();//键盘检测 返回方向
void move_snake();//移动蛇
void eat_food();//判断蛇是否吃到食物，如果吃到蛇长度+1，重新生成食物
int is_hit_wall();//蛇撞墙 1-撞墙 0-未撞墙
int is_hit_self();//撞自己 1-撞自己 0-未撞自己


#endif