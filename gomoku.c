/*
 * ============================================================================
 *  五子棋（Gomoku）—— C 语言 · 控制台版
 * ============================================================================
 *
 *  棋盘：15 x 15，黑棋先行。
 *
 *  禁手规则（只对黑棋生效，可在运行菜单里开关）：
 *    1. 三三禁手：一手棋同时形成两个“活三”（默认开启）。
 *    2. 四三禁手：一手棋同时形成“四”和“活三”（默认开启）。
 *    3. 四四禁手：一手棋同时形成两个“四”（默认关闭）。
 *    4. 长连禁手：黑棋连成六子及以上（默认关闭）。
 *
 *  判定方法：以落子点为中心，沿横、竖、两条斜线四个方向各取左右 5 格
 *  （共 11 格），把棋盘外视作“被堵住”，然后做棋形匹配：
 *    - 五：中心所在连续黑子数正好为 5  -> 黑棋获胜（成五优先，不算禁手）。
 *    - 长连：中心所在连续黑子数 >= 6。
 *    - 四：某个 5 格窗口里恰有 4 颗黑子 + 1 个空点，补上该空点正好成五。
 *    - 活三：再落一子就能形成“活四”（四子相连且两端皆空）的三。
 *  每条线最多记一个“四”和一个“活三”，最后按上面的开关判断是否禁手。
 *
 *  编译（GCC / MinGW / zig cc）：
 *      gcc -std=c11 -O2 -Wall -Wextra -o gomoku gomoku.c
 *  运行：
 *      ./gomoku        （Windows 下为 gomoku.exe）
 *  规则自测：
 *      gcc -std=c11 -DGOMOKU_SELFTEST -o gomoku_test gomoku.c
 *      ./gomoku_test
 *
 *  说明：本程序只实现“三三 / 四三 / 四四 / 长连”这些常见禁手，
 *  不处理“禁手点不能作为活三延伸点”这类完整连珠（Renju）细节。
 * ============================================================================
 */

/* MSVC 下允许使用 sscanf 等标准 C 函数，避免 C4996 警告（对 GCC 无影响） */
#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#  define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#  include <windows.h>
#  include <io.h>
#else
#  include <unistd.h>
#endif

/* ------------------------------------------------------------------------- */
/* 常量                                                                      */
/* ------------------------------------------------------------------------- */
#define BOARD_SIZE 15
#define CELL_COUNT (BOARD_SIZE * BOARD_SIZE)
#define LINE_LEN   11          /* 以落子点为中心，左右各 5 格 */
#define CENTER     5           /* 中心格在 line[] 中的下标 */
#define NOTICE_LEN 160

#define EMPTY 0
#define BLACK 1
#define WHITE 2

/* 四个方向：横、竖、右下斜、左下斜 */
static const int DIR[4][2] = {
    {0, 1},
    {1, 0},
    {1, 1},
    {1, -1}
};

/* ------------------------------------------------------------------------- */
/* 规则与棋盘                                                                */
/* ------------------------------------------------------------------------- */
typedef struct {
    int double_three;   /* 三三禁手 */
    int four_three;     /* 四三禁手 */
    int double_four;    /* 四四禁手 */
    int overline;       /* 长连禁手 */
} Rules;

static Rules rules_default(void)
{
    Rules r;
    r.double_three = 1;
    r.four_three   = 1;
    r.double_four  = 0;
    r.overline     = 0;
    return r;
}

typedef struct {
    int cell[BOARD_SIZE][BOARD_SIZE];
    int hist_row[CELL_COUNT];
    int hist_col[CELL_COUNT];
    int moves;
} Game;

static void game_init(Game *g)
{
    memset(g, 0, sizeof *g);
}

static int in_board(int row, int col)
{
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

static void game_place(Game *g, int row, int col, int color)
{
    g->cell[row][col] = color;
    g->hist_row[g->moves] = row;
    g->hist_col[g->moves] = col;
    g->moves++;
}

static int game_undo(Game *g)
{
    if (g->moves <= 0) {
        return 0;
    }
    g->moves--;
    g->cell[g->hist_row[g->moves]][g->hist_col[g->moves]] = EMPTY;
    return 1;
}

static int opponent_of(int color)
{
    return color == BLACK ? WHITE : BLACK;
}

/* ------------------------------------------------------------------------- */
/* 棋形分析：'X' = 己方，'O' = 对方或棋盘外，'.' = 空点                      */
/* ------------------------------------------------------------------------- */

/* 以 (row,col) 为中心（该点视作己方棋子），沿 (dr,dc) 方向取 11 格 */
static void build_line(const Game *g, int row, int col, int dr, int dc,
                       int own_color, char line[LINE_LEN])
{
    int k;
    for (k = -CENTER; k <= CENTER; k++) {
        int rr = row + k * dr;
        int cc = col + k * dc;
        char ch;
        if (!in_board(rr, cc)) {
            ch = 'O';
        } else if (k == 0) {
            ch = 'X';               /* 落子点本身 */
        } else {
            int v = g->cell[rr][cc];
            if (v == own_color) {
                ch = 'X';
            } else if (v == EMPTY) {
                ch = '.';
            } else {
                ch = 'O';
            }
        }
        line[k + CENTER] = ch;
    }
}

/* 求 line[] 中 from 所在连续 'X' 段的左右端点 */
static void run_bounds(const char *line, int from, int *left, int *right)
{
    int l = from;
    int r = from;
    while (l - 1 >= 0 && line[l - 1] == 'X') {
        l--;
    }
    while (r + 1 < LINE_LEN && line[r + 1] == 'X') {
        r++;
    }
    *left = l;
    *right = r;
}

/*
 * 这条线上是否有一个“四”：
 * 某个包含中心的 5 格窗口里恰有 4 颗己方棋子 + 1 个空点，
 * 且补上该空点后正好是“五连”（不能是长连）。
 */
static int line_has_four(const char *line)
{
    int s;
    for (s = CENTER - 4; s <= CENTER; s++) {
        int i;
        int xs = 0;
        int dots = 0;
        int gap = -1;
        int blocked = 0;

        for (i = s; i < s + 5; i++) {
            if (line[i] == 'X') {
                xs++;
            } else if (line[i] == '.') {
                dots++;
                gap = i;
            } else {
                blocked = 1;
                break;
            }
        }
        if (blocked || xs != 4 || dots != 1) {
            continue;
        }

        {
            char tmp[LINE_LEN];
            int l, r;
            memcpy(tmp, line, LINE_LEN);
            tmp[gap] = 'X';
            run_bounds(tmp, gap, &l, &r);
            if (r - l + 1 == 5) {
                return 1;
            }
        }
    }
    return 0;
}

/*
 * 这条线上是否有一个“活三”：
 * 存在一个空点 p，在 p 落己方子后，中心所在的四子连续段
 * 正好是 4 颗且两端皆空（即形成“活四”）。
 * 注意：调用前应先排除该方向已有“四”的情况。
 */
static int line_has_three(const char *line)
{
    int p;
    for (p = 0; p < LINE_LEN; p++) {
        char tmp[LINE_LEN];
        int l, r;

        if (line[p] != '.') {
            continue;
        }
        memcpy(tmp, line, LINE_LEN);
        tmp[p] = 'X';

        run_bounds(tmp, CENTER, &l, &r);
        if (r - l + 1 != 4) {
            continue;               /* 不是四子相连，可能是五连/其它 */
        }
        if (l - 1 < 0 || r + 1 >= LINE_LEN) {
            continue;               /* 两端必须都在窗口内才能判断 */
        }
        if (tmp[l - 1] == '.' && tmp[r + 1] == '.') {
            return 1;               /* 形成活四，说明原来那个三是活三 */
        }
    }
    return 0;
}

typedef struct {
    int five;       /* 是否成五 */
    int overline;   /* 是否长连 */
    int fours;      /* 几个方向上形成了“四” */
    int threes;     /* 几个方向上形成了“活三” */
} ShapeInfo;

static void analyze_shape(const Game *g, int row, int col, int own_color,
                          ShapeInfo *info)
{
    int d;

    memset(info, 0, sizeof *info);
    for (d = 0; d < 4; d++) {
        char line[LINE_LEN];
        int l, r, run;

        build_line(g, row, col, DIR[d][0], DIR[d][1], own_color, line);
        run_bounds(line, CENTER, &l, &r);
        run = r - l + 1;

        if (run == 5) {
            info->five = 1;
            continue;
        }
        if (run >= 6) {
            info->overline = 1;
            continue;
        }
        if (line_has_four(line)) {
            info->fours++;
        } else if (line_has_three(line)) {
            info->threes++;
        }
    }
}

/* ------------------------------------------------------------------------- */
/* 黑棋禁手判定                                                              */
/* ------------------------------------------------------------------------- */
typedef enum {
    MOVE_LEGAL = 0,
    MOVE_WIN,
    MOVE_FORBIDDEN_OVERLINE,
    MOVE_FORBIDDEN_DOUBLE_FOUR,
    MOVE_FORBIDDEN_FOUR_THREE,
    MOVE_FORBIDDEN_DOUBLE_THREE
} MoveResult;

static int is_forbidden_result(MoveResult res)
{
    return res == MOVE_FORBIDDEN_OVERLINE ||
           res == MOVE_FORBIDDEN_DOUBLE_FOUR ||
           res == MOVE_FORBIDDEN_FOUR_THREE ||
           res == MOVE_FORBIDDEN_DOUBLE_THREE;
}

/*
 * 判断黑棋在空点 (row,col) 落子会怎样：
 *   - 成五        -> MOVE_WIN（成五优先，即使同时还形成别的棋形）
 *   - 长连        -> 视开关：禁手 或 获胜
 *   - 三三/四三/四四 -> 视开关返回相应禁手
 * 调用时 (row,col) 必须是空点。info 可为 NULL。
 */
static MoveResult judge_black_move(const Game *g, int row, int col,
                                   const Rules *rules, ShapeInfo *info)
{
    ShapeInfo shape;

    analyze_shape(g, row, col, BLACK, &shape);
    if (info != NULL) {
        *info = shape;
    }

    if (shape.five) {
        return MOVE_WIN;
    }
    if (shape.overline) {
        return rules->overline ? MOVE_FORBIDDEN_OVERLINE : MOVE_WIN;
    }
    if (rules->double_three && shape.threes >= 2) {
        return MOVE_FORBIDDEN_DOUBLE_THREE;
    }
    if (rules->four_three && shape.fours >= 1 && shape.threes >= 1) {
        return MOVE_FORBIDDEN_FOUR_THREE;
    }
    if (rules->double_four && shape.fours >= 2) {
        return MOVE_FORBIDDEN_DOUBLE_FOUR;
    }
    return MOVE_LEGAL;
}

static const char *move_result_reason(MoveResult res)
{
    switch (res) {
    case MOVE_FORBIDDEN_OVERLINE:
        return "长连禁手（黑棋不能连成六子或更多）";
    case MOVE_FORBIDDEN_DOUBLE_FOUR:
        return "四四禁手（一手同时形成两个四）";
    case MOVE_FORBIDDEN_FOUR_THREE:
        return "四三禁手（一手同时形成四和活三）";
    case MOVE_FORBIDDEN_DOUBLE_THREE:
        return "三三禁手（一手同时形成两个活三）";
    default:
        return "";
    }
}

/* (row,col) 处同色连续棋子的最大长度（用于判五连/长连） */
static int max_run_at(const Game *g, int row, int col)
{
    int color = g->cell[row][col];
    int best = 1;
    int d;

    for (d = 0; d < 4; d++) {
        int n = 1;
        int s;
        for (s = -1; s <= 1; s += 2) {
            int rr = row + s * DIR[d][0];
            int cc = col + s * DIR[d][1];
            while (in_board(rr, cc) && g->cell[rr][cc] == color) {
                n++;
                rr += s * DIR[d][0];
                cc += s * DIR[d][1];
            }
        }
        if (n > best) {
            best = n;
        }
    }
    return best;
}

/* ------------------------------------------------------------------------- */
/* 落子 / 胜负                                                               */
/* ------------------------------------------------------------------------- */

/* 返回 1 = 成功，0 = 该点已有棋子，-1 = 黑棋禁手 */
static int apply_move(Game *g, int row, int col, int color,
                      const Rules *rules, MoveResult *result)
{
    MoveResult res = MOVE_LEGAL;

    if (g->cell[row][col] != EMPTY) {
        return 0;
    }
    if (color == BLACK) {
        res = judge_black_move(g, row, col, rules, NULL);
        if (is_forbidden_result(res)) {
            if (result != NULL) {
                *result = res;
            }
            return -1;
        }
    }
    if (result != NULL) {
        *result = res;
    }
    game_place(g, row, col, color);
    return 1;
}

static int is_winning_move(const Game *g, int row, int col, int color,
                           MoveResult res)
{
    if (color == BLACK) {
        return res == MOVE_WIN;     /* 成五或（未禁长连时的）长连 */
    }
    return max_run_at(g, row, col) >= 5;
}

/* ------------------------------------------------------------------------- */
/* 简易 AI（启发式评分，白棋无禁手；执黑时自动避开禁手点）                    */
/* ------------------------------------------------------------------------- */

/* 单方向棋形分（越高越好） */
static int score_line(const char *line)
{
    int l, r, run;
    int left_open, right_open;

    run_bounds(line, CENTER, &l, &r);
    run = r - l + 1;
    left_open  = (l - 1 >= 0 && line[l - 1] == '.');
    right_open = (r + 1 < LINE_LEN && line[r + 1] == '.');

    if (run >= 5) {
        return 10000000;            /* 五连 / 长连，直接获胜 */
    }
    if (line_has_four(line)) {
        if (run == 4 && left_open && right_open) {
            return 1000000;         /* 活四 */
        }
        return 100000;              /* 冲四 / 跳四 */
    }
    if (line_has_three(line)) {
        return 60000;               /* 活三 */
    }
    if (run == 3) {
        return (left_open && right_open) ? 6000 : 600;
    }
    if (run == 2) {
        return (left_open && right_open) ? 800 : 80;
    }
    if (run == 1) {
        return (left_open && right_open) ? 30 : 5;
    }
    return 1;
}

/* 假设 color 落在 (row,col)，该点四个方向的棋形总分 */
static long eval_point(Game *g, int row, int col, int color)
{
    long total = 0;
    int saved = g->cell[row][col];
    int d;

    g->cell[row][col] = color;
    for (d = 0; d < 4; d++) {
        char line[LINE_LEN];
        build_line(g, row, col, DIR[d][0], DIR[d][1], color, line);
        total += score_line(line);
    }
    g->cell[row][col] = saved;
    return total;
}

/* 选一个落点；成功返回 1，棋盘满了返回 0 */
static int ai_choose_move(Game *g, int color, const Rules *rules,
                          int *out_row, int *out_col)
{
    int opp = opponent_of(color);
    long best = -1;
    int best_row = -1;
    int best_col = -1;
    int row, col;

    for (row = 0; row < BOARD_SIZE; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            long attack, defend, score;

            if (g->cell[row][col] != EMPTY) {
                continue;
            }
            if (color == BLACK) {
                MoveResult res = judge_black_move(g, row, col, rules, NULL);
                if (is_forbidden_result(res)) {
                    continue;       /* 禁手点绝对不落 */
                }
                if (res == MOVE_WIN) {
                    *out_row = row;
                    *out_col = col;
                    return 1;
                }
            }

            attack = eval_point(g, row, col, color);
            defend = eval_point(g, row, col, opp);
            score = attack + defend * 9 / 10;

            /* 略微偏好中心，开局不至于乱下 */
            score += (CENTER - abs(row - CENTER)) + (CENTER - abs(col - CENTER));

            if (score > best) {
                best = score;
                best_row = row;
                best_col = col;
            }
        }
    }

    if (best_row < 0) {
        return 0;
    }
    *out_row = best_row;
    *out_col = best_col;
    return 1;
}

/* ------------------------------------------------------------------------- */
/* 控制台显示与输入                                                          */
/* ------------------------------------------------------------------------- */
static int is_tty(void)
{
#ifdef _WIN32
    return _isatty(_fileno(stdout));
#else
    return isatty(fileno(stdout));
#endif
}

static void clear_screen(void)
{
    if (!is_tty()) {
        return;
    }
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void print_board(const Game *g)
{
    int r, c;

    printf("\n      ");
    for (c = 1; c <= BOARD_SIZE; c++) {
        printf("%-2d ", c);
    }
    printf("\n");

    for (r = 0; r < BOARD_SIZE; r++) {
        printf("  %2d  ", r + 1);
        for (c = 0; c < BOARD_SIZE; c++) {
            char ch = '.';
            if (g->cell[r][c] == BLACK) {
                ch = 'X';
            } else if (g->cell[r][c] == WHITE) {
                ch = 'O';
            }
            printf("%c  ", ch);
        }
        printf("\n");
    }
    printf("  X = 黑棋   O = 白棋   . = 空位\n");
}

static void print_rules_brief(const Rules *rules)
{
    int any = 0;
    if (rules->double_three) {
        printf("三三 ");
        any = 1;
    }
    if (rules->four_three) {
        printf("四三 ");
        any = 1;
    }
    if (rules->double_four) {
        printf("四四 ");
        any = 1;
    }
    if (rules->overline) {
        printf("长连 ");
        any = 1;
    }
    if (!any) {
        printf("无");
    }
}

static void render(const Game *g, const Rules *rules, int turn,
                   int last_row, int last_col, const char *notice)
{
    clear_screen();
    printf("================ 五 子 棋 ================\n");
    printf(" 黑棋禁手：");
    print_rules_brief(rules);
    printf("\n");
    printf(" 手数：%-3d  轮到：%s", g->moves,
           turn == BLACK ? "黑棋 X" : "白棋 O");
    if (last_row >= 0) {
        printf("  上一手：%d %d", last_row + 1, last_col + 1);
    }
    printf("\n");
    print_board(g);
    if (notice != NULL && notice[0] != '\0') {
        printf(" >> %s\n", notice);
    }
}

typedef enum {
    INPUT_MOVE,
    INPUT_UNDO,
    INPUT_QUIT,
    INPUT_BAD
} InputResult;

static InputResult parse_input(const char *buf, int *row, int *col)
{
    const char *p = buf;
    int a, b;

    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (*p == 'q' || *p == 'Q') {
        return INPUT_QUIT;
    }
    if (*p == 'u' || *p == 'U') {
        return INPUT_UNDO;
    }
    if (sscanf(p, "%d%d", &a, &b) != 2) {
        return INPUT_BAD;
    }
    if (a < 1 || a > BOARD_SIZE || b < 1 || b > BOARD_SIZE) {
        return INPUT_BAD;
    }
    *row = a - 1;
    *col = b - 1;
    return INPUT_MOVE;
}

static int read_int_line(void)
{
    char buf[64];
    if (fgets(buf, sizeof buf, stdin) == NULL) {
        return -1;
    }
    return atoi(buf);
}

static void pause_enter(void)
{
    char buf[32];
    printf("\n按回车键返回主菜单……");
    fflush(stdout);
    (void)fgets(buf, sizeof buf, stdin);
}

/* ------------------------------------------------------------------------- */
/* 一局对战                                                                  */
/* ------------------------------------------------------------------------- */
static void play(int vs_ai, int human_color, const Rules *rules)
{
    Game g;
    int turn = BLACK;
    int last_row = -1;
    int last_col = -1;
    char notice[NOTICE_LEN];

    game_init(&g);
    notice[0] = '\0';

    for (;;) {
        render(&g, rules, turn, last_row, last_col, notice);
        notice[0] = '\0';

        /* ---- 电脑回合 ---- */
        if (vs_ai && turn != human_color) {
            int row = -1, col = -1;
            MoveResult res = MOVE_LEGAL;

            if (!ai_choose_move(&g, turn, rules, &row, &col)) {
                print_board(&g);
                printf("\n棋盘已满，平局。\n");
                break;
            }
            if (apply_move(&g, row, col, turn, rules, &res) != 1) {
                continue;           /* 理论上不会发生 */
            }
            last_row = row;
            last_col = col;

            if (is_winning_move(&g, row, col, turn, res)) {
                print_board(&g);
                printf("\n%s（电脑）获胜！\n", turn == BLACK ? "黑棋" : "白棋");
                break;
            }
            if (g.moves == CELL_COUNT) {
                print_board(&g);
                printf("\n棋盘已满，平局。\n");
                break;
            }
            snprintf(notice, sizeof notice, "电脑（%s）落子：%d %d",
                     turn == BLACK ? "黑棋" : "白棋", row + 1, col + 1);
            turn = opponent_of(turn);
            continue;
        }

        /* ---- 人类回合 ---- */
        printf("\n%s落子（输入：行 列，例如 8 8；u 悔棋；q 返回菜单）：",
               turn == BLACK ? "黑棋 X" : "白棋 O");
        fflush(stdout);

        {
            char buf[128];
            int row = -1, col = -1;
            InputResult ir;
            MoveResult res = MOVE_LEGAL;
            int ok;

            if (fgets(buf, sizeof buf, stdin) == NULL) {
                printf("\n");
                return;
            }
            ir = parse_input(buf, &row, &col);

            if (ir == INPUT_QUIT) {
                return;
            }
            if (ir == INPUT_UNDO) {
                int n = vs_ai ? 2 : 1;
                if (g.moves == 0) {
                    snprintf(notice, sizeof notice, "还没有落子，无法悔棋。");
                    continue;
                }
                while (n-- > 0) {
                    game_undo(&g);
                }
                turn = (g.moves % 2 == 0) ? BLACK : WHITE;
                last_row = (g.moves > 0) ? g.hist_row[g.moves - 1] : -1;
                last_col = (g.moves > 0) ? g.hist_col[g.moves - 1] : -1;
                snprintf(notice, sizeof notice, "已悔棋。");
                continue;
            }
            if (ir == INPUT_BAD) {
                snprintf(notice, sizeof notice,
                         "输入有误，请输入两个 1~%d 的整数。", BOARD_SIZE);
                continue;
            }

            ok = apply_move(&g, row, col, turn, rules, &res);
            if (ok == 0) {
                snprintf(notice, sizeof notice, "该位置已有棋子。");
                continue;
            }
            if (ok < 0) {
                snprintf(notice, sizeof notice, "禁手！%s，请重新落子。",
                         move_result_reason(res));
                continue;
            }

            last_row = row;
            last_col = col;
            if (is_winning_move(&g, row, col, turn, res)) {
                print_board(&g);
                printf("\n%s获胜！\n", turn == BLACK ? "黑棋" : "白棋");
                break;
            }
            if (g.moves == CELL_COUNT) {
                print_board(&g);
                printf("\n棋盘已满，平局。\n");
                break;
            }
            turn = opponent_of(turn);
        }
    }

    pause_enter();
}

/* ------------------------------------------------------------------------- */
/* 菜单                                                                      */
/* ------------------------------------------------------------------------- */
static void rules_menu(Rules *rules)
{
    for (;;) {
        int ch;

        clear_screen();
        printf("============ 禁手规则设置 ============\n");
        printf(" 1. 三三禁手（一手形成两个活三）   [%s]\n",
               rules->double_three ? "开" : "关");
        printf(" 2. 四三禁手（一手同时形成四和活三）[%s]\n",
               rules->four_three ? "开" : "关");
        printf(" 3. 四四禁手（一手同时形成两个四） [%s]\n",
               rules->double_four ? "开" : "关");
        printf(" 4. 长连禁手（黑棋不能连成六子+）  [%s]\n",
               rules->overline ? "开" : "关");
        printf(" 5. 恢复默认（只开三三、四三）\n");
        printf(" 0. 返回主菜单\n");
        printf("--------------------------------------\n");
        printf(" 请选择：");
        fflush(stdout);

        ch = read_int_line();
        if (ch < 0) {
            return;
        }
        switch (ch) {
        case 1:
            rules->double_three = !rules->double_three;
            break;
        case 2:
            rules->four_three = !rules->four_three;
            break;
        case 3:
            rules->double_four = !rules->double_four;
            break;
        case 4:
            rules->overline = !rules->overline;
            break;
        case 5:
            *rules = rules_default();
            break;
        case 0:
            return;
        default:
            break;
        }
    }
}

#ifdef GOMOKU_SELFTEST
/* 自测在文件末尾 */
#else
int main(void)
{
    Rules rules = rules_default();

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    srand((unsigned)time(NULL));

    for (;;) {
        int ch;

        clear_screen();
        printf("==========================================\n");
        printf("              五 子 棋  Gomoku\n");
        printf("==========================================\n");
        printf(" 15 x 15 棋盘，黑棋先行\n");
        printf(" 黑棋禁手：");
        print_rules_brief(&rules);
        printf("\n 白棋无禁手；黑棋连成正好五子获胜\n");
        printf("------------------------------------------\n");
        printf(" 1. 双人对战\n");
        printf(" 2. 人机对战（你执黑，电脑执白）\n");
        printf(" 3. 人机对战（你执白，电脑执黑）\n");
        printf(" 4. 禁手规则设置\n");
        printf(" 5. 退出\n");
        printf("------------------------------------------\n");
        printf(" 请选择：");
        fflush(stdout);

        ch = read_int_line();
        if (ch < 0) {
            break;
        }
        if (ch == 1) {
            play(0, 0, &rules);
        } else if (ch == 2) {
            play(1, BLACK, &rules);
        } else if (ch == 3) {
            play(1, WHITE, &rules);
        } else if (ch == 4) {
            rules_menu(&rules);
        } else if (ch == 5) {
            break;
        }
    }

    printf("\n再见！\n");
    return 0;
}
#endif /* GOMOKU_SELFTEST */

/* ========================================================================= */
/* 规则单元测试：gcc -std=c11 -DGOMOKU_SELFTEST -o gomoku_test gomoku.c       */
/* ========================================================================= */
#ifdef GOMOKU_SELFTEST
static int g_failures = 0;

static void expect(int cond, const char *what)
{
    if (cond) {
        printf("[ OK ] %s\n", what);
    } else {
        printf("[FAIL] %s\n", what);
        g_failures++;
    }
}

static void put(Game *g, int color, int row, int col)
{
    g->cell[row][col] = color;
}

int main(void)
{
    Rules rules = rules_default();
    Rules strict;
    Game g;

    printf("---- 五子棋禁手规则自测 ----\n");

    /* 1. 三三禁手：横、竖各一个活三 */
    game_init(&g);
    put(&g, BLACK, 5, 7);
    put(&g, BLACK, 6, 7);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    expect(judge_black_move(&g, 7, 7, &rules, NULL) == MOVE_FORBIDDEN_DOUBLE_THREE,
           "三三禁手：两个方向各成一个活三");

    /* 2. 四三禁手：纵向活三 + 横向（被堵的）四 */
    game_init(&g);
    put(&g, WHITE, 7, 3);
    put(&g, BLACK, 7, 4);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    put(&g, BLACK, 5, 7);
    put(&g, BLACK, 6, 7);
    expect(judge_black_move(&g, 7, 7, &rules, NULL) == MOVE_FORBIDDEN_FOUR_THREE,
           "四三禁手：活三 + 四");

    /* 3. 只有一个活三：允许 */
    game_init(&g);
    put(&g, WHITE, 6, 7);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    expect(judge_black_move(&g, 7, 7, &rules, NULL) == MOVE_LEGAL,
           "单个活三：不算禁手");

    /* 4. 被堵住的三不是活三 */
    game_init(&g);
    put(&g, WHITE, 7, 4);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    expect(judge_black_move(&g, 7, 7, &rules, NULL) == MOVE_LEGAL,
           "端头被堵的三：不是活三");

    /* 5. 跳三 XX.X 也算活三（但只算一个，允许） */
    game_init(&g);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    expect(judge_black_move(&g, 7, 8, &rules, NULL) == MOVE_LEGAL,
           "跳三（XX.X）：合法");

    /* 6. 成五优先：即使同时形成别的棋形也算赢 */
    game_init(&g);
    put(&g, BLACK, 7, 3);
    put(&g, BLACK, 7, 4);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    put(&g, BLACK, 5, 7);
    put(&g, BLACK, 6, 7);
    expect(judge_black_move(&g, 7, 7, &rules, NULL) == MOVE_WIN,
           "成五优先：五连就是赢，不算禁手");

    /* 7. 长连：默认不算禁手（算赢）；开启后禁手 */
    game_init(&g);
    put(&g, BLACK, 7, 3);
    put(&g, BLACK, 7, 4);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    put(&g, BLACK, 7, 8);
    expect(judge_black_move(&g, 7, 7, &rules, NULL) == MOVE_WIN,
           "默认关闭长连禁手：六连算赢");
    strict = rules;
    strict.overline = 1;
    expect(judge_black_move(&g, 7, 7, &strict, NULL) == MOVE_FORBIDDEN_OVERLINE,
           "开启长连禁手：六连禁手");

    /* 8. 四四：默认允许；开启后禁手 */
    game_init(&g);
    put(&g, WHITE, 7, 3);
    put(&g, BLACK, 7, 4);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    put(&g, WHITE, 3, 7);
    put(&g, BLACK, 4, 7);
    put(&g, BLACK, 5, 7);
    put(&g, BLACK, 6, 7);
    expect(judge_black_move(&g, 7, 7, &rules, NULL) == MOVE_LEGAL,
           "默认关闭四四禁手：双四允许");
    strict = rules;
    strict.double_four = 1;
    strict.four_three = 0;
    strict.double_three = 0;
    expect(judge_black_move(&g, 7, 7, &strict, NULL) == MOVE_FORBIDDEN_DOUBLE_FOUR,
           "开启四四禁手：双四禁手");

    /* 9. 关掉三三禁手后，同一个三三位置应可落子 */
    game_init(&g);
    put(&g, BLACK, 5, 7);
    put(&g, BLACK, 6, 7);
    put(&g, BLACK, 7, 5);
    put(&g, BLACK, 7, 6);
    strict = rules;
    strict.double_three = 0;
    expect(judge_black_move(&g, 7, 7, &strict, NULL) == MOVE_LEGAL,
           "关闭三三禁手后：同一位置允许落子");

    /* 10. AI 对弈若干手，黑棋不能踩禁手 */
    {
        Rules all_on = rules_default();
        Game b;
        int turn = BLACK;
        int ok = 1;
        int i;

        all_on.double_four = 1;
        all_on.overline = 1;
        game_init(&b);
        for (i = 0; i < 40; i++) {
            int row = -1, col = -1;
            MoveResult res = MOVE_LEGAL;

            if (!ai_choose_move(&b, turn, &all_on, &row, &col)) {
                break;
            }
            if (apply_move(&b, row, col, turn, &all_on, &res) != 1) {
                ok = 0;
                break;
            }
            if (is_winning_move(&b, row, col, turn, res)) {
                break;
            }
            turn = opponent_of(turn);
        }
        expect(ok, "AI 对弈 40 手：黑棋没有走出禁手");
    }

    printf("---- 自测结束：%s ----\n",
           g_failures == 0 ? "全部通过" : "存在失败项");
    return g_failures == 0 ? 0 : 1;
}
#endif /* GOMOKU_SELFTEST */
