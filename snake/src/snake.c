#include <stdio.h>
#include <stdlib.h>//rand()
#include <conio.h>//getch() kbhit()
#include "snake.h"   // 包含对应的头文件

#define snake_Max 50// 蛇最大长度

struct snakeNode
{
    int x;
    int y;
};

int current_dir;//  0-上 1-下 2-左 3-右
int food_x, food_y;//食物坐标
int snake_length = 2;// 蛇长度，初始为2
struct snakeNode snake[snake_Max];// 定义蛇节点数组

void init_snake()//初始化蛇
{
    snake[0].x = 3;
    snake[0].y = 5;

    snake[1].x = 3;
    snake[1].y = 4;

    current_dir = 3;//初始方向-右
}

//判断蛇身 1-蛇身 0-非蛇身
int is_snake_body(int i, int j)
{
    int k;
    //判断蛇身
    for(k=1; k<snake_length; ++k)
    {
        if(snake[k].x==i && snake[k].y==j)
        {
            return 1;//蛇身
        }
    }
    return 0;//非蛇身
}

void creat_food()//创建食物
{
    int k;
    int is_valid;
    do{
        is_valid = 1;//0-无效 1-有效，输出食物坐标

        // 1. 随机生成坐标（范围：边框内部）
        food_x = 1+rand()%(MAX_ROW-1);//[1,MAX_ROW-1]
        food_y = 1+rand()%(MAX_COL-1);//[1,MAX_COL-1]

        // 2. 检查是否和蛇头重合
        if(food_x==snake[0].x && food_y==snake[0].y)
        {
            is_valid = 0;//无效
        }

        // 3. 检查是否和蛇身重合
        for(k=1; k<snake_length; ++k)
        {
            if(food_x==snake[k].x && food_y==snake[k].y)
            {
                is_valid = 0;//无效
                break;
            }
        }
    }while(0 == is_valid);//无效则重新生成
}

void draw_all()//绘制所有
{
    int i,j;
    for(i=0; i<=MAX_ROW; ++i)
    {
        for(j=0; j<=MAX_COL; ++j)
        {
            if(i==0 || i==MAX_ROW)//画上下边框 第0、10行画
            {
                printf("-");
            }
            else if(j==0 || j==MAX_COL)//画左右边框 第0、20列画
            {
                printf("|");
            }
            else if(snake[0].x==i && snake[0].y==j)//蛇头
            {
                printf("@");
            }
            else if(is_snake_body(i,j)==1)//蛇身
            {
                printf("*");
            }
            else if(food_x==i && food_y==j)//食物
            {
                printf("#");
            }
            else
            printf(" ");
        }
    printf("\n");//每行结束后换行
    }
}

void check_key()//键盘检测 返回方向
{
    if(kbhit())//键盘有按键按下
    {
        unsigned char key = getch();//先读取按键，会阻塞程序等待输入，使用应该在kbhit()之后
        if(key==0xE0)//0xE0-方向键初始返回值
        {
            key = getch();
            switch(key)
            {
                case 0x48://上
                {
                    if(current_dir != 1)//当前方向不是下
                    current_dir = 0;
                }break;
                case 0x50://下
                {
                    if(current_dir != 0)//当前方向不是上
                    current_dir = 1;
                }break;
                case 0x4B://左
                {
                    if(current_dir != 3)//当前方向不是右
                    current_dir = 2;
                }break;
                case 0x4D://右
                {
                    if(current_dir != 2)//当前方向不是左
                    current_dir = 3;
                }break;
            }
        }
    }
}


void move_snake()//移动蛇
{
    int k;
    int old_x = snake[0].x;
    int old_y = snake[0].y;
    struct snakeNode temp;

    switch(current_dir)//根据当前方向移动蛇
    {
        case 0://上
        {
            snake[0].x --;
        }break;
        case 1://下
        {
            snake[0].x ++;
        }break;
        case 2://左
        {
            snake[0].y --;
        }break;
        case 3://右
        {
            snake[0].y ++;
        }break;
    }

    // 修复蛇身移动逻辑
    for(k=1; k<snake_length; ++k)
    {
        // 保存当前位置
        temp.x = snake[k].x;
        temp.y = snake[k].y;

        // 移动到前一个位置
        snake[k].x = old_x;
        snake[k].y = old_y;

        // 更新old位置为当前位置，用于下一个节点
        old_x = temp.x;
        old_y = temp.y;
    }
}

void eat_food()//判断蛇是否吃到食物，如果吃到蛇长度+1，重新生成食物
{
    if(snake[0].x==food_x && snake[0].y==food_y)//蛇头坐标等于食物坐标，吃到食物
    {
        snake_length ++;//蛇长度加1
        creat_food();//重新生成食物
    }
}

int is_hit_wall()//蛇撞墙 1-撞墙 0-未撞墙
{
    //碰到上下边框
    if(snake[0].x<=0 || snake[0].x>=MAX_ROW)
    return 1;

    //碰到左右边框
    if(snake[0].y<=0 || snake[0].y>=MAX_COL)
    return 1;

    //没撞墙
    return 0;
}

int is_hit_self()//撞自己 1-撞自己 0-未撞自己
{
    int k;
    for(k=1; k<snake_length; ++k)
    {
        if(snake[k].x==snake[0].x && snake[k].y==snake[0].y)
        return 1;
    }

    //未撞自己
    return 0;
}