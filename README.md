#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>
#include <locale.h>

void ochistit_bufer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void rasstanovka(char pole[10][10]) {
    int korabli[10] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
    for (int k = 0; k < 10; k++) {
        while (1) {
            int dlina = korabli[k];
            int st = rand() % 2;
            int r1 = rand() % 10;
            int c1 = rand() % 10;
            int ok = 1;

            for (int i = 0; i < dlina; i++) {
                int rr = (st == 0) ? r1 : r1 + i;
                int cc = (st == 0) ? c1 + i : c1;
                if (rr < 0 || rr > 9 || cc < 0 || cc > 9) {
                    ok = 0;
                    break;
                }
                for (int dr = -1; dr <= 1; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        int nr = rr + dr, nc = cc + dc;
                        if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9) {
                            if (pole[nr][nc] == '#') ok = 0;
                        }
                    }
                }
            }

            if (ok == 1) {
                for (int i = 0; i < dlina; i++) {
                    int rr = (st == 0) ? r1 : r1 + i;
                    int cc = (st == 0) ? c1 + i : c1;
                    pole[rr][cc] = '#';
                }
                break;
            }
        }
    }
}

int proverka_ubit(char pole[10][10], int r, int c) {
    int dr[4] = { -1, 1, 0, 0 };
    int dc[4] = { 0, 0, -1, 1 };

    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d];
        int nc = c + dc[d];
        while (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9) {
            if (pole[nr][nc] == '#') return 0;
            if (pole[nr][nc] != 'X') break;
            nr += dr[d];
            nc += dc[d];
        }
    }
    return 1;
}

void obvesti_ubitiy(char real_pole[10][10], char vid_pole[10][10], int r, int c) {
    int min_r = r, max_r = r, min_c = c, max_c = c;
    while (min_r > 0 && real_pole[min_r - 1][c] == 'X') min_r--;
    while (max_r < 9 && real_pole[max_r + 1][c] == 'X') max_r++;
    while (min_c > 0 && real_pole[r][min_c - 1] == 'X') min_c--;
    while (max_c < 9 && real_pole[r][max_c + 1] == 'X') max_c++;

    for (int i = min_r - 1; i <= max_r + 1; i++) {
        for (int j = min_c - 1; j <= max_c + 1; j++) {
            if (i >= 0 && i <= 9 && j >= 0 && j <= 9) {
                if (vid_pole[i][j] == '.') {
                    vid_pole[i][j] = '*';
                }
            }
        }
    }
}

int est_zhivye_korabli(char pole[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (pole[i][j] == '#') return 1;
        }
    }
    return 0;
}

void pechat_poley(char pole[10][10], char vragvid[10][10], const char bukvy_B[10]) {
    system("cls");
    printf("\n         МОЕ ПОЛЕ                      ПОЛЕ ВРАГА\n");
    printf("     ");
    for (int j = 0; j < 10; j++) printf("%c ", bukvy_B[j]);
    printf("          ");
    for (int j = 0; j < 10; j++) printf("%c ", bukvy_B[j]);
    printf("\n");
    printf("   ----------------------      ----------------------\n");

    for (int i = 0; i < 10; i++) {
        printf("%2d | ", i + 1);
        for (int j = 0; j < 10; j++) printf("%c ", pole[i][j]);
        printf("|   %2d | ", i + 1);
        for (int j = 0; j < 10; j++) printf("%c ", vragvid[i][j]);
        printf("|\n");
    }
    printf("   ----------------------      ----------------------\n");
}

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned int)time(0));

    char pole[10][10];
    char vrag[10][10];
    char vragvid[10][10];
    const char bukvy_B[10] = { 'А', 'Б', 'В', 'Г', 'Д', 'Е', 'Ж', 'З', 'И', 'К' };
    const char bukvy_m[10] = { 'а', 'б', 'в', 'г', 'д', 'е', 'ж', 'з', 'и', 'к' };

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            pole[i][j] = '.';
            vrag[i][j] = '.';
            vragvid[i][j] = '.';
        }
    }

    rasstanovka(pole);
    rasstanovka(vrag);

    int rezhim = 0;
    while (rezhim != 1 && rezhim != 2) {
        printf("Выберите режим игры:\n");
        printf("1 - Ручной режим (вы сами отмечаете все ходы на обоих полях)\n");
        printf("2 - Автоматический (игра против компьютера)\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &rezhim) != 1 || (rezhim != 1 && rezhim != 2)) {
            printf("Ошибка! Введите 1 или 2.\n\n");
        }
        ochistit_bufer();
    }

    int pobeda = 0;
    while (1) {
        pechat_poley(pole, vragvid, bukvy_B);

        int cel = 2;
        if (rezhim == 1) {
            printf("\nКакое поле отметить? (1 - Мое поле, 2 - Поле врага): ");
            if (scanf("%d", &cel) != 1 || (cel != 1 && cel != 2)) {
                printf("Введите 1 или 2!\n");
                ochistit_bufer();
                Sleep(1000);
                continue;
            }
            ochistit_bufer();
        }

        char sim;
        int num;
        printf("\nВведите клетку (например, а1): ");
        if (scanf(" %c%d", &sim, &num) != 2) {
            printf("Непонятный ввод! Формат: буква и число (например, б5).\n");
            ochistit_bufer();
            Sleep(1200);
            continue;
        }
        ochistit_bufer();

        int b = -1;
        for (int j = 0; j < 10; j++) {
            if (sim == bukvy_B[j] || sim == bukvy_m[j]) {
                b = j;
                break;
            }
        }
        int a = (num >= 1 && num <= 10) ? num - 1 : -1;

        if (b < 0 || a < 0) {
            printf("Нет такой клетки! Буква от А до К (без Ё и Й), цифра от 1 до 10.\n");
            Sleep(1500);
            continue;
        }

        if (rezhim == 1) {
            if (cel == 1) {
                if (pole[a][b] == 'X' || pole[a][b] == '*') {
                    printf("Эта клетка на вашем поле уже отмечена!\n");
                    Sleep(1000);
                    continue;
                }
                if (pole[a][b] == '#') {
                    pole[a][b] = 'X';
                    if (proverka_ubit(pole, a, b)) {
                        printf("ПОТОПЛЕН ВАШ КОРАБЛЬ!\n");
                        obvesti_ubitiy(pole, pole, a, b);
                    } else {
                        printf("ПОПАДАНИЕ ПО ВАШЕМУ КОРАБЛЮ!\n");
                    }
                } else {
                    printf("Отмечено на вашем поле: МИМО.\n");
                    pole[a][b] = '*';
                }
                Sleep(1000);
            } else {
                if (vragvid[a][b] == 'X' || vragvid[a][b] == '*') {
                    printf("Сюда уже стреляли!\n");
                    Sleep(1000);
                    continue;
                }
                char otvet[10];
                while (1) {
                    printf("Вы попали? (да / нет): ");
                    scanf("%9s", otvet);
                    ochistit_bufer();
                    if (strcmp(otvet, "да") == 0 || strcmp(otvet, "Да") == 0 || strcmp(otvet, "ДА") == 0) {
                        vragvid[a][b] = 'X';
                        char ubit[10];
                        printf("Корабль потоплен? (да / нет): ");
                        scanf("%9s", ubit);
                        ochistit_bufer();
                        if (strcmp(ubit, "да") == 0 || strcmp(ubit, "Да") == 0 || strcmp(ubit, "ДА") == 0) {
                            printf("Отмечено: ПОТОПЛЕН!\n");
                            obvesti_ubitiy(vragvid, vragvid, a, b);
                        } else {
                            printf("Отмечено: РАНЕН!\n");
                        }
                        break;
                    } else if (strcmp(otvet, "нет") == 0 || strcmp(otvet, "Нет") == 0 || strcmp(otvet, "НЕТ") == 0) {
                        printf("Отмечено на поле врага: МИМО.\n");
                        vragvid[a][b] = '*';
                        break;
                    } else {
                        printf("Ошибка! Введите именно 'да' или 'нет'.\n");
                    }
                }
                Sleep(800);
            }

            int podbito = 0;
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    if (vragvid[i][j] == 'X') podbito++;
                }
            }
            if (podbito >= 20) {
                pobeda = 1;
                break;
            }
            if (!est_zhivye_korabli(pole)) {
                pobeda = 2;
                break;
            }
        } else {
            if (vragvid[a][b] == 'X' || vragvid[a][b] == '*') {
                printf("Сюда уже стреляли!\n");
                Sleep(1000);
                continue;
            }

            if (vrag[a][b] == '#') {
                vrag[a][b] = 'X';
                vragvid[a][b] = 'X';
                if (proverka_ubit(vrag, a, b)) {
                    printf("ВЫ ПОТОПИЛИ КОРАБЛЬ ВРАГА! Стреляйте еще раз.\n");
                    obvesti_ubitiy(vrag, vragvid, a, b);
                } else {
                    printf("ПОПАДАНИЕ! Стреляйте еще раз.\n");
                }
                Sleep(1000);

                if (!est_zhivye_korabli(vrag)) {
                    pobeda = 1;
                    break;
                }
                continue;
            } else {
                printf("МИМО! Ход переходит компьютеру.\n");
                vragvid[a][b] = '*';
                Sleep(1000);
            }

            while (1) {
                int kr = rand() % 10;
                int kc = rand() % 10;
                if (pole[kr][kc] == 'X' || pole[kr][kc] == '*') continue;

                pechat_poley(pole, vragvid, bukvy_B);
