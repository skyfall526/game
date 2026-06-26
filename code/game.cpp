#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));     // 初始化随机种子（标准函数 srand）

    // 外层循环：实现“反复玩，直到玩家选择退出”
    bool playAgain = true;
    while (playAgain) {
        // -------- 游戏状态变量（仅使用基本类型，禁止数组/函数/类） --------
        int hull = 100;          // 船体血量
        int fuel = 100;          // 燃料能源
        int distance = 300;      // 距离终点的距离（km），缩短至300提高可玩性
        int score = 0;           // 科学采集分数
        int turn = 1;            // 当前回合数
        bool gameOver = false;   // 是否触发结束条件

        cout << "\n======= [ 深空绝境：奇点逃离 ] =======" << endl;
        cout << "任务：在船体崩溃前，航行至 0km 安全区！" << endl;
        cout << "-----------------------------------------------" << endl;

        // -------- 游戏主循环：只要未结束，就继续回合 --------
        while (hull > 0 && fuel > 0 && distance > 0 && !gameOver) {
            // ---- 绘制雷达进度条 (for 循环) ----
            cout << "\n[ 远程雷达图 ]" << endl;
            cout << "奇点 O";
            int pos = (300 - distance) / 15;   // 每格代表15km，进度条共20格
            if (pos > 19) pos = 19;            // 防止终点越界
            for (int i = 0; i < 20; i++) {
                if (i == pos) cout << "V";
                else cout << "-";
            }
            cout << " 基地" << endl;

            // ---- 显示当前状态 ----
            cout << "第 " << turn << " 回合 | 船体: " << hull
                 << "% | 燃料: " << fuel << "% | 剩余距离: " << distance << "km" << endl;
            cout << "当前科学分数: " << score << endl;

            // ---- 获取玩家指令 ----
            int choice;
            cout << "\n指令：1.全速前进  2.维修滑行  3.扫描数据  4.自毁退出  5.安全退出" << endl;
            cout << "执行编号: ";

            // 容错处理：非数字输入
            if (!(cin >> choice)) {
                cout << ">> 错误：请输入数字！" << endl;
                cin.clear();
                while (cin.get() != '\n');   // 清空缓冲区
                continue;                     // 跳回循环开头，重新输入
            }
            // 容错处理：数字范围 1~5
            if (choice < 1 || choice > 5) {
                cout << ">> 错误：指令编号须为 1~5！" << endl;
                continue;
            }

            // ---- 指令分支处理 (switch-case) ----
            switch (choice) {
                case 1:   // 全速前进：快速接近目标，但燃料消耗大
                    cout << ">> 引擎满功率运载！前进 100km。" << endl;
                    distance -= 100;
                    fuel -= 15;
                    break;
                case 2:   // 维修滑行：缓慢前进，恢复血量
                    cout << ">> 开启惯性滑行并自动维修。前进 30km。" << endl;
                    distance -= 30;
                    fuel -= 5;
                    hull += 20;           // 维修效果明显，策略核心
                    break;
                case 3:   // 扫描数据：积累分数，不推进距离
                    cout << ">> 正在采集黑洞边缘数据..." << endl;
                    score += 25;
                    fuel -= 8;
                    break;
                case 4:   // 自毁退出
                    cout << ">> 警告：自毁协议已启动..." << endl;
                    gameOver = true;
                    break;
                case 5:   // 安全退出
                    cout << ">> 您已请求安全退出。" << endl;
                    gameOver = true;
                    break;
            }

            // ---- 回合结束事件：伤害与随机判定 (if-else) ----
            if (!gameOver) {
                // 固定引力伤害：随回合缓慢递增
                int damage = 3 + turn * 1;   // 第一回合4点，第二回合5点……
                hull -= damage;
                cout << ">> 强引力导致船体受损: -" << damage << "%" << endl;

                // 15% 概率遭遇碎片撞击
                if (rand() % 100 < 15) {
                    cout << ">> [警报] 遭遇碎片撞击！船体受损 20%！" << endl;
                    hull -= 20;
                }
                // 12.5% 概率发现燃料补给
                if (rand() % 100 < 12) {
                    cout << ">> [幸运] 发现漂浮燃料箱！燃料恢复 15%！" << endl;
                    fuel += 15;
                }
            }

            // ---- 数值边界修正，防止溢出 ----
            if (hull > 100) hull = 100;
            if (fuel > 100) fuel = 100;
            if (distance < 0) distance = 0;

            turn++;   // 回合数递增
        }

        // -------- 游戏结束判定与结果输出 --------
        cout << "\n========================================" << endl;
        if (distance <= 0 && hull > 0 && fuel > 0) {
            cout << "   [ 任务成功 ] 你成功脱离了引力圈！" << endl;
            cout << "   最终科学评分: " << score << endl;
            if (score >= 50) cout << "   评价：星际航行的传奇英雄！" << endl;
            else cout << "   评价：普通生还者。" << endl;
        } else {
            cout << "   [ 任务失败 ] ";
            if (hull <= 0) cout << "飞船在引力下撕成碎片..." << endl;
            else if (fuel <= 0) cout << "能源耗尽，你成为了深空尘埃..." << endl;
            else cout << "你终止了任务。" << endl;
        }
        cout << "========================================" << endl;

        // -------- 询问是否重新开始 --------
        char response;
        cout << "\n是否重新开始游戏？(y/n): ";
        cin >> response;
        while (cin.get() != '\n');   // 清掉回车
        if (response != 'y' && response != 'Y') {
            playAgain = false;
            cout << "感谢游玩，再见！" << endl;
        }
    }

    return 0;
}
