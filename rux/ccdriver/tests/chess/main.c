#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chess.h"

static int play_moves(struct Game *g, const char **moves, int count) {
  int i;
  for (i = 0; i < count; i++) {
    struct Move m;
    if (parse_move_text(g, moves[i], &m) == 0) {
      printf("move %s FAIL at ply %d\n", moves[i], i);
      return 0;
    }
    struct Undo u;
    make_move(g, &m, &u);
  }
  return 1;
}

static int opening_checks(void) {
  const char *line[12];
  line[0] = "e2e4";
  line[1] = "e7e5";
  line[2] = "g1f3";
  line[3] = "b8c6";
  line[4] = "f1b5";
  line[5] = "a7a6";
  line[6] = "b5a4";
  line[7] = "g8f6";
  line[8] = "e1g1";
  line[9] = "f8e7";
  line[10] = "f1e1";
  line[11] = "b7b5";
  struct Game g;
  setup_startpos(&g);
  int ok = play_moves(&g, line, 12);
  if (ok == 1) {
    struct MoveList ml;
    generate_legal_moves(&g, &ml);
    printf("opening legal=%d material=%d half=%d full=%d\n",
           ml.count, material_score(&g), g.halfmove, g.fullmove);
    if (validate_game_state(&g) == 0) ok = 0;
    if (verify_fen_roundtrip(&g) == 0) ok = 0;
  }
  printf("opening checks %s\n", ok ? "ok" : "FAIL");
  return ok;
}

static int divide_checks(void) {
  struct Game g;
  setup_startpos(&g);
  printf("divide startpos depth2:\n");
  long total = perft_divide(&g, 2, 1);
  printf("divide sum %ld\n", total);
  int ok = total == 400;
  if (ok == 0) printf("divide FAIL\n");
  return ok;
}

static void print_all_boards(void) {
  struct Game g;
  setup_startpos(&g);
  printf("startpos:\n");
  print_board(&g);
  parse_fen(&g, "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
  printf("kiwipete:\n");
  print_board(&g);
}

static int parse_custom_fen(const char *fen) {
  struct Game g;
  if (parse_fen(&g, fen) == 0) {
    printf("custom fen parse FAIL\n");
    return 0;
  }
  print_position_info(&g, "custom");
  printf("custom legal=%d perft2=%ld\n", legal_move_count(&g), perft(&g, 2));
  return 1;
}

int main(int argc, char **argv) {
  if (argc > 1) {
    char buf[256];
    if (strcmp(argv[1], "--fen") == 0 && argc > 2) {
      return parse_custom_fen(argv[2]) ? 0 : 1;
    }
    int i;
    for (i = 0; i < argc - 1 && i < 200; i++) {
      buf[i] = argv[1][i];
    }
    if (argv[1][0] != '-') {
      return parse_custom_fen(argv[1]) ? 0 : 1;
    }
  }
  printf("chess move generator and perft\n");
  run_validation_suite();
  int opening_ok = opening_checks();
  int divide_ok = divide_checks();
  print_all_boards();
  struct PerftCase cases[8];
  int count = 0;
  get_perft_cases(cases, &count);
  print_perft_cases(cases, count);
  int ok = opening_ok + divide_ok;
  int i;
  for (i = 0; i < count; i++) {
    struct Game g;
    if (parse_fen(&g, cases[i].fen) == 0) {
      printf("case %s parse FAIL\n", cases[i].name);
      continue;
    }
    long got = perft(&g, cases[i].depth);
    int pass = got == cases[i].expected;
    if (pass == 1) ok++;
    printf("perft %-12s depth=%d nodes=%ld expected=%ld %s\n",
           cases[i].name, cases[i].depth, got, cases[i].expected,
           pass ? "ok" : "FAIL");
  }
  int total = count + 2;
  printf("perft result %d/%d\n", ok, total);
  if (ok != total) return 1;
  return 0;
}
