#include "chess.h"

static void add_move(struct MoveList *ml, int from, int to, int promo, int flags) {
  if (ml->count >= MAX_MOVES) return;
  struct Move *m = &ml->moves[ml->count];
  m->from = from;
  m->to = to;
  m->promo = promo;
  m->flags = flags;
  ml->count++;
}

static void add_pawn_dest(struct MoveList *ml, int from, int to, int flags,
                          int side) {
  int promo_rank = side == WHITE ? 7 : 0;
  if (square_rank(to) == promo_rank) {
    add_move(ml, from, to, QUEEN, flags);
    add_move(ml, from, to, ROOK, flags);
    add_move(ml, from, to, BISHOP, flags);
    add_move(ml, from, to, KNIGHT, flags);
  } else {
    add_move(ml, from, to, 0, flags);
  }
}

void generate_pawn_moves(struct Game *g, struct MoveList *ml) {
  int side = g->side;
  int dir = side * 16;
  int start_rank = side == WHITE ? 1 : 6;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    if (!on_board(sq)) continue;
    if (g->board[sq] != side * PAWN) continue;
    int rank = square_rank(sq);
    int one = sq + dir;
    if (on_board(one) && g->board[one] == EMPTY) {
      add_pawn_dest(ml, sq, one, 0, side);
      if (rank == start_rank) {
        int two = sq + dir * 2;
        if (on_board(two) && g->board[two] == EMPTY) {
          add_move(ml, sq, two, 0, MF_DOUBLE);
        }
      }
    }
    int df;
    for (df = -1; df <= 1; df += 2) {
      int to = sq + dir + df;
      if (!on_board(to)) continue;
      int pc = g->board[to];
      if (pc != EMPTY) {
        if (piece_color(pc) != side && piece_type(pc) != KING) {
          add_pawn_dest(ml, sq, to, 0, side);
        }
      } else if (g->ep == to) {
        add_move(ml, sq, to, 0, MF_EP);
      }
    }
  }
}

static const int knight_offsets[8] = {
  -33, -31, -18, -14, 14, 18, 31, 33
};

void generate_knight_moves(struct Game *g, struct MoveList *ml) {
  int side = g->side;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    if (!on_board(sq)) continue;
    if (g->board[sq] != side * KNIGHT) continue;
    int i;
    for (i = 0; i < 8; i++) {
      int to = sq + knight_offsets[i];
      if (!on_board(to)) continue;
      int pc = g->board[to];
      if (pc == EMPTY) {
        add_move(ml, sq, to, 0, 0);
      } else if (piece_color(pc) != side && piece_type(pc) != KING) {
        add_move(ml, sq, to, 0, 0);
      }
    }
  }
}

static const int bishop_offsets[4] = { -17, -15, 15, 17 };
static const int rook_offsets[4] = { -16, -1, 1, 16 };

static void slide_piece(struct Game *g, struct MoveList *ml, int sq,
                        const int *offsets, int noff) {
  int side = g->side;
  int i;
  for (i = 0; i < noff; i++) {
    int d = offsets[i];
    int to = sq + d;
    while (on_board(to)) {
      int pc = g->board[to];
      if (pc == EMPTY) {
        add_move(ml, sq, to, 0, 0);
      } else {
        if (piece_color(pc) != side && piece_type(pc) != KING) {
          add_move(ml, sq, to, 0, 0);
        }
        break;
      }
      to += d;
    }
  }
}

void generate_slider_moves(struct Game *g, struct MoveList *ml) {
  int side = g->side;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    if (!on_board(sq)) continue;
    int pc = g->board[sq];
    if (pc == side * BISHOP) {
      slide_piece(g, ml, sq, bishop_offsets, 4);
    } else if (pc == side * ROOK) {
      slide_piece(g, ml, sq, rook_offsets, 4);
    } else if (pc == side * QUEEN) {
      slide_piece(g, ml, sq, bishop_offsets, 4);
      slide_piece(g, ml, sq, rook_offsets, 4);
    }
  }
}

static const int king_offsets[8] = {
  -17, -16, -15, -1, 1, 15, 16, 17
};

void generate_castling_moves(struct Game *g, struct MoveList *ml) {
  int side = g->side;
  int opp = opponent_side(side);
  if (side == WHITE) {
    int ks = 4;
    if (g->king_pos[0] == ks && g->board[ks] == WHITE * KING) {
      if ((g->castling & CASTLE_WK) != 0 &&
          g->board[5] == EMPTY && g->board[6] == EMPTY &&
          g->board[7] == WHITE * ROOK) {
        if (!square_attacked(g, 4, opp) && !square_attacked(g, 5, opp) &&
            !square_attacked(g, 6, opp)) {
          add_move(ml, 4, 6, 0, MF_CASTLE);
        }
      }
      if ((g->castling & CASTLE_WQ) != 0 &&
          g->board[3] == EMPTY && g->board[2] == EMPTY &&
          g->board[1] == EMPTY && g->board[0] == WHITE * ROOK) {
        if (!square_attacked(g, 4, opp) && !square_attacked(g, 3, opp) &&
            !square_attacked(g, 2, opp)) {
          add_move(ml, 4, 2, 0, MF_CASTLE);
        }
      }
    }
  } else {
    int ks = 116;
    if (g->king_pos[1] == ks && g->board[ks] == BLACK * KING) {
      if ((g->castling & CASTLE_BK) != 0 &&
          g->board[117] == EMPTY && g->board[118] == EMPTY &&
          g->board[119] == BLACK * ROOK) {
        if (!square_attacked(g, 116, opp) && !square_attacked(g, 117, opp) &&
            !square_attacked(g, 118, opp)) {
          add_move(ml, 116, 118, 0, MF_CASTLE);
        }
      }
      if ((g->castling & CASTLE_BQ) != 0 &&
          g->board[115] == EMPTY && g->board[114] == EMPTY &&
          g->board[113] == EMPTY && g->board[112] == BLACK * ROOK) {
        if (!square_attacked(g, 116, opp) && !square_attacked(g, 115, opp) &&
            !square_attacked(g, 114, opp)) {
          add_move(ml, 116, 114, 0, MF_CASTLE);
        }
      }
    }
  }
}

void generate_king_moves(struct Game *g, struct MoveList *ml) {
  int side = g->side;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    if (!on_board(sq)) continue;
    if (g->board[sq] != side * KING) continue;
    int i;
    for (i = 0; i < 8; i++) {
      int to = sq + king_offsets[i];
      if (!on_board(to)) continue;
      int pc = g->board[to];
      if (pc == EMPTY) {
        add_move(ml, sq, to, 0, 0);
      } else if (piece_color(pc) != side && piece_type(pc) != KING) {
        add_move(ml, sq, to, 0, 0);
      }
    }
  }
  generate_castling_moves(g, ml);
}

void generate_pseudo_moves(struct Game *g, struct MoveList *ml) {
  ml->count = 0;
  generate_pawn_moves(g, ml);
  generate_knight_moves(g, ml);
  generate_slider_moves(g, ml);
  generate_king_moves(g, ml);
}

void generate_legal_moves(struct Game *g, struct MoveList *ml) {
  struct MoveList pseudo;
  generate_pseudo_moves(g, &pseudo);
  ml->count = 0;
  int mover = g->side;
  int i;
  for (i = 0; i < pseudo.count; i++) {
    struct Move m = pseudo.moves[i];
    struct Undo u;
    make_move(g, &m, &u);
    int bad = is_in_check(g, mover);
    unmake_move(g, &m, &u);
    if (bad == 0) {
      if (ml->count < MAX_MOVES) {
        ml->moves[ml->count] = m;
        ml->count++;
      }
    }
  }
}

int legal_move_count(struct Game *g) {
  struct MoveList ml;
  generate_legal_moves(g, &ml);
  return ml.count;
}
