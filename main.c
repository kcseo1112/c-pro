#include <windows.h>
#include <stdio.h>
#include <string.h>

#define BOX_WIDTH 60
#define BOX_HEIGHT 18

typedef struct {
    char id[32];
    char password[32];
    char name[32];
    int registered;
} User;

static INPUT_RECORD rec;
static DWORD dwNOER;
static HANDLE CIN;
static DWORD mode;

void hideCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void showCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void drawBox(int x1, int y1, int x2, int y2) {
    gotoxy(x1, y1);
    printf("┏");
    for (int i = x1 + 1; i < x2; i++) {
        printf("━");
    }
    printf("┓");

    for (int i = y1 + 1; i < y2; i++) {
        gotoxy(x1, i);
        printf("┃");
        gotoxy(x2, i);
        printf("┃");
    }

    gotoxy(x1, y2);
    printf("┗");
    for (int i = x1 + 1; i < x2; i++) {
        printf("━");
    }
    printf("┛");
}

COORD getConsoleCenter(int boxWidth, int boxHeight) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int consoleWidth, consoleHeight;

    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    COORD center;
    center.X = (SHORT)((consoleWidth - boxWidth) / 2);
    center.Y = (SHORT)((consoleHeight - boxHeight) / 2);
    return center;
}

void setupMouseInput() {
    CIN = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(CIN, &mode);
    SetConsoleMode(CIN, mode | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS |
                            ENABLE_PROCESSED_INPUT | ENABLE_LINE_INPUT |
                            ENABLE_ECHO_INPUT);
}

int isWithinBox(int x, int y, int x1, int y1, int x2, int y2) {
    return (x >= x1 && x <= x2 && y >= y1 && y <= y2);
}

void click(int* xx, int* yy, int* lr) {
    while (1) {
        ReadConsoleInput(GetStdHandle(STD_INPUT_HANDLE), &rec, 1, &dwNOER);
        if (rec.EventType == MOUSE_EVENT) {
            if (rec.Event.MouseEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) {
                *xx = rec.Event.MouseEvent.dwMousePosition.X;
                *yy = rec.Event.MouseEvent.dwMousePosition.Y;
                *lr = 1;
                break;
            }
        }
    }
}

void trimNewline(char* text) {
    size_t len = strlen(text);
    if (len == 0) {
        return;
    }
    if (text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
    len = strlen(text);
    if (len > 0 && text[len - 1] == '\r') {
        text[len - 1] = '\0';
    }
}

void readLineAt(int x, int y, char* buffer, size_t size) {
    gotoxy(x, y);
    showCursor();
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
    }
    trimNewline(buffer);
    hideCursor();
}

void drawWelcomeScreen() {
    system("cls");
    setupMouseInput();

    COORD center = getConsoleCenter(BOX_WIDTH, BOX_HEIGHT);
    int left = center.X;
    int top = center.Y;

    drawBox(left, top, left + BOX_WIDTH, top + BOX_HEIGHT);
    gotoxy(left + 22, top + 2);
    printf("[환영합니다]");

    drawBox(left + 6, top + 6, left + 26, top + 10);
    gotoxy(left + 12, top + 8);
    printf("로그인");

    drawBox(left + 34, top + 6, left + 54, top + 10);
    gotoxy(left + 39, top + 8);
    printf("회원가입");

    gotoxy(left + 14, top + 14);
    printf("클릭해서 선택하세요.");

    hideCursor();
}

void drawSignupScreen() {
    system("cls");
    setupMouseInput();

    COORD center = getConsoleCenter(BOX_WIDTH, BOX_HEIGHT);
    int left = center.X;
    int top = center.Y;

    drawBox(left, top, left + BOX_WIDTH, top + BOX_HEIGHT);
    gotoxy(left + 24, top + 2);
    printf("회원가입");

    gotoxy(left + 6, top + 6);
    printf("아이디:");
    gotoxy(left + 6, top + 9);
    printf("비밀번호:");
    gotoxy(left + 6, top + 12);
    printf("이름:");

    drawBox(left + 18, top + 5, left + 52, top + 7);
    drawBox(left + 18, top + 8, left + 52, top + 10);
    drawBox(left + 18, top + 11, left + 52, top + 13);

    hideCursor();
}

void drawLoginScreen() {
    system("cls");
    setupMouseInput();

    COORD center = getConsoleCenter(BOX_WIDTH, BOX_HEIGHT);
    int left = center.X;
    int top = center.Y;

    drawBox(left, top, left + BOX_WIDTH, top + BOX_HEIGHT);
    gotoxy(left + 24, top + 2);
    printf("로그인");

    gotoxy(left + 6, top + 7);
    printf("아이디:");
    gotoxy(left + 6, top + 10);
    printf("비밀번호:");

    drawBox(left + 18, top + 6, left + 52, top + 8);
    drawBox(left + 18, top + 9, left + 52, top + 11);

    hideCursor();
}

void drawMainScreen(const User* user) {
    system("cls");
    COORD center = getConsoleCenter(BOX_WIDTH, BOX_HEIGHT);
    int left = center.X;
    int top = center.Y;

    drawBox(left, top, left + BOX_WIDTH, top + BOX_HEIGHT);
    gotoxy(left + 24, top + 6);
    printf("메인화면");

    gotoxy(left + 12, top + 10);
    printf("%s님 환영합니다!", user->name);

    hideCursor();
}

void showMessage(const char* message) {
    COORD center = getConsoleCenter(BOX_WIDTH, BOX_HEIGHT);
    gotoxy(center.X + 6, center.Y + BOX_HEIGHT - 3);
    printf("%-48s", message);
}

void handleSignup(User* user) {
    drawSignupScreen();

    char id[32];
    char password[32];
    char name[32];

    readLineAt(getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).X + 20,
               getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).Y + 6, id, sizeof(id));
    readLineAt(getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).X + 20,
               getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).Y + 9, password, sizeof(password));
    readLineAt(getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).X + 20,
               getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).Y + 12, name, sizeof(name));

    if (strlen(id) == 0 || strlen(password) == 0 || strlen(name) == 0) {
        showMessage("모든 항목을 입력하세요.");
        Sleep(1200);
        return;
    }

    strcpy_s(user->id, sizeof(user->id), id);
    strcpy_s(user->password, sizeof(user->password), password);
    strcpy_s(user->name, sizeof(user->name), name);
    user->registered = 1;

    showMessage("회원가입 완료! 로그인 화면으로 이동합니다.");
    Sleep(1200);
}

int handleLogin(User* user) {
    drawLoginScreen();

    char id[32];
    char password[32];

    readLineAt(getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).X + 20,
               getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).Y + 7, id, sizeof(id));
    readLineAt(getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).X + 20,
               getConsoleCenter(BOX_WIDTH, BOX_HEIGHT).Y + 10, password, sizeof(password));

    if (!user->registered) {
        showMessage("회원가입 후 로그인하세요.");
        Sleep(1200);
        return 0;
    }

    if (strcmp(id, user->id) == 0 && strcmp(password, user->password) == 0) {
        showMessage("로그인 성공! 메인화면으로 이동합니다.");
        Sleep(1200);
        return 1;
    }

    showMessage("아이디 또는 비밀번호가 일치하지 않습니다.");
    Sleep(1200);
    return 0;
}

void runApp() {
    User user = {0};
    int isRunning = 1;

    while (isRunning) {
        drawWelcomeScreen();

        int xx = 0;
        int yy = 0;
        int lr = 0;

        click(&xx, &yy, &lr);

        COORD center = getConsoleCenter(BOX_WIDTH, BOX_HEIGHT);
        int left = center.X;
        int top = center.Y;

        if (lr == 1 && isWithinBox(xx, yy, left + 6, top + 6, left + 26, top + 10)) {
            if (handleLogin(&user)) {
                drawMainScreen(&user);
                Sleep(2000);
                isRunning = 0;
            }
        } else if (lr == 1 && isWithinBox(xx, yy, left + 34, top + 6, left + 54, top + 10)) {
            handleSignup(&user);
        }
    }
}

int main(void) {
    runApp();
    return 0;
}
