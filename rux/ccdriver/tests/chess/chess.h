#ifndef CHESS_H
#define CHESS_H

#define WHITE 1
#define BLACK -1
#define EMPTY 0
#define PAWN 1
#define KNIGHT 2
#define BISHOP 3
#define ROOK 4
#define QUEEN 5
#define KING 6

#define CASTLE_WK 1
#define CASTLE_WQ 2
#define CASTLE_BK 4
#define CASTLE_BQ 8

#define MF_EP 1
#define MF_CASTLE 2
#define MF_DOUBLE 4

#define MAX_MOVES 256
#define MAX_PLY 64

struct Move {
  int from;
  int to;
  int promo;
  int flags;
};

struct MoveList {
  struct Move moves[MAX_MOVES];
  int count;
};

struct Undo {
  int captured;
  int captured_sq;
  int castling;
  int ep;
  int halfmove;
};

struct Game {
  int board[128];
  int side;
  int castling;
  int ep;
  int halfmove;
  int fullmove;
  int king_pos[2];
};

struct PerftResult {
  long nodes;
  long captures;
  long ep_captures;
  long castles;
  long promotions;
  long checks;
  int depth;
};

struct PerftCase {
  const char *name;
  const char *fen;
  int depth;
  long expected;
};

int on_board(int sq);
int square_file(int sq);
int square_rank(int sq);
int make_square(int file, int rank);
int piece_color(int piece);
int piece_type(int piece);
int color_index(int side);
int opponent_side(int side);
int piece_from_char(int c);
char char_from_piece(int piece);
int parse_fen(struct Game *g, const char *fen);
void setup_startpos(struct Game *g);
void setup_empty(struct Game *g);
void clear_board(struct Game *g);
int king_square(struct Game *g, int side);
int square_attacked(struct Game *g, int sq, int by_side);
int is_in_check(struct Game *g, int side);
int is_square_empty(struct Game *g, int sq);
int count_pieces(struct Game *g, int side);
int count_piece_type(struct Game *g, int side, int type);
int material_score(struct Game *g);
void make_move(struct Game *g, struct Move *m, struct Undo *u);
void unmake_move(struct Game *g, struct Move *m, struct Undo *u);
void print_board(struct Game *g);
void board_to_fen(struct Game *g, char *buf, int cap);
void square_name(int sq, char *buf);
void move_to_text(struct Move *m, char *buf);
void move_to_uci(struct Move *m, char *buf);
int move_is_capture(struct Game *g, struct Move *m);
int move_is_promotion(struct Move *m);
int move_equal(struct Move *a, struct Move *b);
int find_legal_move(struct Game *g, int from, int to, int promo);
int parse_move_text(struct Game *g, const char *text, struct Move *out);
void generate_pseudo_moves(struct Game *g, struct MoveList *ml);
void generate_legal_moves(struct Game *g, struct MoveList *ml);
void generate_pawn_moves(struct Game *g, struct MoveList *ml);
void generate_knight_moves(struct Game *g, struct MoveList *ml);
void generate_slider_moves(struct Game *g, struct MoveList *ml);
void generate_king_moves(struct Game *g, struct MoveList *ml);
void generate_castling_moves(struct Game *g, struct MoveList *ml);
int legal_move_count(struct Game *g);
long perft(struct Game *g, int depth);
void perft_stats(struct Game *g, int depth, struct PerftResult *result);
long perft_divide(struct Game *g, int depth, int print_lines);
long perft_divide_filter(struct Game *g, int depth, const char *from_to);
int perft_verify(struct Game *g, int depth, long expected);
void perft_report_case(struct PerftCase *pc);
int run_perft_suite(int full);
int run_rule_checks(void);
int run_fen_checks(void);
int run_movegen_checks(void);
int run_castling_suite(void);
int run_ep_suite(void);
int run_promotion_suite(void);
long count_leaf_moves(struct Game *g, int depth);
void print_position_info(struct Game *g, const char *name);
int verify_fen_roundtrip(struct Game *g);
int validate_game_state(struct Game *g);
int run_validation_suite(void);
void get_perft_cases(struct PerftCase *cases, int *count);
void print_perft_cases(struct PerftCase *cases, int count);

#endif
