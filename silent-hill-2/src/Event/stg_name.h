#ifndef STG_NAME_H
#define STG_NAME_H

/**
 * Sends four corners of a 2x2 square in a tiled grid to its top-left corner.
 *
 * For example, a square on a 32x32 grid whose top-left corner is (2, 4) has
 * index
 *
 * ```
 *
 *index = 32x + z
 *      = 32(2) + 4
 *      = 68
 *
 *```
 *
 * and its other three corners are (2, 5), (3, 4), and (3, 5), which have
 * indices 69, 100, and 101. Notice each ordered pair has at least one odd
 * value, unlike the top-left corner.
 *
 * Since the lower 5 bits of the index belong to Z, while the 5 bits after
 * belong to X, we can check the 0th and 5th bits to see if X and Z are odd. If
 * those bits are set, this macro zeros them to make both coordinates even.
 *
 */
#define SQUARE_GRID(tpwoin) ((tpwoin) - (((tpwoin) & 32) ? 32 : 0)) - (((tpwoin) & 1) ? 1 : 0)

/**
 * Given X and Z of a square on a grid, assign an index to the square.
 *
 * The first column along the Z axis is 0 - 31 (inclusive), and the next column
 * is 32 - 63, etc.
 *
 * Negative numbers get mapped to 0 - 15 while nonnegative are mapped to 16 -
 * 31, so that X and Z must be in the range [-16, 15].
 */
#define MAP_INDEX(x, z) (((x + 16) * 32) | ((z + 16)))

/**
 * Map IDs are a hash of global coord ID in the top 16 bits and block name in
 * the lower 16 bits.
 */
#define MAP_ID(glb_crd, block) (((glb_crd) << 16) | (block))

/**
 * @note enum not found in dwarf information. Recovered partially from strings.
 */
typedef enum _Sh2GlobalCoord {
    Glb_crd_null        = 0,
    Glb_crd_forest      = 1,
    Glb_crd_town_east   = 2,
    Glb_crd_town_west   = 3,
    Glb_crd_lake        = 4,
    Glb_crd_ovservation = 5,

    /**
     * @brief "Extra" global coord. This includes `stage_toilet`.
     */
    Glb_crd_extra       = 6,

    Glb_crd_bowling     = 7,
    Glb_crd_heaven      = 8,
    Glb_crd_apart       = 9,
    Glb_crd_hospital    = 10,
    Glb_crd_delusion    = 11,
    Glb_crd_hotel_face  = 12,
    Glb_crd_hotel_back  = 13,
    Glb_crd_last_stage  = 14,
    Glb_crd_unknown_15  = 15,

    /**
     * @brief Born From A Wish mansion map areas.
     *
     * @interesting 
     * !! this was likely present in the v0.10 prototype! This suggests they
     * were already working on Born From A Wish.
     */
    Glb_crd_mansion   = 16,

    Glb_crd_num       = 17,
} Sh2GlobalCoord;

typedef struct Block {
    // Members
    short xz; // offset 0x0, size 0x2
    short block; // offset 0x2, size 0x2
} Block;

int RoomNameJms(void);
int RoomName(int glb_crd, float pos_x, float pos_z);
int BlockNumber(int* ret, int glb_crd, float pos_x, float pos_z);
int BgIsOut(int glb_crd);

#endif // STG_NAME_H
