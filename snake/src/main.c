#include <stdio.h>
#include <stdlib.h>//srand() rand()
#include <time.h>
#include <windows.h>//Sleep()
#include "snake.h"


int main()
{
    srand(time(NULL));//仅在程序初始化时调用一次（如 main 函数开头），避免重复初始化导致随机数重复。
    init_snake();//初始化蛇
    creat_food();//创建食物坐标
    draw_all();//绘制界面

    while(1)
    {
        //蛇移动
        check_key();//键盘检测 返回方向
        move_snake();//移动蛇

        //判断是否吃到食物
        eat_food();//判断蛇是否吃到食物，如果吃到蛇长度+1，重新生成食物

        //判断游戏是否结束
        if(is_hit_wall()==1 || is_hit_self()==1)
        {
            printf("\033[2J\033[H");
            printf("游戏结束！\n");
            return 0;
        }
        
        printf("\033[2J\033[H");//清屏
        draw_all();//画边框、蛇
        Sleep(300);// 延迟300毫秒，控制移动速度，使游戏更加流畅
    }

    return 0;
}