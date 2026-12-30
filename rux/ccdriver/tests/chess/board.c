#include <stdio.h>
#include <string.h>
#include "chess.h"

int on_board(int sq) {
  return (sq & 0x88) == 0;
}

int square_file(int sq) {
  return sq & 7;
}

int square_rank(int sq) {
  return (sq >> 4) & 7;
}

int make_square(int file, int rank) {
  return rank * 16 + file;
}

int piece_color(int piece) {
  if (piece > 0) return WHITE;
  if (piece < 0) return BLACK;
  return 0;
}

int piece_type(int piece) {
  if (piece < 0) return -piece;
  return piece;
}

int color_index(int side) {
  if (side == WHITE) return 0;
  return 1;
}

int opponent_side(int side) {
  if (side == WHITE) return BLACK;
  return WHITE;
}

int piece_from_char(int c) {
  int color = WHITE;
  if (c >= 'a' && c <= 'z') {
    color = BLACK;
    c = c - 'a' + 'A';
  }
  if (c == 'P') return PAWN * color;
  if (c == 'N') return KNIGHT * color;
  if (c == 'B') return BISHOP * color;
  if (c == 'R') return ROOK * color;
  if (c == 'Q') return QUEEN * color;
  if (c == 'K') return KING * color;
  return EMPTY;
}

char char_from_piece(int piece) {
  int t = piece_type(piece);
  char c = '?';
  if (t == PAWN) c = 'P';
  else if (t == KNIGHT) c = 'N';
  else if (t == BISHOP) c = 'B';
  else if (t == ROOK) c = 'R';
  else if (t == QUEEN) c = 'Q';
  else if (t == KING) c = 'K';
  else c = '.';
  if (piece < 0 && c != '.') {
    c = c - 'A' + 'a';
  }
  return c;
}

void clear_board(struct Game *g) {
  int i;
  for (i = 0; i < 128; i++) g->board[i] = EMPTY;
  g->side = WHITE;
  g->castling = 0;
  g->ep = -1;
  g->halfmove = 0;
  g->fullmove = 1;
  g->king_pos[0] = -1;
  g->king_pos[1] = -1;
}

void setup_empty(struct Game *g) {
  clear_board(g);
}

void setup_startpos(struct Game *g) {
  clear_board(g);
  const char *start = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
  parse_fen(g, start);
}

static const char *skip_spaces(const char *p) {
  while (*p == ' ' || *p == '\t') p++;
  return p;
}

static int parse_dec(const char **pp) {
  const char *p = *pp;
  int v = 0;
  int digits = 0;
  while (*p >= '0' && *p <= '9') {
    v = v * 10 + (*p - '0');
    p++;
    digits++;
  }
  *pp = p;
  if (digits == 0) return -1;
  return v;
}

int parse_fen(struct Game *g, const char *fen) {
  clear_board(g);
  const char *p = fen;
  int rank = 7;
  int file = 0;
  while (*p && *p != ' ') {
    int c = *p;
    if (c == '/') {
      if (file != 8) return 0;
      rank--;
      file = 0;
      if (rank < 0) return 0;
      p++;
      continue;
    }
    if (c >= '1' && c <= '8') {
      file += c - '0';
      if (file > 8) return 0;
      p++;
      continue;
    }
    int piece = piece_from_char(c);
    if (piece == EMPTY) return 0;
    if (file >= 8 || rank < 0) return 0;
    int sq = make_square(file, rank);
    g->board[sq] = piece;
    if (piece_type(piece) == KING) {
      g->king_pos[color_index(piece_color(piece))] = sq;
    }
    file++;
    p++;
  }
  if (rank != 0 || file != 8) return 0;
  p = skip_spaces(p);
  if (*p == 'w') g->side = WHITE;
  else if (*p == 'b') g->side = BLACK;
  else return 0;
  p++;
  p = skip_spaces(p);
  g->castling = 0;
  if (*p == '-') {
    p++;
  } else {
    while (*p && *p != ' ') {
      if (*p == 'K') g->castling |= CASTLE_WK;
      else if (*p == 'Q') g->castling |= CASTLE_WQ;
      else if (*p == 'k') g->castling |= CASTLE_BK;
      else if (*p == 'q') g->castling |= CASTLE_BQ;
      else return 0;
      p++;
    }
  }
  p = skip_spaces(p);
  g->ep = -1;
  if (*p == '-') {
    p++;
  } else {
    if (*p < 'a' || *p > 'h') return 0;
    int ef = *p - 'a';
    p++;
    if (*p < '1' || *p > '8') return 0;
    int er = *p - '1';
    p++;
    g->ep = make_square(ef, er);
  }
  p = skip_spaces(p);
  int hm = parse_dec(&p);
  if (hm < 0) return 0;
  g->halfmove = hm;
  p = skip_spaces(p);
  int fm = parse_dec(&p);
  if (fm < 0) return 0;
  g->fullmove = fm;
  return 1;
}

void print_board(struct Game *g) {
  int rank;
  for (rank = 7; rank >= 0; rank--) {
    printf("%d ", rank + 1);
    int file;
    for (file = 0; file < 8; file++) {
      int sq = make_square(file, rank);
      putchar(char_from_piece(g->board[sq]));
      putchar(' ');
    }
    putchar('\n');
  }
  printf("  a b c d e f g h\n");
  printf("side=%s castling=%d ep=%d half=%d full=%d\n",
         g->side == WHITE ? "white" : "black",
         g->castling, g->ep, g->halfmove, g->fullmove);
}

void board_to_fen(struct Game *g, char *buf, int cap) {
  int pos = 0;
  int rank;
  for (rank = 7; rank >= 0; rank--) {
    int empty = 0;
    int file;
    for (file = 0; file < 8; file++) {
      int piece = g->board[make_square(file, rank)];
      if (piece == EMPTY) {
        empty++;
      } else {
        if (empty > 0) {
          if (pos < cap - 1) buf[pos++] = (char)('0' + empty);
          empty = 0;
        }
        if (pos < cap - 1) buf[pos++] = char_from_piece(piece);
      }
    }
    if (empty > 0 && pos < cap - 1) buf[pos++] = (char)('0' + empty);
    if (rank > 0 && pos < cap - 1) buf[pos++] = '/';
  }
  if (pos < cap - 1) buf[pos++] = ' ';
  if (pos < cap - 1) buf[pos++] = g->side == WHITE ? 'w' : 'b';
  if (pos < cap - 1) buf[pos++] = ' ';
  if (g->castling == 0) {
    if (pos < cap - 1) buf[pos++] = '-';
  } else {
    if (g->castling & CASTLE_WK) if (pos < cap - 1) buf[pos++] = 'K';
    if (g->castling & CASTLE_WQ) if (pos < cap - 1) buf[pos++] = 'Q';
    if (g->castling & CASTLE_BK) if (pos < cap - 1) buf[pos++] = 'k';
    if (g->castling & CASTLE_BQ) if (pos < cap - 1) buf[pos++] = 'q';
  }
  if (pos < cap - 1) buf[pos++] = ' ';
  if (g->ep < 0) {
    if (pos < cap - 1) buf[pos++] = '-';
  } else {
    if (pos < cap - 1) buf[pos++] = (char)('a' + square_file(g->ep));
    if (pos < cap - 1) buf[pos++] = (char)('1' + square_rank(g->ep));
  }
  if (pos < cap - 1) buf[pos++] = ' ';
  int hm = g->halfmove;
  char tmp[16];
  int tn = 0;
  if (hm == 0) tmp[tn++] = '0';
  while (hm > 0) {
    tmp[tn++] = (char)('0' + hm % 10);
    hm = hm / 10;
  }
  while (tn > 0 && pos < cap - 1) buf[pos++] = tmp[--tn];
  if (pos < cap - 1) buf[pos++] = ' ';
  int fm = g->fullmove;
  tn = 0;
  if (fm == 0) tmp[tn++] = '0';
  while (fm > 0) {
    tmp[tn++] = (char)('0' + fm % 10);
    fm = fm / 10;
  }
  while (tn > 0 && pos < cap - 1) buf[pos++] = tmp[--tn];
  buf[pos] = 0;
}

int king_square(struct Game *g, int side) {
  return g->king_pos[color_index(side)];
}

int square_attacked(struct Game *g, int sq, int by_side) {
  if (!on_board(sq)) return 1;
  int delta = by_side * 16;
  int p1 = sq - delta + 1;
  int p2 = sq - delta - 1;
  if (on_board(p1) && g->board[p1] == by_side * PAWN) return 1;
  if (on_board(p2) && g->board[p2] == by_side * PAWN) return 1;
  int knight_d[8];
  knight_d[0] = -33;
  knight_d[1] = -31;
  knight_d[2] = -18;
  knight_d[3] = -14;
  knight_d[4] = 14;
  knight_d[5] = 18;
  knight_d[6] = 31;
  knight_d[7] = 33;
  int i;
  for (i = 0; i < 8; i++) {
    int s = sq + knight_d[i];
    if (on_board(s) && g->board[s] == by_side * KNIGHT) return 1;
  }
  int king_d[8];
  king_d[0] = -17;
  king_d[1] = -16;
  king_d[2] = -15;
  king_d[3] = -1;
  king_d[4] = 1;
  king_d[5] = 15;
  king_d[6] = 16;
  king_d[7] = 17;
  for (i = 0; i < 8; i++) {
    int s = sq + king_d[i];
    if (on_board(s) && g->board[s] == by_side * KING) return 1;
  }
  int diag[4];
  diag[0] = -17;
  diag[1] = -15;
  diag[2] = 15;
  diag[3] = 17;
  for (i = 0; i < 4; i++) {
    int s = sq + diag[i];
    int d = diag[i];
    while (on_board(s)) {
      int pc = g->board[s];
      if (pc != EMPTY) {
        if (piece_color(pc) == by_side) {
          int pt = piece_type(pc);
          if (pt == BISHOP || pt == QUEEN) return 1;
        }
        break;
      }
      s += d;
    }
  }
  int orth[4];
  orth[0] = -16;
  orth[1] = -1;
  orth[2] = 1;
  orth[3] = 16;
  for (i = 0; i < 4; i++) {
    int s = sq + orth[i];
    int d = orth[i];
    while (on_board(s)) {
      int pc = g->board[s];
      if (pc != EMPTY) {
        if (piece_color(pc) == by_side) {
          int pt = piece_type(pc);
          if (pt == ROOK || pt == QUEEN) return 1;
        }
        break;
      }
      s += d;
    }
  }
  return 0;
}

int is_in_check(struct Game *g, int side) {
  int ks = king_square(g, side);
  if (ks < 0) return 1;
  return square_attacked(g, ks, opponent_side(side));
}

int is_square_empty(struct Game *g, int sq) {
  if (!on_board(sq)) return 0;
  return g->board[sq] == EMPTY;
}

int count_pieces(struct Game *g, int side) {
  int n = 0;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    if (!on_board(sq)) continue;
    if (piece_color(g->board[sq]) == side) n++;
  }
  return n;
}

int count_piece_type(struct Game *g, int side, int type) {
  int n = 0;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    if (!on_board(sq)) continue;
    int pc = g->board[sq];
    if (pc == side * type) n++;
  }
  return n;
}

int material_score(struct Game *g) {
  int score = 0;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    if (!on_board(sq)) continue;
    int pc = g->board[sq];
    if (pc == EMPTY) continue;
    int t = piece_type(pc);
    int v = 0;
    if (t == PAWN) v = 1;
    else if (t == KNIGHT) v = 3;
    else if (t == BISHOP) v = 3;
    else if (t == ROOK) v = 5;
    else if (t == QUEEN) v = 9;
    if (piece_color(pc) == WHITE) score += v;
    else score -= v;
  }
  return score;
}

void make_move(struct Game *g, struct Move *m, struct Undo *u) {
  int from = m->from;
  int to = m->to;
  int moving = g->board[from];
  int mover = piece_color(moving);
  int mtype = piece_type(moving);
  u->captured = EMPTY;
  u->captured_sq = -1;
  u->castling = g->castling;
  u->ep = g->ep;
  u->halfmove = g->halfmove;
  int is_ep = (m->flags & MF_EP) != 0;
  int is_castle = (m->flags & MF_CASTLE) != 0;
  int is_double = (m->flags & MF_DOUBLE) != 0;
  if (is_ep == 1) {
    int cap_sq = to - mover * 16;
    u->captured = g->board[cap_sq];
    u->captured_sq = cap_sq;
    g->board[cap_sq] = EMPTY;
    g->board[to] = moving;
    g->board[from] = EMPTY;
  } else if (is_castle == 1) {
    int rank_base = from & 0x70;
    int to_file = square_file(to);
    int rook_from = rank_base + (to_file == 6 ? 7 : 0);
    int rook_to = rank_base + (to_file == 6 ? 5 : 3);
    g->board[from] = EMPTY;
    g->board[to] = moving;
    g->board[rook_from] = EMPTY;
    g->board[rook_to] = mover * ROOK;
  } else {
    u->captured = g->board[to];
    if (u->captured != EMPTY) u->captured_sq = to;
    g->board[from] = EMPTY;
    if (m->promo != 0) {
      g->board[to] = m->promo * mover;
    } else {
      g->board[to] = moving;
    }
  }
  if (mtype == KING) {
    if (mover == WHITE) g->castling &= ~(CASTLE_WK | CASTLE_WQ);
    else g->castling &= ~(CASTLE_BK | CASTLE_BQ);
    g->king_pos[color_index(mover)] = to;
  }
  if (mtype == ROOK) {
    if (from == 7) g->castling &= ~CASTLE_WK;
    else if (from == 0) g->castling &= ~CASTLE_WQ;
    else if (from == 119) g->castling &= ~CASTLE_BK;
    else if (from == 112) g->castling &= ~CASTLE_BQ;
  }
  if (u->captured != EMPTY) {
    int cs = u->captured_sq;
    if (cs == 7) g->castling &= ~CASTLE_WK;
    else if (cs == 0) g->castling &= ~CASTLE_WQ;
    else if (cs == 119) g->castling &= ~CASTLE_BK;
    else if (cs == 112) g->castling &= ~CASTLE_BQ;
  }
  if (is_double == 1) {
    g->ep = (from + to) / 2;
  } else {
    g->ep = -1;
  }
  if (mtype == PAWN || u->captured != EMPTY) {
    g->halfmove = 0;
  } else {
    g->halfmove = g->halfmove + 1;
  }
  if (mover == BLACK) g->fullmove = g->fullmove + 1;
  g->side = -g->side;
}

void unmake_move(struct Game *g, struct Move *m, struct Undo *u) {
  int from = m->from;
  int to = m->to;
  int mover = -g->side;
  int piece = g->board[to];
  int ptype = piece_type(piece);
  int is_castle = (m->flags & MF_CASTLE) != 0;
  int is_ep = (m->flags & MF_EP) != 0;
  if (m->promo != 0) {
    g->board[from] = mover * PAWN;
  } else {
    g->board[from] = piece;
  }
  g->board[to] = EMPTY;
  if (is_castle == 1) {
    int rank_base = from & 0x70;
    int to_file = square_file(to);
    int rook_from = rank_base + (to_file == 6 ? 7 : 0);
    int rook_to = rank_base + (to_file == 6 ? 5 : 3);
    g->board[rook_from] = g->board[rook_to];
    g->board[rook_to] = EMPTY;
  }
  if (u->captured != EMPTY) {
    g->board[u->captured_sq] = u->captured;
  }
  g->castling = u->castling;
  g->ep = u->ep;
  g->halfmove = u->halfmove;
  if (mover == BLACK) g->fullmove = g->fullmove - 1;
  if (ptype == KING) {
    g->king_pos[color_index(mover)] = from;
  }
  g->side = mover;
}

void square_name(int sq, char *buf) {
  if (!on_board(sq)) {
    buf[0] = '-';
    buf[1] = 0;
    return;
  }
  buf[0] = (char)('a' + square_file(sq));
  buf[1] = (char)('1' + square_rank(sq));
  buf[2] = 0;
}

void move_to_text(struct Move *m, char *buf) {
  char a[4];
  char b[4];
  square_name(m->from, a);
  square_name(m->to, b);
  int p = 0;
  buf[p++] = a[0];
  buf[p++] = a[1];
  buf[p++] = b[0];
  buf[p++] = b[1];
  if (m->promo != 0) {
    char c = 'q';
    if (m->promo == ROOK) c = 'r';
    else if (m->promo == BISHOP) c = 'b';
    else if (m->promo == KNIGHT) c = 'n';
    buf[p++] = c;
  }
  buf[p] = 0;
}

void move_to_uci(struct Move *m, char *buf) {
  move_to_text(m, buf);
}

int move_is_capture(struct Game *g, struct Move *m) {
  if ((m->flags & MF_EP) != 0) return 1;
  return g->board[m->to] != EMPTY && piece_color(g->board[m->to]) != piece_color(g->board[m->from]);
}

int move_is_promotion(struct Move *m) {
  return m->promo != 0;
}

int move_equal(struct Move *a, struct Move *b) {
  if (a->from != b->from) return 0;
  if (a->to != b->to) return 0;
  if (a->promo != b->promo) return 0;
  return 1;
}

int parse_move_text(struct Game *g, const char *text, struct Move *out) {
  if (text[0] < 'a' || text[0] > 'h') return 0;
  if (text[1] < '1' || text[1] > '8') return 0;
  if (text[2] < 'a' || text[2] > 'h') return 0;
  if (text[3] < '1' || text[3] > '8') return 0;
  int from = make_square(text[0] - 'a', text[1] - '1');
  int to = make_square(text[2] - 'a', text[3] - '1');
  int promo = 0;
  if (text[4] == 'q') promo = QUEEN;
  else if (text[4] == 'r') promo = ROOK;
  else if (text[4] == 'b') promo = BISHOP;
  else if (text[4] == 'n') promo = KNIGHT;
  struct MoveList ml;
  generate_legal_moves(g, &ml);
  int i;
  for (i = 0; i < ml.count; i++) {
    if (ml.moves[i].from == from && ml.moves[i].to == to &&
        ml.moves[i].promo == promo) {
      *out = ml.moves[i];
      return 1;
    }
  }
  return 0;
}

int find_legal_move(struct Game *g, int from, int to, int promo) {
  struct MoveList ml;
  generate_legal_moves(g, &ml);
  int i;
  for (i = 0; i < ml.count; i++) {
    if (ml.moves[i].from == from && ml.moves[i].to == to &&
        ml.moves[i].promo == promo) {
      return 1;
    }
  }
  return 0;
}

int validate_game_state(struct Game *g) {
  if (g->side != WHITE && g->side != BLACK) return 0;
  if (g->king_pos[0] < 0 || g->king_pos[1] < 0) return 0;
  if (g->board[g->king_pos[0]] != WHITE * KING) return 0;
  if (g->board[g->king_pos[1]] != BLACK * KING) return 0;
  int sq;
  for (sq = 0; sq < 128; sq++) {
    int pc = g->board[sq];
    if (pc == EMPTY) continue;
    int t = piece_type(pc);
    if (t < PAWN || t > KING) return 0;
    if (on_board(sq) == 0) return 0;
  }
  return 1;
}

int verify_fen_roundtrip(struct Game *g) {
  char fen[256];
  board_to_fen(g, fen, 256);
  struct Game h;
  if (parse_fen(&h, fen) == 0) return 0;
  int i;
  for (i = 0; i < 128; i++) {
    if (g->board[i] != h.board[i]) return 0;
  }
  if (g->side != h.side) return 0;
  if (g->castling != h.castling) return 0;
  if (g->ep != h.ep) return 0;
  if (g->halfmove != h.halfmove) return 0;
  if (g->fullmove != h.fullmove) return 0;
  return 1;
}
