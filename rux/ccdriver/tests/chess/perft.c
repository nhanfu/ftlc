#include <stdio.h>
#include "chess.h"

long perft(struct Game *g, int depth) {
  if (depth <= 0) return 1;
  struct MoveList ml;
  generate_legal_moves(g, &ml);
  if (depth == 1) return ml.count;
  long nodes = 0;
  int i;
  for (i = 0; i < ml.count; i++) {
    struct Undo u;
    make_move(g, &ml.moves[i], &u);
    nodes += perft(g, depth - 1);
    unmake_move(g, &ml.moves[i], &u);
  }
  return nodes;
}

long count_leaf_moves(struct Game *g, int depth) {
  return perft(g, depth);
}

static void add_move_stats(struct Game *g, struct Move *m, struct PerftResult *res) {
  if (move_is_capture(g, m) == 1) res->captures++;
  if ((m->flags & MF_EP) != 0) res->ep_captures++;
  if ((m->flags & MF_CASTLE) != 0) res->castles++;
  if (m->promo != 0) res->promotions++;
}

void perft_stats(struct Game *g, int depth, struct PerftResult *res) {
  if (depth <= 0) {
    res->nodes++;
    return;
  }
  struct MoveList ml;
  generate_legal_moves(g, &ml);
  if (depth == 1) {
    int i;
    res->nodes += ml.count;
    for (i = 0; i < ml.count; i++) {
      add_move_stats(g, &ml.moves[i], res);
    }
    return;
  }
  int i;
  for (i = 0; i < ml.count; i++) {
    struct Undo u;
    struct Move m = ml.moves[i];
    make_move(g, &m, &u);
    perft_stats(g, depth - 1, res);
    unmake_move(g, &m, &u);
  }
}

long perft_divide(struct Game *g, int depth, int print_lines) {
  if (depth <= 0) return 1;
  struct MoveList ml;
  generate_legal_moves(g, &ml);
  long total = 0;
  int i;
  for (i = 0; i < ml.count; i++) {
    struct Move m = ml.moves[i];
    struct Undo u;
    make_move(g, &m, &u);
    long sub = perft(g, depth - 1);
    unmake_move(g, &m, &u);
    total += sub;
    if (print_lines == 1) {
      char text[16];
      move_to_text(&m, text);
      printf("%s %ld\n", text, sub);
    }
  }
  if (print_lines == 1) printf("divide total %ld moves %d\n", total, ml.count);
  return total;
}

long perft_divide_filter(struct Game *g, int depth, const char *from_to) {
  struct MoveList ml;
  generate_legal_moves(g, &ml);
  long total = 0;
  int i;
  for (i = 0; i < ml.count; i++) {
    char text[16];
    move_to_text(&ml.moves[i], text);
    int match = 1;
    int j;
    for (j = 0; j < 4; j++) {
      if (text[j] != from_to[j]) match = 0;
    }
    if (match == 0) continue;
    struct Undo u;
    make_move(g, &ml.moves[i], &u);
    total += perft(g, depth - 1);
    unmake_move(g, &ml.moves[i], &u);
  }
  return total;
}

int perft_verify(struct Game *g, int depth, long expected) {
  long got = perft(g, depth);
  int ok = got == expected;
  printf("verify depth=%d got=%ld expected=%ld %s\n",
         depth, got, expected, ok ? "ok" : "FAIL");
  return ok;
}

void print_position_info(struct Game *g, const char *name) {
  printf("position %s side=%s castling=%d ep=%d material=%d\n",
         name, g->side == WHITE ? "white" : "black",
         g->castling, g->ep, material_score(g));
  printf("pieces white=%d black=%d pawns=%d,%d knights=%d,%d\n",
         count_pieces(g, WHITE), count_pieces(g, BLACK),
         count_piece_type(g, WHITE, PAWN), count_piece_type(g, BLACK, PAWN),
         count_piece_type(g, WHITE, KNIGHT), count_piece_type(g, BLACK, KNIGHT));
}

void get_perft_cases(struct PerftCase *cases, int *count) {
  int n = 0;
  cases[n].name = "startpos";
  cases[n].fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
  cases[n].depth = 4;
  cases[n].expected = 197281;
  n++;
  cases[n].name = "kiwipete";
  cases[n].fen = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
  cases[n].depth = 3;
  cases[n].expected = 97862;
  n++;
  cases[n].name = "endgame3";
  cases[n].fen = "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1";
  cases[n].depth = 4;
  cases[n].expected = 43238;
  n++;
  cases[n].name = "promotions4";
  cases[n].fen = "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1";
  cases[n].depth = 3;
  cases[n].expected = 9467;
  n++;
  cases[n].name = "talkchess5";
  cases[n].fen = "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8";
  cases[n].depth = 3;
  cases[n].expected = 62379;
  n++;
  cases[n].name = "talkchess6";
  cases[n].fen = "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10";
  cases[n].depth = 3;
  cases[n].expected = 89890;
  n++;
  *count = n;
}

void print_perft_cases(struct PerftCase *cases, int count) {
  int i;
  for (i = 0; i < count; i++) {
    printf("case %d %s depth=%d expected=%ld\n",
           i, cases[i].name, cases[i].depth, cases[i].expected);
  }
}

void perft_report_case(struct PerftCase *pc) {
  struct Game g;
  if (parse_fen(&g, pc->fen) == 0) {
    printf("case %s parse FAIL\n", pc->name);
    return;
  }
  if (validate_game_state(&g) == 0) {
    printf("case %s validate FAIL\n", pc->name);
    return;
  }
  long nodes = perft(&g, pc->depth);
  int ok = nodes == pc->expected;
  printf("case %-12s depth=%d nodes=%ld expected=%ld %s legal=%d\n",
         pc->name, pc->depth, nodes, pc->expected,
         ok ? "ok" : "FAIL", legal_move_count(&g));
  struct PerftResult res;
  res.nodes = 0;
  res.captures = 0;
  res.ep_captures = 0;
  res.castles = 0;
  res.promotions = 0;
  res.checks = 0;
  res.depth = 2;
  if (pc->depth >= 2) {
    perft_stats(&g, 2, &res);
    printf("  stats2 nodes=%ld captures=%ld ep=%ld castles=%ld promotions=%ld\n",
           res.nodes, res.captures, res.ep_captures, res.castles, res.promotions);
  }
}

int run_perft_suite(int full) {
  struct PerftCase cases[8];
  int n = 0;
  get_perft_cases(cases, &n);
  int ok = 0;
  int i;
  for (i = 0; i < n; i++) {
    if (full == 0) {
      cases[i].depth = 2;
      struct Game g;
      if (parse_fen(&g, cases[i].fen) == 1) {
        long got = perft(&g, 2);
        int good = got == cases[i].expected / (cases[i].depth == 2 ? 1 : 1);
        (void)good;
        printf("case2 %-12s nodes=%ld legal=%d\n",
               cases[i].name, got, legal_move_count(&g));
      }
    } else {
      struct Game g;
      if (parse_fen(&g, cases[i].fen) == 0) {
        printf("case %s parse FAIL\n", cases[i].name);
        continue;
      }
      long nodes = perft(&g, cases[i].depth);
      int pass = nodes == cases[i].expected;
      if (pass == 1) ok++;
      printf("case %-12s depth=%d nodes=%ld expected=%ld %s\n",
             cases[i].name, cases[i].depth, nodes, cases[i].expected,
             pass ? "ok" : "FAIL");
    }
  }
  if (full == 1) {
    printf("perft suite %d/%d\n", ok, n);
    return ok == n;
  }
  return 1;
}

int run_fen_checks(void) {
  struct Game g;
  int ok = 1;
  if (parse_fen(&g, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1") == 0) ok = 0;
  if (validate_game_state(&g) == 0) ok = 0;
  if (g.ep != -1) ok = 0;
  if (g.castling != 15) ok = 0;
  if (g.side != WHITE) ok = 0;
  if (g.fullmove != 1) ok = 0;
  if (verify_fen_roundtrip(&g) == 0) ok = 0;
  if (parse_fen(&g, "4k3/8/8/8/8/8/8/4K3 w - - 0 1") == 0) ok = 0;
  if (validate_game_state(&g) == 0) ok = 0;
  if (g.castling != 0) ok = 0;
  if (verify_fen_roundtrip(&g) == 0) ok = 0;
  if (parse_fen(&g, "8/8/8/3pP3/8/8/8/4K2k w - d6 0 1") == 0) ok = 0;
  if (g.ep < 0) ok = 0;
  if (verify_fen_roundtrip(&g) == 0) ok = 0;
  if (parse_fen(&g, "bad fen") != 0) ok = 0;
  printf("fen checks %s\n", ok ? "ok" : "FAIL");
  return ok;
}

int run_movegen_checks(void) {
  struct Game g;
  setup_startpos(&g);
  int ok = 1;
  if (legal_move_count(&g) != 20) ok = 0;
  if (perft(&g, 1) != 20) ok = 0;
  if (perft(&g, 2) != 400) ok = 0;
  if (perft(&g, 3) != 8902) ok = 0;
  struct MoveList ml;
  generate_legal_moves(&g, &ml);
  int pawn_moves = 0;
  int knight_moves = 0;
  int i;
  for (i = 0; i < ml.count; i++) {
    int from = ml.moves[i].from;
    int t = piece_type(g.board[from]);
    if (t == PAWN) pawn_moves++;
    if (t == KNIGHT) knight_moves++;
  }
  if (pawn_moves != 16) ok = 0;
  if (knight_moves != 4) ok = 0;
  if (is_in_check(&g, WHITE) != 0) ok = 0;
  if (is_in_check(&g, BLACK) != 0) ok = 0;
  if (find_legal_move(&g, 20, 36, 0) != 1) ok = 0;
  if (find_legal_move(&g, 20, 52, 0) != 1) ok = 0;
  if (find_legal_move(&g, 20, 68, 0) != 0) ok = 0;
  printf("movegen checks %s\n", ok ? "ok" : "FAIL");
  return ok;
}

int run_castling_suite(void) {
  struct Game g;
  int ok = 1;
  if (parse_fen(&g, "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1") == 0) ok = 0;
  if (find_legal_move(&g, 4, 6, 0) != 1) ok = 0;
  if (find_legal_move(&g, 4, 2, 0) != 1) ok = 0;
  struct Move m;
  m.from = 4;
  m.to = 6;
  m.promo = 0;
  m.flags = MF_CASTLE;
  struct Undo u;
  make_move(&g, &m, &u);
  if (g.board[6] != WHITE * KING) ok = 0;
  if (g.board[5] != WHITE * ROOK) ok = 0;
  if (g.board[7] != EMPTY) ok = 0;
  if (g.board[4] != EMPTY) ok = 0;
  if ((g.castling & CASTLE_WK) != 0) ok = 0;
  if ((g.castling & CASTLE_WQ) != 0) ok = 0;
  unmake_move(&g, &m, &u);
  if (g.board[4] != WHITE * KING) ok = 0;
  if (g.board[7] != WHITE * ROOK) ok = 0;
  if (g.board[5] != EMPTY) ok = 0;
  if (g.castling != 15) ok = 0;
  if (parse_fen(&g, "r3k2r/8/8/8/8/8/8/R3K1NR w KQkq - 0 1") == 0) ok = 0;
  if (find_legal_move(&g, 4, 6, 0) != 0) ok = 0;
  if (parse_fen(&g, "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1") == 0) ok = 0;
  if (find_legal_move(&g, 116, 118, 0) != 1) ok = 0;
  if (find_legal_move(&g, 116, 114, 0) != 1) ok = 0;
  if (parse_fen(&g, "4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1") == 0) ok = 0;
  if (find_legal_move(&g, 4, 6, 0) != 1) ok = 0;
  printf("castling checks %s\n", ok ? "ok" : "FAIL");
  return ok;
}

int run_ep_suite(void) {
  struct Game g;
  int ok = 1;
  if (parse_fen(&g, "4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1") == 0) ok = 0;
  int from = make_square(4, 4);
  int to = make_square(3, 5);
  if (find_legal_move(&g, from, to, 0) != 1) ok = 0;
  if (g.board[make_square(3, 4)] != BLACK * PAWN) ok = 0;
  struct MoveList ml;
  generate_legal_moves(&g, &ml);
  struct Move mv;
  int found = 0;
  int i;
  for (i = 0; i < ml.count; i++) {
    if (ml.moves[i].from == from && ml.moves[i].to == to) {
      mv = ml.moves[i];
      found = 1;
    }
  }
  if (found == 0) ok = 0;
  if ((mv.flags & MF_EP) == 0) ok = 0;
  struct Undo u;
  make_move(&g, &mv, &u);
  if (g.board[to] != WHITE * PAWN) ok = 0;
  if (g.board[make_square(3, 4)] != EMPTY) ok = 0;
  if (g.board[from] != EMPTY) ok = 0;
  unmake_move(&g, &mv, &u);
  if (g.board[from] != WHITE * PAWN) ok = 0;
  if (g.board[make_square(3, 4)] != BLACK * PAWN) ok = 0;
  if (parse_fen(&g, "4k3/8/8/K2pP2r/8/8/8/8 w - d6 0 1") == 0) ok = 0;
  if (find_legal_move(&g, from, to, 0) != 0) ok = 0;
  printf("ep checks %s\n", ok ? "ok" : "FAIL");
  return ok;
}

int run_promotion_suite(void) {
  struct Game g;
  int ok = 1;
  if (parse_fen(&g, "4k3/P7/8/8/8/8/8/4K3 w - - 0 1") == 0) ok = 0;
  int from = make_square(0, 6);
  int to = make_square(0, 7);
  if (find_legal_move(&g, from, to, QUEEN) != 1) ok = 0;
  if (find_legal_move(&g, from, to, ROOK) != 1) ok = 0;
  if (find_legal_move(&g, from, to, BISHOP) != 1) ok = 0;
  if (find_legal_move(&g, from, to, KNIGHT) != 1) ok = 0;
  struct Move m;
  m.from = from;
  m.to = to;
  m.promo = QUEEN;
  m.flags = 0;
  struct Undo u;
  make_move(&g, &m, &u);
  if (g.board[to] != WHITE * QUEEN) ok = 0;
  if (g.board[from] != EMPTY) ok = 0;
  unmake_move(&g, &m, &u);
  if (g.board[to] != EMPTY) ok = 0;
  if (g.board[from] != WHITE * PAWN) ok = 0;
  struct MoveList ml;
  generate_legal_moves(&g, &ml);
  int promos = 0;
  int i;
  for (i = 0; i < ml.count; i++) {
    if (ml.moves[i].from == from && ml.moves[i].to == to) promos++;
  }
  if (promos != 4) ok = 0;
  printf("promotion checks %s\n", ok ? "ok" : "FAIL");
  return ok;
}

int run_rule_checks(void) {
  struct Game g;
  int ok = 1;
  if (parse_fen(&g, "7k/6Q1/6K1/8/8/8/8/8 b - - 0 1") == 0) ok = 0;
  if (is_in_check(&g, BLACK) != 1) ok = 0;
  if (legal_move_count(&g) != 0) ok = 0;
  if (parse_fen(&g, "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1") == 0) ok = 0;
  if (is_in_check(&g, BLACK) != 0) ok = 0;
  if (legal_move_count(&g) != 0) ok = 0;
  printf("rule checks %s\n", ok ? "ok" : "FAIL");
  return ok;
}

int run_validation_suite(void) {
  int ok = 1;
  int a = run_fen_checks();
  int b = run_movegen_checks();
  int c = run_castling_suite();
  int d = run_ep_suite();
  int e = run_promotion_suite();
  int f = run_rule_checks();
  if (a + b + c + d + e + f != 6) ok = 0;
  printf("validation suite %s\n", ok ? "ok" : "FAIL");
  return ok;
}
