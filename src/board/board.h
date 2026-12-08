#pragma once
#include <stdint.h>

typedef enum
{
    PIECE_TYPE_BLACK,
    PIECE_TYPE_WHITE,
    PIECE_TYPE_PAWN,
    PIECE_TYPE_KNIGHT,
    PIECE_TYPE_BISHOP,
    PIECE_TYPE_ROOK,
    PIECE_TYPE_QUEEN,
    PIECE_TYPE_KING,
    PIECE_TYPE_N
} PieceType;

typedef struct
{
    // using LERF (little endian rank-file) mapping
    uint64_t pieces[PIECE_TYPE_N];
    uint64_t occupied;
    uint64_t empty;
} Board;

#define A_FILE        0x0101010101010101ULL
#define H_FILE        0x8080808080808080ULL
#define RANK_1        0x00000000000000FFULL
#define RANK_8        0xFF00000000000000ULL
#define DIAG_A1H8     0x8040201008040201ULL
#define DIAG_A8H1     0x0102040810204080ULL
#define WHITE_SQUARES 0x55AA55AA55AA55AAULL
#define BLACK_SQUARES 0xAA55AA55AA55AA55ULL

/* LERF mapping visualized in terms of indices
   8 |56|57|58|59|60|61|62|63
   7 |48|49|50|51|52|53|54|55
   6 |40|41|42|43|44|45|46|47
   5 |32|33|34|35|36|37|38|39
   4 |24|25|26|27|28|29|30|31
   3 |16|17|18|19|20|21|22|23
   2 | 8| 9|10|11|12|13|14|15
   1 | 0| 1| 2| 3| 4| 5| 6| 7
      a |b |c |d |e |f |g |h
*/
typedef enum
{ // LERF mapping
    SQ_A1, SQ_B1, SQ_C1, SQ_D1, SQ_E1, SQ_F1, SQ_G1, SQ_H1,
    SQ_A2, SQ_B2, SQ_C2, SQ_D2, SQ_E2, SQ_F2, SQ_G2, SQ_H2,
    SQ_A3, SQ_B3, SQ_C3, SQ_D3, SQ_E3, SQ_F3, SQ_G3, SQ_H3,
    SQ_A4, SQ_B4, SQ_C4, SQ_D4, SQ_E4, SQ_F4, SQ_G4, SQ_H4,
    SQ_A5, SQ_B5, SQ_C5, SQ_D5, SQ_E5, SQ_F5, SQ_G5, SQ_H5,
    SQ_A6, SQ_B6, SQ_C6, SQ_D6, SQ_E6, SQ_F6, SQ_G6, SQ_H6,
    SQ_A7, SQ_B7, SQ_C7, SQ_D7, SQ_E7, SQ_F7, SQ_G7, SQ_H7,
    SQ_A8, SQ_B8, SQ_C8, SQ_D8, SQ_E8, SQ_F8, SQ_G8, SQ_H8, SQ_N
} Squares;

void load_fen(Board* board, const char* fen_str);


static inline uint64_t board_north(uint64_t index)      { return index + 1; }
static inline uint64_t board_north_east(uint64_t index) { return index + 9; }
static inline uint64_t board_east(uint64_t index)       { return index + 8; }
static inline uint64_t board_south_east(uint64_t index) { return index + 7; }
static inline uint64_t board_south(uint64_t index)      { return index - 1; }
static inline uint64_t board_south_west(uint64_t index) { return index - 9; }
static inline uint64_t board_west(uint64_t index)       { return index - 8; }
static inline uint64_t board_north_west(uint64_t index) { return index - 7; }


static inline uint64_t board_get_piece_bb(Board* board, PieceType type) { return board->pieces[type]; }

static inline uint64_t board_get_pawns(Board* board)         { return board->pieces[PIECE_TYPE_PAWN]; }
static inline uint64_t board_get_white_pawns(Board* board)   { return board->pieces[PIECE_TYPE_PAWN] & board->pieces[PIECE_TYPE_WHITE]; }
static inline uint64_t board_get_black_pawns(Board* board)   { return board->pieces[PIECE_TYPE_PAWN] & board->pieces[PIECE_TYPE_BLACK]; }

static inline uint64_t board_get_knights(Board* board)       { return board->pieces[PIECE_TYPE_KNIGHT]; }
static inline uint64_t board_get_white_knights(Board* board) { return board->pieces[PIECE_TYPE_KNIGHT] & board->pieces[PIECE_TYPE_WHITE]; }
static inline uint64_t board_get_black_knights(Board* board) { return board->pieces[PIECE_TYPE_KNIGHT] & board->pieces[PIECE_TYPE_BLACK]; }

static inline uint64_t board_get_bishops(Board* board)       { return board->pieces[PIECE_TYPE_BISHOP]; }
static inline uint64_t board_get_white_bishops(Board* board) { return board->pieces[PIECE_TYPE_BISHOP] & board->pieces[PIECE_TYPE_WHITE]; }
static inline uint64_t board_get_black_bishops(Board* board) { return board->pieces[PIECE_TYPE_BISHOP] & board->pieces[PIECE_TYPE_BLACK]; }

static inline uint64_t board_get_rooks(Board* board)         { return board->pieces[PIECE_TYPE_ROOK]; }
static inline uint64_t board_get_white_rooks(Board* board)   { return board->pieces[PIECE_TYPE_ROOK] & board->pieces[PIECE_TYPE_WHITE]; }
static inline uint64_t board_get_black_rooks(Board* board)   { return board->pieces[PIECE_TYPE_ROOK] & board->pieces[PIECE_TYPE_BLACK]; }

static inline uint64_t board_get_queens(Board* board)        { return board->pieces[PIECE_TYPE_QUEEN]; }
static inline uint64_t board_get_white_queens(Board* board)  { return board->pieces[PIECE_TYPE_QUEEN] & board->pieces[PIECE_TYPE_WHITE]; }
static inline uint64_t board_get_black_queens(Board* board)  { return board->pieces[PIECE_TYPE_QUEEN] & board->pieces[PIECE_TYPE_BLACK]; }

static inline uint64_t board_get_king(Board* board)          { return board->pieces[PIECE_TYPE_KING]; }
static inline uint64_t board_get_white_king(Board* board)    { return board->pieces[PIECE_TYPE_KING] & board->pieces[PIECE_TYPE_WHITE]; }
static inline uint64_t board_get_black_king(Board* board)    { return board->pieces[PIECE_TYPE_KING] & board->pieces[PIECE_TYPE_BLACK]; }
