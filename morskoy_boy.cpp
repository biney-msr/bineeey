#define _CRT_SECURE_NO_WARNINGS        // отключаем предупреждения MSVC про "опасные" функции scanf/printf
#include <stdio.h>                      // ввод-вывод: printf, scanf
#include <stdlib.h>                     // rand, srand, system
#include <time.h>                       // time — для srand
#include <string.h>                     // strcmp — сравнение строк
#include <windows.h>                    // Sleep, SetConsoleCP, system("cls")

char pole[10][10];                      // мое поле: '.' пусто, '#' корабль, 'X' подбит, '*' мимо
char vrag[10][10];                      // реальное поле врага (его корабли — для логики программы)
char vragvid[10][10];                   // то, что ВИДИМ у врага: '.', 'X' (попал), '*' (промах)

const char bukvy_B[10] = { 'А', 'Б', 'В', 'Г', 'Д', 'Е', 'Ж', 'З', 'И', 'К' }; // буквы столбцов (большие)

int potoplenoUmenya = 0;  // сколько моих кораблей убил враг
int potoplenoUvraga = 0;  // сколько кораблей врага убил я

// Отрисовка обоих полей рядом
void pokazPoley()
{
    int i, j;

    printf("\n      МОЕ ПОЛЕ                    ПОЛЕ ВРАГА\n"); // заголовок

    printf("     |");
    for (j = 0; j < 10; j++) printf("%c ", bukvy_B[j]);          // буквы над моим полем
    printf("|      |");
    for (j = 0; j < 10; j++) printf("%c ", bukvy_B[j]);          // буквы над полем врага
    printf("|\n");

    printf("      --------------------        --------------------\n"); // разделитель-линейка

    for (i = 0; i < 10; i++)                                     // построчно выводим 10 рядов
    {
        printf("  %2d |", i + 1);                                // номер строки (1..10) моего поля
        for (j = 0; j < 10; j++) printf("%c ", pole[i][j]);      // клетки моего поля
        printf("|   %2d |", i + 1);                              // номер строки поля врага
        for (j = 0; j < 10; j++) printf("%c ", vragvid[i][j]);   // клетки, какими мы их видим
        printf("|\n");
    }

    printf("      --------------------        --------------------\n"); // нижняя линейка
}

// Проверка: убит ли корабль на поле f после попадания в клетку (r, c)
// Возвращает 1 — убил (целых частей не осталось), 0 — ранил (есть ещё целые)
int proverkaPotopleniya(char f[10][10], int r, int c)
{
    int d;
    int dirs[4][2] = { {-1,0},{1,0},{0,-1},{0,1} };              // 4 направления: вверх, вниз, влево, вправо

    for (d = 0; d < 4; d++)                                      // идем из клетки попадания по всем 4 сторонам
    {
        int rr = r, cc = c;
        while (1)                                                // шагаем в одном направлении, пока возможно
        {
            int nr = rr + dirs[d][0];                            // следующая клетка в этом направлении
            int nc = cc + dirs[d][1];
            if (nr < 0 || nr > 9 || nc < 0 || nc > 9) break;      // вышли за границу поля — стоп
            if (f[nr][nc] == 'X') { rr = nr; cc = nc; continue; } // подбитая клетка — продолжаем вдоль корабля
            if (f[nr][nc] == '#') return 0;                       // рядом есть ЦЕЛАЯ часть — только ранил
            break;                                                // пусто или '*' — в эту сторону корабль кончился
        }
    }
    return 1;                                                     // целых частей нет нигде — корабль убит
}

// После убийства корабля обводит все его клетки и соседние пустые ореолом '*'
// f — поле, на котором ставим ореол (pole или vragvid)
void otmetitVokrugPotoplennogo(char f[10][10], int r, int c)
{
    int posetil[10][10] = { 0 };                                  // какие клетки корабля уже обходили
    int kr[100], kc[100];                                         // очередь: строки и столбцы клеток корабля
    int kolvo = 0, golova = 0;                                    // размер очереди и текущая голова
    int d, i;
    int dirs[4][2] = { {-1,0},{1,0},{0,-1},{0,1} };               // соседи по 4 сторонам (для поиска корабля)
    int dirs8[8][2] = { {-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1} }; // все 8 соседей (для ореола)

    kr[kolvo] = r; kc[kolvo] = c; kolvo++;                        // кладём в очередь клетку попадания
    posetil[r][c] = 1;

    // Обходом в ширину собираем ВСЕ клетки убитого корабля (связные 'X')
    while (golova < kolvo)  // (в коде: while (golova < kolvo))
    {
        int rr = kr[golova], cc = kc[golova];                     // берем клетку из очереди
        golova++;
        for (d = 0; d < 4; d++)
        {
            int nr = rr + dirs[d][0], nc = cc + dirs[d][1];
            if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9 &&       // внутри поля,
                f[nr][nc] == 'X' && posetil[nr][nc] == 0)         // это подбитая клетка и ее еще не видели
            {
                posetil[nr][nc] = 1;
                kr[kolvo] = nr; kc[kolvo] = nc; kolvo++;          // добавляем в очередь
            }
        }
    }

    // Вокруг каждой клетки корабля помечаем пустые соседей звёздочкой '*'
    for (i = 0; i < kolvo; i++)
    {
        for (d = 0; d < 8; d++)
        {
            int nr = kr[i] + dirs8[d][0], nc = kc[i] + dirs8[d][1];
            if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9 && f[nr][nc] == '.') // только пустые клетки
                f[nr][nc] = '*';
        }
    }
}

int main()
{
    SetConsoleCP(1251);                                           // кодировка ввода — Windows-1251 (кириллица)
    SetConsoleOutputCP(1251);                                     // кодировка вывода — Windows-1251
    srand((unsigned int)time(0));                                 // зерно генератора случайных чисел

    const char bukvy_m[10] = { 'а', 'б', 'в', 'г', 'д', 'е', 'ж', 'з', 'и', 'к' }; // те же буквы строчными (для ввода)

    int korabli[10] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };           // длины кораблей: 1×4, 2×3, 3×2, 4×1
    int i, j, k;

    for (i = 0; i < 10; i++)                                      // очищаем все три поля
    {
        for (j = 0; j < 10; j++)
        {
            pole[i][j] = '.';
            vrag[i][j] = '.';
            vragvid[i][j] = '.';
        }
    }

    // ===== Расстановка ваших кораблей (случайно) =====
    for (k = 0; k < 10; k++)                                      // ставим по одному все 10 кораблей
    {
        while (1)                                                 // пробуем, пока не найдём свободное место
        {
            int dlina = korabli[k];                               // длина текущего корабля
            int st = rand() % 2;                                  // ориентация: 0 — горизонтально, 1 — вертикально
            int r1 = rand() % 10;                                 // случайная начальная строка
            int c1 = rand() % 10;                                 // случайная начальная столбец
            int ok = 1;                                           // флаг: можно ли ставить

            for (i = 0; i < dlina; i++)                           // проверяем каждую клетку корабля
            {
                int rr = (st == 0) ? r1 : r1 + i;                 // строка i-й клетки (зависит от ориентации)
                int cc = (st == 0) ? c1 + i : c1;                 // столбец i-й клетки

                if (rr < 0 || rr > 9 || cc < 0 || cc > 9) { ok = 0; break; } // вылезли за поле — не годится

                for (int dr = -1; dr <= 1; dr++)                  // смотрим окрестность 3×3 вокруг клетки
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        int nr = rr + dr, nc = cc + dc;
                        if (nr >= 0 && nr <= 9 && nc >= 0 && nc <= 9) // внутри поля
                        {
                            if (pole[nr][nc] == '#') ok = 0;      // рядом уже стоит корабль — нельзя
                        }
                    }
                }
            }

            if (ok == 1)                                          // место найдено — ставим корабль
            {
                for (i = 0; i < dlina; i++)
                {
                    int rr = (st == 0) ? r1 : r1 + i;
                    int cc = (st == 0) ? c1 + i : c1;
                    pole[rr][cc] = '#';
                }
                break;                                            // переходим к следующему кораблю
            }
        }
    }

    // ===== Расстановка кораблей врага (та же логика, поле vrag) =====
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
                            if (vrag[nr][nc] == '#') ok = 0;      // проверяем уже поле врага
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

    int perviyHod = 1;                                            // кто начинает игру
    printf("Кто ходит первым?\n");
    printf("1 - Я хожу первым\n");
    printf("2 - Соперник ходит первым\n");
    printf("Ваш выбор: ");
    scanf("%d", &perviyHod);

    while (perviyHod != 1 && perviyHod != 2)                      // защита от неверного выбора
    {
        printf("Ошибка! Введите 1 или 2: ");
        scanf("%d", &perviyHod);
    }

    int hodIgroka = (perviyHod == 1) ? 1 : 0;                     // 1 — сейчас ход игрока, 0 — врага
    int pobedaIgroka = 0;                                         // победил ли игрок
    int pobedaVraga = 0;                                          // победил ли враг

    // ===== Главный игровой цикл =====
    while (1)
    {
        // ----- Ход игрока -----
        if (hodIgroka == 1)
        {
            int moyHod = 1;                                       // игрок стреляет, пока не промахнётся

            while (moyHod == 1)
            {
                system("cls");                                    // очистить экран
                pokazPoley();                                     // показать оба поля

                char sim;
                int num;
                printf("\nВведите клетку (например, а1): ");
                if (scanf(" %c%d", &sim, &num) != 2)              // читаем букву и число
                {
                    printf("Непонятный ввод!\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {} // очистить буфер ввода
                    Sleep(1000);                                  // пауза, чтобы увидеть сообщение
                    continue;                                     // просим ввод заново
                }

                int b = -1;                                       // номер столбца по букве
                for (j = 0; j < 10; j++)
                {
                    if (sim == bukvy_B[j] || sim == bukvy_m[j])   // большая или маленькая буква
                    {
                        b = j;
                        break;
                    }
                }

                int a = -1;                                       // номер строки по числу
                if (num >= 1 && num <= 10) a = num - 1;

                if (b < 0 || a < 0)                               // клетка вне поля
                {
                    printf("Нет такой клетки! Буква от А до К (без Ё и Й), цифра от 1 до 10.\n");
                    Sleep(1500);
                    continue;
                }

                if (vragvid[a][b] == 'X' || vragvid[a][b] == '*') // сюда уже стреляли
                {
                    printf("Сюда уже стреляли!\n");
                    Sleep(1000);
                    continue;
                }

                char otvet[10];
                while (1)                                         // спрашиваем результат выстрела
                {
                    printf("Вы попали? (да / нет): ");
                    scanf("%9s", otvet);                          // читаем слово (макс. 9 символов + '\0')

                    if (strcmp(otvet, "да") == 0 || strcmp(otvet, "Да") == 0 || strcmp(otvet, "ДА") == 0)
                    {                                             // игрок попал
                        vragvid[a][b] = 'X';                      // отмечаем попадание на поле врага

                        // Спрашиваем: убил или ранил
                        char ubil[10];
                        while (1)
                        {
                            printf("Убил или ранил? (у / р): ");
                            scanf("%9s", ubil);

                            if (ubil[0] == 'у' || ubil[0] == 'У' || strcmp(ubil, "убил") == 0 ||
                                strcmp(ubil, "Убил") == 0 || strcmp(ubil, "УБИЛ") == 0)
                            {                                     // корабль уничтожен
                                printf("Отмечено: ПОПАЛ + УБИЛ корабль!\n");
                                potoplenoUvraga++;                // счетчик убитых кораблей врага
                                otmetitVokrugPotoplennogo(vragvid, a, b); // обводим его ореолом

                                if (potoplenoUvraga >= 10) { pobedaIgroka = 1; moyHod = 0; } // все 10 — победа
                                break;
                            }
                            else if (ubil[0] == 'р' || ubil[0] == 'Р' || strcmp(ubil, "ранил") == 0 ||
                                strcmp(ubil, "Ранил") == 0 || strcmp(ubil, "РАНИЛ") == 0)
                            {                                     // корабль ранен, но жив
                                printf("Отмечено: ПОПАЛ + РАНИЛ (корабль ещё жив).\n");
                                break;
                            }
                            else
                            {
                                printf("Ошибка! Введите 'у' (убил) или 'р' (ранил).\n"); // повтор вопроса
                            }
                        }

                        if (pobedaIgroka != 1)
                        {
                            printf("По правилам вы стреляете ещё раз.\n"); // при попадании ход не переходит

                            int podbito = 0;                      // запасная проверка победы:
                            for (i = 0; i < 10; i++)              // если подбито 20 клеток —
                            {                                     // 1×4 + 2×3 + 3×2 + 4×1 = 20
                                for (j = 0; j < 10; j++)
                                {
                                    if (vragvid[i][j] == 'X') podbito++;
                                }
                            }
                            if (podbito >= 20) { pobedaIgroka = 1; moyHod = 0; } // все клетки врага подбиты
                        }

                        Sleep(1500);                              // пауза, чтобы прочитать сообщения
                        break;                                    // игрок стреляет снова
                    }
                    else if (strcmp(otvet, "нет") == 0 || strcmp(otvet, "Нет") == 0 || strcmp(otvet, "НЕТ") == 0)
                    {                                             // промах
                        printf("Отмечено: МИМО.\n");
                        vragvid[a][b] = '*';                      // помечаем клетку как промах
                        moyHod = 0;                               // ход переходит врагу
                        Sleep(1500);
                        break;
                    }
                    else {
                        printf("Ошибка! Введите именно 'да' или 'нет'.\n"); // неверный ответ — спрашиваем снова
                    }
                }
            }

            if (pobedaIgroka == 1) break;                         // игрок победил — выходим из игры
        }

        // ----- Ход врага -----
        printf("\nХод врага...\n");
        Sleep(800);                                               // небольшая задержка для атмосферы

        int vragPopal = 1;                                        // враг стреляет, пока попадает

        while (vragPopal)
        {
            system("cls");
            pokazPoley();

            char sim;
            int num;
            printf("\nВведите клетку, куда выстрелил враг (например, а1): "); // враг здесь — реальный человек
            if (scanf(" %c%d", &sim, &num) != 2)
            {
                printf("Непонятный ввод!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}  // очистка буфера ввода
                continue;
            }

            int bb = -1;                                          // столбец по букве
            for (j = 0; j < 10; j++)
            {
                if (sim == bukvy_B[j] || sim == bukvy_m[j])
                {
                    bb = j;
                    break;
                }
            }

            int aa = -1;                                          // строка по числу
            if (num >= 1 && num <= 10) aa = num - 1;

            if (bb < 0 || aa < 0)
            {
                printf("Нет такой клетки! Буква от А до К, цифра от 1 до 10.\n");
                Sleep(1000);
                continue;
            }

            if (pole[aa][bb] == 'X' || pole[aa][bb] == '*')       // сюда враг уже стрелял
            {
                printf("Враг туда уже стрелял!\n");
                Sleep(1000);
                continue;
            }

            if (pole[aa][bb] == '#')                              // на этом месте стоит наш корабль
            {
                pole[aa][bb] = 'X';                               // помечаем подбитую клетку
                printf("Враг ПОПАЛ по вам (%c%d)!\n", bukvy_B[bb], aa + 1);

                if (proverkaPotopleniya(pole, aa, bb) == 1)       // проверяем: убит корабль или ранен
                {
                    potoplenoUmenya++;                            // счётчик наших потерь
                    printf("Враг УБИЛ ваш корабль! (потоплено %d из 10)\n", potoplenoUmenya);
                    otmetitVokrugPotoplennogo(pole, aa, bb);      // обводим убитый корабль ореолом

                    if (potoplenoUmenya >= 10)                    // все наши корабли уничтожены
                    {
                        pobedaVraga = 1;
                        break;
                    }
                }
                else
                {
                    printf("Враг РАНИЛ ваш корабль — у него остались целые части.\n");
                }

                printf("По правилам враг стреляет ещё раз.\n");   // при попадании ход не переходит
                Sleep(1500);
            }
            else                                                  // на этом месте воды
            {
                printf("Враг промахнулся (%c%d).\n", bukvy_B[bb], aa + 1);
                pole[aa][bb] = '*';                               // помечаем промах
                vragPopal = 0;                                    // ход переходит игроку
                Sleep(1500);
            }
        }

        if (pobedaVraga == 1) break;                              // враг победил — выходим из игры

        hodIgroka = 1;                                            // снова ход игрока
    }

    // ===== Итоговый экран: показываем оба поля, затем результат =====
    system("cls");
    pokazPoley();

    if (pobedaIgroka == 1)
        printf("\n=== ПОБЕДА!!! Вы потопили все 10 кораблей противника! ===\n");
    else if (pobedaVraga == 1)
        printf("\n=== ПОБЕДА ВРАГА! Он потопил все ваши 10 кораблей (потоплено %d из 10). ===\n", potoplenoUmenya);

    system("pause");                                              // ждём нажатия клавиши перед закрытием
    return 0;
}
