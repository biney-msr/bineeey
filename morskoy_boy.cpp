#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>

char pole[10][10];
char vrag[10][10];
char vragvid[10][10];

const char bukvy_B[10] = { 'А', 'Б', 'В', 'Г', 'Д', 'Е', 'Ж', 'З', 'И', 'К' };

int potoplenoUmenya = 0;  // сколько ваших кораблей убил враг
int potoplenoUvraga = 0;  // сколько кораблей врага убили вы

void pokazPoley()
{
    int i, j;

    printf("\n      МОЕ ПОЛЕ                    ПОЛЕ ВРАГА\n");

    printf("     |");
    for (j = 0; j < 10; j++) printf("%c ", bukvy_B[j]);
    printf("|      |");
    for (j = 0; j < 10; j++) printf("%c ", bukvy_B[j]);
    printf("|\n");

    printf("      --------------------        --------------------\n");

    for (i = 0; i < 10; i++)
    {
        printf("  %2d |", i + 1);
        for (j = 0; j < 10; j++) printf("%c ", pole[i][j]);
        printf("|   %2d |", i + 1);
        for (j = 0; j < 10; j++) printf("%c ", vragvid[i][j]);
        printf("|\n");
    }

    printf("      --------------------        --------------------\n");
}

// Проверка: убит ли корабль на вашем поле после попадания в клетку (r, c)
// Возвращает 1 - убил, 0 - ранил (есть ещё целые части корабля)
int proverkaPotopleniya(char f[10][10], int r, int c)
{
    int d;
    int dirs[4][2] = { {-1,0},{1,0},{0,-1},{0,1} };

    for (d = 0; d < 4; d++)
    {
        int rr = r, cc = c;
        while (1)
        {
            int nr = rr + dirs[d][0];
            int nc = cc + dirs[d][1];
            if (nr < 0 || nr > 9 || nc < 0 || nc > 9) break;
            if (f[nr][nc] == 'X') { rr = nr; cc = nc; continue; } // идём вдоль подбитых клеток
            if (f[nr][nc] == '#') return 0; // рядом есть целая часть — только ранил
            break;
        }
    }
    return 1;
}

// После убийства корабля отмечает все пустые клетки вокруг него как '*'
// f - поле, на котором ставим ореол (pole или vragvid)
void otmetitVokrugPotoplennogo(char f[10][10], int r, int c)
{
    int posetil[10][10] = { 0 };
    int kr[100], kc[100];
    int kolvo = 0, golova = 0;
    int d, i;
    int dirs[4][2] = { {-1,0},{1,0},{0,-1},{0,1} };
    int dirs8[8][2] = { {-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1} };

    kr[kolvo] = r; kc[kolvo] = c; kolvo++;
    posetil[r][c] = 1;

    // Собираем все клетки убитого корабля
    while (golova < kolvo)
    {
        int rr = kr[golova], cc = kc[golova];
        golova++;
        for (d = 0; d < 4; d++)
        {
            int nr = rr + dirs[d][0], nc = cc + dirs[d][1];
            if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9 &&
                f[nr][nc] == 'X' && posetil[nr][nc] == 0)
            {
                posetil[nr][nc] = 1;
                kr[kolvo] = nr; kc[kolvo] = nc; kolvo++;
            }
        }
    }

    // Обводим их ореолом промахов
    for (i = 0; i < kolvo; i++)
    {
        for (d = 0; d < 8; d++)
        {
            int nr = kr[i] + dirs8[d][0], nc = kc[i] + dirs8[d][1];
            if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9 && f[nr][nc] == '.')
                f[nr][nc] = '*';
        }
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned int)time(0));

    const char bukvy_m[10] = { 'а', 'б', 'в', 'г', 'д', 'е', 'ж', 'з', 'и', 'к' };

    int korabli[10] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
    int i, j, k;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            pole[i][j] = '.';
            vrag[i][j] = '.';
            vragvid[i][j] = '.';
        }
    }

    // Расстановка ваших кораблей
    for (k = 0; k < 10; k++)
    {
        while (1)
        {
            int dlina = korabli[k];
            int st = rand() % 2;
            int r1 = rand() % 10;
            int c1 = rand() % 10;
            int ok = 1;

            for (i = 0; i < dlina; i++)
            {
                int rr = (st == 0) ? r1 : r1 + i;
                int cc = (st == 0) ? c1 + i : c1;

                if (rr < 0 || rr > 9 || cc < 0 || cc > 9) { ok = 0; break; }

                for (int dr = -1; dr <= 1; dr++)
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        int nr = rr + dr, nc = cc + dc;
                        if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9)
                        {
                            if (pole[nr][nc] == '#') ok = 0;
                        }
                    }
                }
            }

            if (ok == 1)
            {
                for (i = 0; i < dlina; i++)
                {
                    int rr = (st == 0) ? r1 : r1 + i;
                    int cc = (st == 0) ? c1 + i : c1;
                    pole[rr][cc] = '#';
                }
                break;
            }
        }
    }

    // Расстановка кораблей врага
    for (k = 0; k < 10; k++)
    {
        while (1)
        {
            int dlina = korabli[k];
            int st = rand() % 2;
            int r1 = rand() % 10;
            int c1 = rand() % 10;
            int ok = 1;

            for (i = 0; i < dlina; i++)
            {
                int rr = (st == 0) ? r1 : r1 + i;
                int cc = (st == 0) ? c1 + i : c1;

                if (rr < 0 || rr > 9 || cc < 0 || cc > 9) { ok = 0; break; }

                for (int dr = -1; dr <= 1; dr++)
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        int nr = rr + dr, nc = cc + dc;
                        if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9)
                        {
                            if (vrag[nr][nc] == '#') ok = 0;
                        }
                    }
                }
            }

            if (ok == 1)
            {
                for (i = 0; i < dlina; i++)
                {
                    int rr = (st == 0) ? r1 : r1 + i;
                    int cc = (st == 0) ? c1 + i : c1;
                    vrag[rr][cc] = '#';
                }
                break;
            }
        }
    }

    int perviyHod = 1;
    printf("Кто ходит первым?\n");
    printf("1 - Я хожу первым\n");
    printf("2 - Соперник ходит первым\n");
    printf("Ваш выбор: ");
    scanf("%d", &perviyHod);

    while (perviyHod != 1 && perviyHod != 2)
    {
        printf("Ошибка! Введите 1 или 2: ");
        scanf("%d", &perviyHod);
    }

    int hodIgroka = (perviyHod == 1) ? 1 : 0;
    int pobedaIgroka = 0;
    int pobedaVraga = 0;

    while (1)
    {
        if (hodIgroka == 1)
        {
            int moyHod = 1;

            while (moyHod == 1)
            {
                system("cls");
                pokazPoley();

                char sim;
                int num;
                printf("\nВведите клетку (например, а1): ");
                if (scanf(" %c%d", &sim, &num) != 2)
                {
                    printf("Непонятный ввод!\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    Sleep(1000);
                    continue;
                }

                int b = -1;
                for (j = 0; j < 10; j++)
                {
                    if (sim == bukvy_B[j] || sim == bukvy_m[j])
                    {
                        b = j;
                        break;
                    }
                }

                int a = -1;
                if (num >= 1 && num <= 10) a = num - 1;

                if (b < 0 || a < 0)
                {
                    printf("Нет такой клетки! Буква от А до К (без Ё и Й), цифра от 1 до 10.\n");
                    Sleep(1500);
                    continue;
                }

                if (vragvid[a][b] == 'X' || vragvid[a][b] == '*')
                {
                    printf("Сюда уже стреляли!\n");
                    Sleep(1000);
                    continue;
                }

                char otvet[10];
                while (1)
                {
                    printf("Вы попали? (да / нет): ");
                    scanf("%9s", otvet);

                    if (strcmp(otvet, "да") == 0 || strcmp(otvet, "Да") == 0 || strcmp(otvet, "ДА") == 0)
                    {
                        vragvid[a][b] = 'X';

                        // Спрашиваем: убил или ранил
                        char ubil[10];
                        while (1)
                        {
                            printf("Убил или ранил? (у / р): ");
                            scanf("%9s", ubil);

                            if (ubil[0] == 'у' || ubil[0] == 'У' || strcmp(ubil, "убил") == 0 ||
                                strcmp(ubil, "Убил") == 0 || strcmp(ubil, "УБИЛ") == 0)
                            {
                                printf("Отмечено: ПОПАЛ + УБИЛ корабль!\n");
                                potoplenoUvraga++;
                                otmetitVokrugPotoplennogo(vragvid, a, b);

                                if (potoplenoUvraga >= 10) { pobedaIgroka = 1; moyHod = 0; }
                                break;
                            }
                            else if (ubil[0] == 'р' || ubil[0] == 'Р' || strcmp(ubil, "ранил") == 0 ||
                                strcmp(ubil, "Ранил") == 0 || strcmp(ubil, "РАНИЛ") == 0)
                            {
                                printf("Отмечено: ПОПАЛ + РАНИЛ (корабль ещё жив).\n");
                                break;
                            }
                            else
                            {
                                printf("Ошибка! Введите 'у' (убил) или 'р' (ранил).\n");
                            }
                        }

                        if (pobedaIgroka != 1)
                        {
                            printf("По правилам вы стреляете ещё раз.\n");

                            int podbito = 0;
                            for (i = 0; i < 10; i++)
                            {
                                for (j = 0; j < 10; j++)
                                {
                                    if (vragvid[i][j] == 'X') podbito++;
                                }
                            }
                            if (podbito >= 20) { pobedaIgroka = 1; moyHod = 0; }
                        }

                        Sleep(1500);
                        break;
                    }
                    else if (strcmp(otvet, "нет") == 0 || strcmp(otvet, "Нет") == 0 || strcmp(otvet, "НЕТ") == 0)
                    {
                        printf("Отмечено: МИМО.\n");
                        vragvid[a][b] = '*';
                        moyHod = 0;
                        Sleep(1500);
                        break;
                    }
                    else {
                        printf("Ошибка! Введите именно 'да' или 'нет'.\n");
                    }
                }
            }

            if (pobedaIgroka == 1) break;
        }

        printf("\nХод врага...\n");
        Sleep(800);

        int vragPopal = 1;

        while (vragPopal)
        {
            system("cls");
            pokazPoley();

            char sim;
            int num;
            printf("\nВведите клетку, куда выстрелил враг (например, а1): ");
            if (scanf(" %c%d", &sim, &num) != 2)
            {
                printf("Непонятный ввод!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                continue;
            }

            int bb = -1;
            for (j = 0; j < 10; j++)
            {
                if (sim == bukvy_B[j] || sim == bukvy_m[j])
                {
                    bb = j;
                    break;
                }
            }

            int aa = -1;
            if (num >= 1 && num <= 10) aa = num - 1;

            if (bb < 0 || aa < 0)
            {
                printf("Нет такой клетки! Буква от А до К, цифра от 1 до 10.\n");
                Sleep(1000);
                continue;
            }

            if (pole[aa][bb] == 'X' || pole[aa][bb] == '*')
            {
                printf("Враг туда уже стрелял!\n");
                Sleep(1000);
                continue;
            }

            if (pole[aa][bb] == '#')
            {
                pole[aa][bb] = 'X';
                printf("Враг ПОПАЛ по вам (%c%d)!\n", bukvy_B[bb], aa + 1);

                if (proverkaPotopleniya(pole, aa, bb) == 1)
                {
                    potoplenoUmenya++;
                    printf("Враг УБИЛ ваш корабль! (потоплено %d из 10)\n", potoplenoUmenya);
                    otmetitVokrugPotoplennogo(pole, aa, bb);

                    if (potoplenoUmenya >= 10)
                    {
                        pobedaVraga = 1;
                        break;
                    }
                }
                else
                {
                    printf("Враг РАНИЛ ваш корабль — у него остались целые части.\n");
                }

                printf("По правилам враг стреляет ещё раз.\n");
                Sleep(1500);
            }
            else
            {
                printf("Враг промахнулся (%c%d).\n", bukvy_B[bb], aa + 1);
                pole[aa][bb] = '*';
                vragPopal = 0;
                Sleep(1500);
            }
        }

        if (pobedaVraga == 1) break;

        hodIgroka = 1;
    }

    // Итоговый экран: показываем оба поля, затем результат
    system("cls");
    pokazPoley();

    if (pobedaIgroka == 1)
        printf("\n=== ПОБЕДА!!! Вы потопили все 10 кораблей противника! ===\n");
    else if (pobedaVraga == 1)
        printf("\n=== ПОБЕДА ВРАГА! Он потопил все ваши 10 кораблей (потоплено %d из 10). ===\n", potoplenoUmenya);

    system("pause");
    return 0;
}