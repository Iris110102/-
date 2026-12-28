#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

using namespace std;

// Linux 版的即時偵測鍵盤函式 (取代 Windows 的 _kbhit 和 _getch)
int kbhit() {
    struct termios oldt, newt;
    int ch, oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int main() {
    srand(time(0));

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
    int startRow = 0;
    int startCol = 6;

    while (true) {
        if (kbhit()) {
            char key = getchar();
            if ((key == 'a' || key == 'A') && startCol > 1) startCol--;
            if ((key == 'd' || key == 'D') && startCol < 11) startCol++;
            if ((key == 's' || key == 'S') && startRow < 7) startRow++;
        }

        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 3; j++)
                if (b[n][i][j] == '*') a[startRow + i][startCol + j] = '*';

        // ANSI 控制碼：清除螢幕並將游標移回左上角
        cout << "\033[H\033[J";
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 15; j++) cout << a[i][j];
            cout << endl;
        }
        cout << "操作：A 左移 / D 右移 / S 加速\n";

        usleep(400000); // 400,000 微秒 = 0.4 秒

        if (startRow < 7) {
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 3; j++)
                    if (b[n][i][j] == '*') a[startRow + i][startCol + j] = ' ';
            startRow++;
        } else {
            n = rand() % 4;
            startRow = 0;
            startCol = 6;
        }
    }
    return 0;
}

