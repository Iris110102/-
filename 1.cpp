#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>   // 偵測鍵盤按鍵 (_kbhit, _getch)
#include <windows.h> // 暫停時間 (Sleep) 與游標控制

using namespace std;

int main() {
    srand(time(0));

    // 隱藏閃爍游標，畫面看起來更順
    CONSOLE_CURSOR_INFO info = {100, FALSE};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

    char a[10][15] = {
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'},
        {'|','_','_','_','_','_','_','_','_','_','_','_','_','_','|'}
    };

    char b[4][2][3] = {
        { {'*','*','*'}, {' ','*',' '} },
        { {'*','*','*'}, {' ',' ','*'} },
        { {'*','*','*'}, {' ',' ',' '} },
        { {'*','*','*'}, {'*',' ','*'} },
    };

    int n = rand() % 4;
    int startRow = 0; // 從最上面第 0 列開始掉
    int startCol = 6; // 中間位置

    // 【機關 1】遊戲主迴圈：一直重複執行直到程式結束
    while (true) {
        
        // 【機關 2】偷看有沒有按鍵盤 (A左移、D右移、S加速)
        if (_kbhit()) {
            char key = _getch();
            if ((key == 'a' || key == 'A') && startCol > 1) {
                startCol--; // 沒撞到左牆(|)就往左移
            }
            if ((key == 'd' || key == 'D') && startCol < 11) {
                startCol++; // 沒撞到右牆(|)就往右移
            }
            if ((key == 's' || key == 'S') && startRow < 7) {
                startRow++; // 加速往下一格
            }
        }

        // 把方塊貼到地圖 a 上
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                if (b[n][i][j] == '*') {
                    a[startRow + i][startCol + j] = '*';
                }
            }
        }

        // 把游標拉回左上角重畫畫面
        COORD pos = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 15; j++) {
                cout << a[i][j];
            }
            cout << endl;
        }
        cout << "操作：按 A 左移 / D 右移 / S 加速\n";

        Sleep(400); // 暫停 0.4 秒 (決定掉落速度)

        // 檢查是不是到底部地板 '_' 上方了
        if (startRow < 7) {
            // 【機關 3】還沒到底：先把剛剛貼上去的 '*' 擦掉，準備往下一格移動
            for (int i = 0; i < 2; i++) {
                for (int j = 0; j < 3; j++) {
                    if (b[n][i][j] == '*') {
                        a[startRow + i][startCol + j] = ' ';
                    }
                }
            }
            startRow++; // 往下掉一格！
        } else {
            // 到底部了！不擦掉直接留在原地，並從最上面抽一塊新的
            n = rand() % 4;
            startRow = 0;
            startCol = 6;
        }
    }

    return 0;
}
