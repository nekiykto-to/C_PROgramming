// TODO: доделать меню
// TODO: поправить очистку вывода, чтобы была там, где надо
// TODO: сделать, чтобы при вооде символов вместо чисел не начинался "бесконечный цикл"

// TODO: сделать так, чтобы после просмотра рекордов/правил нужно было ещё нажать enter (wait_enter()),
//    чтобы потом вывод очистился и меню снова появилось
//     И да, при выводе правил или рекордов экран предварительно очистить
//     скорее всего, какую-то общую функцию ожидания ввода после "> " нужно сделать

// TODO: Доделать так, чтобы соответствовало всем критериям из лабораторной
// TODO: мб разбить большие функции на мелкие
// TODO: исправить баг - из-за clear_output() пункты меню 3 и 4 съедаются


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
//#include <ncurses.h>
// sudo apt update
// sudo apt install libncurses-dev
// gcc mines_malloc.c -o mines_malloc -lncurses && ./mines_malloc


#define MIN_FIELD_SIZE 2
#define MAX_FIELD_SIZE 100

// Управление:
#define QUIT_SYGNAL 'q'

#define UP_SYGNAL 'w'
#define DOWN_SYGNAL 's'
#define LEFT_SYGNAL 'a'
#define RIGHT_SYGNAL 'd'

#define QUESTION_SYGNAL '/'
#define OPEN_SYGNAL 'o'
#define FLAG_SYGNAL 'f'

// ERRORS:
#define CALLOC_ERROR_TEXT ":( Упс! Что-то пошло не так с выделением памяти... (Перезапустите игру)\n"
#define BAD_MINES_COUNT_TEXT "Что-то не так!"
#define BAD_SIZE_TEXT "НЕТ!"
#define NOT_NUMBER_ERROR_TEXT "Это немного не число..."

// TEXT:
#define GREETING_TEXT "  Добро пожаловать в игру <Сапёр>!"
#define GOODBYE_TEXT "Спасибо за игру! Возвращайся)\n"
#define MENU_TEXT "1. Новая игра\n2. Правила игры и управление\n3. Рекорды\n4. Выход\n"
#define ENTER_CHAR_TEXT "Введите любой символ для выхода"
#define RULES_TEXT "Правила: ... (тут должны быть правила игры Сапёр)"

// Menu Points:
#define NEW_GAME_POINT 1
#define RULES_POINT 2
#define RECORDS_POINT 3
#define EXIT_POINT 4

// Colors:
#define BLUE "\x1b[34m"
#define GREEN "\x1b[32m"
#define RED "\x1b[31m"
#define BLUE_BOLD "\x1b[1;34m"
#define RED_BOLD "\x1b[1;31m"
#define CYAN "\x1b[36m"  // голубой
#define BLACK "\x1b[30m"
#define GREY "\x1b[90m"
#define GREY_BOLD "\x1b[1;90m"

// Неиспользуемые, но могут пригодиться:
#define YELLOW "\x1b[33m"
#define MAGENTA "\x1b[35m" // фиолетоватый
#define WHITE "\x1b[37m"

// Очистка:
#define COLOR_RESET "\x1b[0m"
#define CLEAR_OUTPUT "\033[H\033[J"

// Bg colors:
#define BG_BLACK "\x1b[40m"
#define BG_WHITE "\x1b[47m"

// Стили линий:
#define LEFT_VLINE_STYLE '|'
#define RIGHT_VLINE_STYLE '|'
#define UP_HLINE_STYLE '_'
#define DOWN_HLINE_STYLE '-'

// Value - содержание клетки - то, что там лежит на самом деле
#define MINE_VALUE -1

// Status - статус клетки для игрока
#define OPENED_STATUS 0
#define CLOSED_STATUS 1
#define FLAG_STATUS 2
#define QUESTION_STATUS 3

// Символы - для показа клеток пользователю
#define SPACE_CHAR ' ' // ' ' либо '.'
#define MINE_CHAR '*'
#define CLOSED_CHAR '#'
#define FLAG_CHAR 'F'
#define QUESTION_CHAR '?'

// Настройка цветов для символов:
#define COLOR_1 BLUE
#define COLOR_2 GREEN
#define COLOR_3 RED
#define COLOR_4 BLUE_BOLD
#define COLOR_5 RED_BOLD
#define COLOR_6 CYAN
#define COLOR_7 GREY_BOLD  //BLACK
#define COLOR_8 GREY
#define BORDER_COLOR CYAN
#define SPACE_COLOR WHITE
#define MINE_COLOR GREY
#define CLOSED_COLOR WHITE
#define FLAG_COLOR MAGENTA
#define QUESTION_COLOR BLUE_BOLD 
#define USER_POS_COLOR BG_WHITE


// void wait_enter(void) {
//     char user_char;
//     printf("> ");
//     scanf(" %c", &user_char);
//     while (user_char != '\n') {
//         printf("> ");
//         scanf("%c", &user_char);
//     }
// }

void print_colored_symbol(char symbol, char *color, int is_user_pos) {
    if (is_user_pos) printf("%s", USER_POS_COLOR);
    printf("%s%c%s ", color, symbol, COLOR_RESET);
}

void print_colored_text(char *text, char *color) {
    printf("%s%s%s\n", color, text, COLOR_RESET);
}

void print_calloc_error(void) {
   print_colored_text(CALLOC_ERROR_TEXT, RED);
}

void clear_output(void) {
    printf("%s", CLEAR_OUTPUT);
}

void show_menu(void) {
    print_colored_text("\n  Меню:", YELLOW);
    printf(MENU_TEXT);
    printf("\n");
}

void show_rules(void) {
    printf("%s\n", RULES_TEXT);
    printf("\nУправление:\n");
    printf("%c - влево\n", LEFT_SYGNAL);
    printf("%c - вправо\n", RIGHT_SYGNAL);
    printf("%c - вверх\n", UP_SYGNAL);
    printf("%c - вниз\n", DOWN_SYGNAL);
    printf("%c - поставить флажок\n", FLAG_SYGNAL);
    printf("%c - поставить вопросик\n", QUESTION_SYGNAL);
    printf("%c - открыть клетку\n", OPEN_SYGNAL);
    printf("%c - выйти из игры\n", QUIT_SYGNAL);

    printf("\n");
}

void show_records(void) {
    printf("Тут пока пусто...\n");
}

void clear_stdin_buf(void) {
    // Очищаем буфер от некорректного ввода (алгоритм нашёл в интернете)
    // По сути, читаем символы из stdin и выбрасываем их (чтобы выкинуть оттуда символ, введённый вместо числа)
    // --> делаем это до тех пор, пока не встретим \n или EOF (end of file)

    int ch = getchar(); // это как бы символ (getchar() возвращает int)
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
    // Вот и всё! некорректный ввод, висевший в stdin, убрали по символам в ch
}

char get_one_user_char(char *text) {
    // initscr();

    // cbreak();
    // //noecho(); // мб убрать
    // printw("%s", text);
    // refresh();
    // int ch = getch();
    // // getch(); // мб не нужно
    // endwin();

    // return ch;

    char ch;
    printf("%s", text);
    scanf(" %c", &ch);

    clear_stdin_buf();

    return ch;
}

unsigned int get_user_u_int(char *text) {
    // Если использовать scanf("%u", &num), то при вводе символа он как бы не считывается, но остаётся висеть в буфере...
    // поэтому scanf() будет из-за цикла снова и снова считывать ввод пользователя, а так как там висит символ...
    // --> всё поломается, нельзя будет число ввести

    unsigned int num;
    int result; // тут будет храниться 1 или 0 -- результат scanf()

    printf("%s", text);
    result = scanf("%u", &num);

    if (result == 1) return num; // result == 1 тогда, когда scanf успешно считал 1 число

    print_colored_text(NOT_NUMBER_ERROR_TEXT, RED);

    clear_stdin_buf();

    return get_user_u_int(text);
}

unsigned int get_user_mines_count(char *text, unsigned int rows_count, unsigned int columns_count) {
    unsigned int mines_count = get_user_u_int(text);
    while (mines_count > (rows_count * columns_count - 1) || mines_count < 1) {
        print_colored_text(BAD_MINES_COUNT_TEXT, RED);
        mines_count = get_user_u_int(text);
    }

    return mines_count;
}

unsigned int get_user_field_size(char *text) {
    unsigned int size = get_user_u_int(text);
    while (size > MAX_FIELD_SIZE || size < MIN_FIELD_SIZE) {
        print_colored_text(BAD_SIZE_TEXT, RED);
        size = get_user_u_int(text);
    }

    return size;
}


void print_hline(unsigned int len, char style, char *color) {
    // Печатает горизонтальную линию длины len
    printf(" ");
    for (int i = 0; i < len; i++) printf("%s%c%s", color, style, COLOR_RESET);

    printf("\n");
}

void print_vline(char style, char *color) {
    // Печатает вертикальную линию
    printf("%s%c%s ", color, style, COLOR_RESET);
}

char get_symbol_by_value(int value) {
    switch (value) {
        case MINE_VALUE:
            return MINE_CHAR;
        case 0:
            return SPACE_CHAR;
        default:
            return '0' + value;  // 1 -> '1' и т.д.
    }
}

char* get_color_by_value(int value) {
    // Сделать глобальный массив и по индексу обращаться
    switch (value) {
        case MINE_VALUE:
            return MINE_COLOR;
        case 0:
            return SPACE_COLOR;
        case 1:
            return COLOR_1;
        case 2:
            return COLOR_2;
        case 3:
            return COLOR_3;
        case 4:
            return COLOR_4;
        case 5:
            return COLOR_5;
        case 6:
            return COLOR_6;
        case 7:
            return COLOR_7;
        case 8:
            return COLOR_8;
    }
}

void get_current_statistics(
    unsigned int rows_count,
    unsigned int columns_count,
    int **field_values,
    int **field_status,
    unsigned int current_statistics[3] // 0 - mines; 1 - opened; 2 - flags
) {
    for (int i = 0; i < rows_count; i++) {
        for (int j = 0; j < columns_count; j++) {
            int value = field_values[i][j];
            int status = field_status[i][j];

            if (value == MINE_VALUE) current_statistics[0]++;
            if (status == OPENED_STATUS) {
                current_statistics[1]++;
            } else if (status == FLAG_STATUS) current_statistics[2]++;
        }
    }
}

void show_current_statistics(unsigned int current_statistics[3]) {
    printf("Открыто клеток: %u\n", current_statistics[1]);
    printf("Мин на поле: %u\n", current_statistics[0]);
    printf("Флажков уже: %u\n\n", current_statistics[2]);
}

void show_field(
    unsigned int rows_count,
    unsigned int columns_count,
    int **field_values,
    int **field_status,
    int user_x,
    int user_y
) {
    unsigned int hline_len = columns_count * 2 + 1;

    int value;
    int status;

    char symbol;
    char *symbol_color;
    int is_user_pos = 0;

    print_hline(hline_len, UP_HLINE_STYLE, BORDER_COLOR);

    for (int i = 0; i < rows_count; i++) {
        print_vline(LEFT_VLINE_STYLE, BORDER_COLOR);

        for (int j = 0; j < columns_count; j++) {
            value = field_values[i][j];
            status = field_status[i][j];

            is_user_pos = (user_x == j && user_y == i) ? 1 : 0;

            switch (status) {
                case OPENED_STATUS:
                    symbol = get_symbol_by_value(value);
                    symbol_color = get_color_by_value(value);
                    break;
                case CLOSED_STATUS:
                    symbol = CLOSED_CHAR;
                    symbol_color = CLOSED_COLOR;
                    break;
                case FLAG_STATUS:
                    symbol = FLAG_CHAR;
                    symbol_color = FLAG_COLOR;
                    break;
                case QUESTION_STATUS:
                    symbol = QUESTION_CHAR;
                    symbol_color = QUESTION_COLOR;
                    break;
            }

            print_colored_symbol(symbol, symbol_color, is_user_pos);
        }

        print_vline(RIGHT_VLINE_STYLE, BORDER_COLOR);
        printf("\n");
    }

    print_hline(hline_len, DOWN_HLINE_STYLE, BORDER_COLOR);

    // unsigned int current_mines_count, flag_count, opened_count;

    unsigned int current_statistics[3] = {0, 0, 0}; // 0 - mines; 1 - opened; 2 - flags
    get_current_statistics(rows_count, columns_count, field_values, field_status, current_statistics);
    show_current_statistics(current_statistics);

}

void set_field_status(unsigned int rows_count, unsigned int columns_count, int **field_status, int status) {
    for (int i = 0; i < rows_count; i++) {
        for (int j = 0; j < columns_count; j++) {
            field_status[i][j] = status;
        }
    }
}

int **generate_matrix(unsigned int rows_count, unsigned int columns_count) {
    int **matrix = calloc(rows_count, sizeof(int *));
    if (matrix == NULL) {
        print_calloc_error();
        return NULL;
    }
    for (int i = 0; i < rows_count; i++) {
        matrix[i] = calloc(columns_count, sizeof(int));
        if (matrix[i] == NULL) {
            while (i--) {
                free(matrix[i]);
                matrix[i] = NULL;
            }
            free(matrix);
            matrix = NULL;

            print_calloc_error();
            return NULL;
        }
    }

    return matrix;
}

void free_matrix(unsigned int rows_count, int **matrix) {
    for (int i = 0; i < rows_count; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void generate_numbers(
    unsigned int rows_count,
    unsigned int columns_count,
    int **field_values,
    int mines_count,
    int mines_x_arr[mines_count],
    int mines_y_arr[mines_count]
) {
    for (int i = 0; i < mines_count; i++) {
        int x = mines_x_arr[i];
        int y = mines_y_arr[i];

        if (y + 1 < rows_count && x - 1 >= 0) {
            if (field_values[y + 1][x - 1] != MINE_VALUE) field_values[y + 1][x - 1] += 1;
        }
        if (y + 1 < rows_count) {
            if (field_values[y + 1][x] != MINE_VALUE) field_values[y + 1][x] += 1;
        }
        if (y + 1 < rows_count && x + 1 < columns_count) {
            if (field_values[y + 1][x + 1] != MINE_VALUE) field_values[y + 1][x + 1] += 1;
        }

        if (y - 1 >= 0 && x - 1 >= 0) {
            if (field_values[y - 1][x - 1] != MINE_VALUE) field_values[y - 1][x - 1] += 1;
        }
        if (y - 1 >= 0) {
            if (field_values[y - 1][x] != MINE_VALUE) field_values[y - 1][x] += 1;
        }
        if (y - 1 >= 0 && x + 1 < columns_count) {
            if (field_values[y - 1][x + 1] != MINE_VALUE) field_values[y - 1][x + 1] += 1;
        }

        if (x + 1 < columns_count) {
            if (field_values[y][x + 1] != MINE_VALUE) field_values[y][x + 1] += 1;
        }
        if (x - 1 >= 0) {
            if (field_values[y][x - 1] != MINE_VALUE) field_values[y][x - 1] += 1;
        }
    }
}

// Возможно, стоит переписать логику:
//  координаты мины подбираются случайно, и это может быть долго, когда поле большое и мины занимают большую его часть
//  (однако, даже 9999 мин на поле 100*100 генерируются быстро)
void generate_mines(
    unsigned int rows_count,
    unsigned int columns_count,
    int **field_values,
    int mines_count,
    int user_x,
    int user_y
) {
    int mines_x_arr[mines_count] = {};
    int mines_y_arr[mines_count] = {};

    for (int i = 0; i < mines_count; i++) {
        mines_x_arr[i] = -1;
        mines_y_arr[i] = -1;
    }

    int current_mines_count = 0;
    for (int i = 0; current_mines_count < mines_count; i++) {
        int mine_x = rand() % columns_count;
        int mine_y = rand() % rows_count;

        if (mine_x != user_x || mine_y != user_y) {
            int is_new_mine = 1;
            for (int mine_coords_i = 0; (mine_coords_i < current_mines_count) && is_new_mine; mine_coords_i++) {
                if (mines_x_arr[mine_coords_i] == mine_x && mines_y_arr[mine_coords_i] == mine_y) {
                    is_new_mine = 0;
                }
            }
            if (is_new_mine) {
                mines_x_arr[current_mines_count] = mine_x;
                mines_y_arr[current_mines_count] = mine_y;
                current_mines_count++;
            }
        }
    }
    for (int i = 0; i < mines_count; i++) {
        int x = mines_x_arr[i];
        int y = mines_y_arr[i];

        field_values[y][x] = MINE_VALUE;
    }

    generate_numbers(rows_count, columns_count, field_values, mines_count, mines_x_arr, mines_y_arr);
}

void open(
    unsigned int rows_count,
    unsigned int columns_count,
    int **field_values,
    int **field_status,
    int x,
    int y
) {
    if (field_status[y][x] == FLAG_STATUS || field_status[y][x] == QUESTION_STATUS || field_values[y][x] == MINE_VALUE) return;

    field_status[y][x] = OPENED_STATUS;
    if (field_values[y][x] > 0) return;

    if (y + 1 < rows_count && x - 1 >= 0) {
        if (field_status[y + 1][x - 1] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x - 1, y + 1);
    }
    if (y + 1 < rows_count) {
        if (field_status[y + 1][x] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x, y + 1);
    }
    if (y + 1 < rows_count && x + 1 < columns_count) {
        if (field_status[y + 1][x + 1] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x + 1, y + 1);
    }

    if (y - 1 >= 0 && x - 1 >= 0) {
        if (field_status[y - 1][x - 1] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x - 1, y - 1);
    }
    if (y - 1 >= 0) {
        if (field_status[y - 1][x] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x, y - 1);
    }
    if (y - 1 >= 0 && x + 1 < columns_count) {
        if (field_status[y - 1][x + 1] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x + 1, y - 1);
    }

    if (x + 1 < columns_count) {
        if (field_status[y][x + 1] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x + 1, y);
    }
    if (x - 1 >= 0) {
        if (field_status[y][x - 1] == CLOSED_STATUS) open(rows_count, columns_count, field_values, field_status, x - 1, y);
    }
}

unsigned int get_closed_count(unsigned int rows_count, unsigned int columns_count, int **field_status) {
    unsigned int count = 0;
    for (int i = 0; i < rows_count; i++) {
        for (int j = 0; j < columns_count; j++) {
            if (
                field_status[i][j] == CLOSED_STATUS ||
                field_status[i][j] == FLAG_STATUS ||
                field_status[i][j] == QUESTION_STATUS
            ) count++;
        }
    }

    return count;
}

void run_game(
    // Запустить игровой цикл

    unsigned int rows_count,
    unsigned int columns_count,
    int **field_values,
    int **field_status,
    unsigned int mines_count
) {
    int user_x = columns_count / 2;
    int user_y = rows_count / 2;

    char step;

    int is_first_step = 1;
    int is_running = 1;
    int is_win = 0;

    clear_output();
    show_field(rows_count, columns_count, field_values, field_status, user_x, user_y);
    // printf("> ");
    // scanf(" %c", &step);
    step = get_one_user_char("> ");

    while (is_running) {
        clear_output();
        switch (step) {
            case QUIT_SYGNAL:
                // TODO: вынести в отдельную функцию мб и лишний show_field убрать если YES quit + стереть вывод при NO quit
                char yn_quit = get_one_user_char("Вы ТОЧНО хотите выйти из игры? [y/n] > ");

                while (yn_quit != 'y' && yn_quit != 'Y' && yn_quit != 'n' && yn_quit != 'N') {
                    // printf("Введите y (yes) / n (no) > ");
                    // scanf(" %c", &yn_quit);
                    yn_quit = get_one_user_char("Введите y (yes) / n (no) > ");
                }

                if (yn_quit == 'Y' || yn_quit == 'y') {
                    set_field_status(rows_count, columns_count, field_status, OPENED_STATUS);
                    is_running = 0;
                } else if (yn_quit == 'N' || yn_quit == 'n') clear_output();
                break;

            case UP_SYGNAL:
                if (user_y > 0) user_y -= 1;
                break;

            case LEFT_SYGNAL:
                if (user_x > 0) user_x -= 1;
                break;

            case DOWN_SYGNAL:
                if (user_y < rows_count - 1) user_y += 1;
                break;

            case RIGHT_SYGNAL:
                if (user_x < columns_count - 1) user_x += 1;
                break;

            case OPEN_SYGNAL:
                if (is_first_step) {
                    generate_mines(rows_count, columns_count, field_values, mines_count, user_x, user_y);
                }
                is_first_step = 0;

                if (
                    field_values[user_y][user_x] == MINE_VALUE &&
                    field_status[user_y][user_x] != FLAG_STATUS &&
                    field_status[user_y][user_x] != QUESTION_STATUS
                ) {
                    set_field_status(rows_count, columns_count, field_status, OPENED_STATUS);
                    is_running = 0;
                } else {
                    open(rows_count, columns_count, field_values, field_status, user_x, user_y);
                    if (get_closed_count(rows_count, columns_count, field_status) == mines_count) {
                        is_win = 1;
                        is_running = 0;
                    }
                }
                break;

            case FLAG_SYGNAL:
                if (field_status[user_y][user_x] == FLAG_STATUS) {
                    field_status[user_y][user_x] = CLOSED_STATUS;
                } else if (field_status[user_y][user_x] == CLOSED_STATUS || field_status[user_y][user_x] == QUESTION_STATUS) {
                    field_status[user_y][user_x] = FLAG_STATUS;
                }
                break;

            case QUESTION_SYGNAL:
                if (field_status[user_y][user_x] == QUESTION_STATUS) {
                    field_status[user_y][user_x] = CLOSED_STATUS;
                } else if (field_status[user_y][user_x] == CLOSED_STATUS || field_status[user_y][user_x] == FLAG_STATUS) {
                    field_status[user_y][user_x] = QUESTION_STATUS;
                }
                break;
        }

        show_field(rows_count, columns_count, field_values, field_status, user_x, user_y);

        // Работает! однако если выйти из игры (q), будет засчитано поражение
        // + добавить информацию согласно условиям из лабораторной!!!
        if (is_running == 0) {
            if (is_win) {
                print_colored_text("Победа!", GREEN);
            } else {
                print_colored_text("Поражение!", RED);
            }
            print_colored_text(ENTER_CHAR_TEXT, YELLOW);
        }
        // printf("> ");
        // scanf(" %c", &step);
        step = get_one_user_char("> ");
    }
}

int start_new_game() {
    // Начать новую игру

    unsigned int rows_count = get_user_field_size("Высота поля: ");
    unsigned int columns_count = get_user_field_size("Ширина поля: ");

    // Жаль, но print_colored_text() не вписывается
    printf("%s<Размер поля: %u>%s\n", GREEN, rows_count * columns_count, COLOR_RESET);

    unsigned int mines_count = get_user_mines_count("Количесвто мин: ", rows_count, columns_count);

    // Массив с настоящими значениями клеток поля
    int **field_values = generate_matrix(rows_count, columns_count);
    if (field_values == NULL) return 1;

    // Массив со статусами клеток для игрока (статус - открыто/закрыто, при показе преобразуется в символ)
    int **field_status = generate_matrix(rows_count, columns_count);
    if (field_status == NULL) return 1;

    set_field_status(rows_count, columns_count, field_status, CLOSED_STATUS);

    run_game(rows_count, columns_count, field_values, field_status, mines_count);

    // ВАЖНО!! -- освобождение памяти!
    free_matrix(rows_count, field_values);
    field_values = NULL;
    free_matrix(rows_count, field_status);
    field_status = NULL;

    return 0;
}


int main() {
    srand(time(NULL));
    clear_output();

    print_colored_text(GREETING_TEXT, MAGENTA);
    show_menu();
    unsigned int user_menu_point = get_user_u_int("> ");

    while (user_menu_point != EXIT_POINT) {
        switch (user_menu_point) {
            case NEW_GAME_POINT:
                if (start_new_game() == 1) return 1;
                break;

            case RULES_POINT:
                show_rules();
                // wait_enter();
                print_colored_text(ENTER_CHAR_TEXT, YELLOW);
                char ch_1 = get_one_user_char("> ");
                break;

            case RECORDS_POINT:
                show_records();
                // wait_enter();
                print_colored_text(ENTER_CHAR_TEXT, YELLOW);
                char ch_2 = get_one_user_char("> ");
                break;
        }
            clear_output();
            show_menu();
            user_menu_point = get_user_u_int("> ");
    }

    print_colored_text(GOODBYE_TEXT, GREEN);

    return 0;
}
