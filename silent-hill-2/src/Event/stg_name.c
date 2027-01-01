#include "Event/stg_name.h"
#include "Event/event.h"

#include "Chacter/character.h"

static int RoomNameExtra(int tpwoin);
static int RoomNameTownEast(int tpwoin);
static int RoomNameBowling(int tpwoin);
static int RoomNameHeaven(int tpwoin);
static int RoomNameApart(int tpwoin);
static int RoomNameHospital(int tpwoin);
static int RoomNameDelusion(int tpwoin);
static int RoomNameHotelFace(int tpwoin);
static int RoomNameHotelBack(int tpwoin);
static int RoomNameLastStage(int tpwoin);
static int RoomNameMansion(int tpwoin);

static u_char room_to_block[211][4] = {
    {0,   0,   0,   0  },
    {1,   2,   3,   4  },
    {1,   2,   3,   4  },
    {0,   0,   0,   0  },
    {0,   0,   0,   0  },
    {5,   6,   7,   8  },
    {9,   10,  11,  12 },
    {0,   0,   0,   0  },
    {0,   0,   0,   0  },
    {9,   10,  11,  12 },
    {5,   6,   7,   8  },
    {1,   2,   3,   4  },
    {5,   6,   7,   8  },
    {1,   2,   3,   4  },
    {0,   0,   0,   0  },
    {10,  11,  12,  13 },
    {22,  23,  24,  25 },
    {26,  27,  28,  29 },
    {6,   7,   8,   9  },
    {18,  19,  20,  21 },
    {14,  15,  16,  17 },
    {50,  51,  52,  53 },
    {34,  35,  36,  37 },
    {30,  31,  32,  33 },
    {42,  43,  44,  45 },
    {46,  47,  48,  49 },
    {1,   2,   3,   4  },
    {54,  55,  56,  57 },
    {58,  59,  60,  61 },
    {38,  39,  40,  41 },
    {100, 101, 102, 103},
    {104, 105, 106, 107},
    {108, 109, 110, 111},
    {88,  89,  90,  91 },
    {76,  77,  78,  79 },
    {80,  81,  82,  83 },
    {84,  85,  86,  87 },
    {92,  93,  94,  95 },
    {96,  97,  98,  99 },
    {64,  65,  66,  67 },
    {72,  73,  74,  75 },
    {21,  22,  23,  24 },
    {25,  26,  27,  28 },
    {137, 138, 139, 140},
    {5,   6,   7,   8  },
    {13,  14,  15,  16 },
    {17,  18,  19,  20 },
    {9,   10,  11,  12 },
    {37,  38,  39,  40 },
    {45,  46,  47,  48 },
    {145, 146, 147, 148},
    {1,   2,   3,   4  },
    {41,  42,  43,  44 },
    {53,  54,  55,  56 },
    {49,  50,  51,  52 },
    {65,  66,  67,  68 },
    {89,  90,  91,  92 },
    {61,  62,  63,  64 },
    {85,  86,  87,  88 },
    {73,  74,  75,  76 },
    {69,  70,  71,  72 },
    {109, 110, 111, 112},
    {105, 106, 107, 108},
    {97,  98,  99,  100},
    {101, 102, 103, 104},
    {121, 122, 123, 124},
    {125, 126, 127, 128},
    {77,  78,  79,  80 },
    {113, 114, 115, 116},
    {133, 134, 135, 136},
    {158, 159, 160, 161},
    {162, 163, 164, 165},
    {174, 175, 176, 177},
    {170, 171, 172, 173},
    {154, 155, 156, 157},
    {234, 235, 236, 237},
    {186, 187, 188, 189},
    {150, 151, 152, 153},
    {178, 179, 180, 181},
    {182, 183, 184, 185},
    {202, 203, 204, 205},
    {198, 199, 200, 201},
    {194, 195, 196, 197},
    {190, 191, 192, 193},
    {210, 211, 212, 213},
    {218, 219, 220, 221},
    {222, 223, 224, 225},
    {214, 215, 216, 217},
    {206, 207, 208, 209},
    {226, 227, 228, 229},
    {29,  30,  31,  32 },
    {230, 231, 232, 233},
    {1,   2,   3,   4  },
    {9,   10,  11,  12 },
    {13,  14,  0,   0  },
    {5,   6,   7,   8  },
    {70,  71,  0,   0  },
    {15,  16,  0,   0  },
    {55,  0,   0,   0  },
    {37,  38,  0,   0  },
    {53,  54,  0,   0  },
    {39,  0,   0,   0  },
    {45,  46,  0,   0  },
    {19,  20,  0,   0  },
    {29,  30,  31,  32 },
    {25,  26,  27,  28 },
    {63,  64,  65,  0  },
    {17,  18,  0,   0  },
    {21,  22,  23,  24 },
    {40,  41,  42,  0  },
    {43,  44,  0,   0  },
    {59,  60,  0,   0  },
    {61,  62,  0,   0  },
    {56,  0,   0,   0  },
    {33,  34,  35,  36 },
    {72,  73,  74,  75 },
    {47,  48,  0,   0  },
    {49,  50,  0,   0  },
    {51,  52,  0,   0  },
    {57,  58,  0,   0  },
    {66,  67,  68,  69 },
    {101, 102, 103, 104},
    {173, 174, 175, 176},
    {169, 170, 171, 172},
    {177, 178, 179, 180},
    {161, 162, 163, 164},
    {181, 182, 183, 184},
    {157, 158, 159, 160},
    {93,  94,  95,  96 },
    {153, 154, 155, 156},
    {89,  90,  91,  92 },
    {141, 142, 143, 144},
    {125, 126, 127, 128},
    {137, 138, 139, 140},
    {105, 106, 107, 108},
    {121, 122, 123, 124},
    {145, 146, 147, 148},
    {85,  86,  87,  88 },
    {97,  98,  99,  100},
    {109, 110, 111, 112},
    {113, 114, 115, 116},
    {149, 150, 151, 152},
    {185, 186, 187, 188},
    {189, 190, 191, 192},
    {193, 194, 195, 196},
    {9,   10,  11,  12 },
    {25,  26,  27,  28 },
    {37,  38,  39,  40 },
    {55,  56,  57,  58 },
    {51,  52,  53,  54 },
    {49,  50,  0,   0  },
    {45,  46,  47,  48 },
    {41,  42,  43,  44 },
    {29,  30,  31,  32 },
    {33,  34,  35,  36 },
    {71,  72,  73,  74 },
    {79,  80,  81,  82 },
    {75,  76,  77,  78 },
    {83,  84,  85,  86 },
    {59,  60,  61,  62 },
    {63,  64,  65,  66 },
    {67,  68,  69,  70 },
    {91,  92,  93,  94 },
    {87,  88,  89,  90 },
    {95,  96,  97,  98 },
    {1,   2,   3,   4  },
    {5,   6,   7,   8  },
    {21,  22,  23,  24 },
    {13,  14,  15,  16 },
    {17,  18,  19,  20 },
    {21,  22,  23,  24 },
    {9,   10,  11,  12 },
    {25,  26,  27,  0  },
    {29,  30,  31,  32 },
    {33,  34,  35,  36 },
    {37,  38,  39,  40 },
    {53,  54,  55,  56 },
    {41,  42,  43,  44 },
    {45,  46,  47,  48 },
    {49,  50,  51,  52 },
    {57,  58,  59,  60 },
    {61,  62,  63,  64 },
    {1,   2,   3,   4  },
    {5,   6,   7,   8  },
    {13,  14,  15,  16 },
    {17,  18,  19,  20 },
    {69,  70,  71,  72 },
    {73,  74,  75,  76 },
    {1,   2,   3,   4  },
    {5,   6,   7,   8  },
    {13,  14,  15,  16 },
    {1,   2,   3,   4  },
    {29,  30,  31,  32 },
    {41,  42,  43,  44 },
    {21,  22,  23,  24 },
    {57,  58,  59,  60 },
    {53,  54,  55,  56 },
    {9,   10,  11,  12 },
    {1,   2,   3,   4  },
    {69,  70,  71,  72 },
    {17,  18,  19,  20 },
    {61,  62,  63,  64 },
    {49,  50,  51,  52 },
    {37,  38,  39,  40 },
    {73,  74,  75,  76 },
    {33,  34,  35,  36 },
    {25,  26,  27,  28 },
    {45,  46,  47,  48 },
    {13,  14,  15,  16 },
    {77,  78,  79,  80 },
    {65,  66,  67,  68 },
};

static Block block_a[23] = {
    {
        /* .xz = */ 556,
        /* .block = */ 3,
    },
    {
        /* .xz = */ 555,
        /* .block = */ 4,
    },
    {
        /* .xz = */ 528,
        /* .block = */ 10,
    },
    {
        /* .xz = */ 527,
        /* .block = */ 11,
    },
    {
        /* .xz = */ 526,
        /* .block = */ 12,
    },
    {
        /* .xz = */ 525,
        /* .block = */ 9,
    },
    {
        /* .xz = */ 524,
        /* .block = */ 8,
    },
    {
        /* .xz = */ 496,
        /* .block = */ 13,
    },
    {
        /* .xz = */ 495,
        /* .block = */ 14,
    },
    {
        /* .xz = */ 464,
        /* .block = */ 15,
    },
    {
        /* .xz = */ 463,
        /* .block = */ 16,
    },
    {
        /* .xz = */ 432,
        /* .block = */ 17,
    },
    {
        /* .xz = */ 431,
        /* .block = */ 18,
    },
    {
        /* .xz = */ 400,
        /* .block = */ 19,
    },
    {
        /* .xz = */ 399,
        /* .block = */ 20,
    },
    {
        /* .xz = */ 368,
        /* .block = */ 21,
    },
    {
        /* .xz = */ 367,
        /* .block = */ 22,
    },
    {
        /* .xz = */ 336,
        /* .block = */ 23,
    },
    {
        /* .xz = */ 335,
        /* .block = */ 24,
    },
    {
        /* .xz = */ 303,
        /* .block = */ 26,
    },
    {
        /* .xz = */ 302,
        /* .block = */ 27,
    },
    {
        /* .xz = */ 271,
        /* .block = */ 25,
    },
    {
        /* .xz = */ 270,
        /* .block = */ 28,
    }
};
 
static Block block_b[55] = {
    {
        /* .xz = */ 689,
        /* .block = */ 64,
    },
    {
        /* .xz = */ 684,
        /* .block = */ 69,
    },
    {
        /* .xz = */ 657,
        /* .block = */ 62,
    },
    {
        /* .xz = */ 656,
        /* .block = */ 63,
    },
    {
        /* .xz = */ 652,
        /* .block = */ 67,
    },
    {
        /* .xz = */ 651,
        /* .block = */ 68,
    },
    {
        /* .xz = */ 624,
        /* .block = */ 60,
    },
    {
        /* .xz = */ 623,
        /* .block = */ 61,
    },
    {
        /* .xz = */ 620,
        /* .block = */ 65,
    },
    {
        /* .xz = */ 619,
        /* .block = */ 66,
    },
    {
        /* .xz = */ 594,
        /* .block = */ 54,
    },
    {
        /* .xz = */ 593,
        /* .block = */ 55,
    },
    {
        /* .xz = */ 591,
        /* .block = */ 57,
    },
    {
        /* .xz = */ 590,
        /* .block = */ 59,
    },
    {
        /* .xz = */ 589,
        /* .block = */ 58,
    },
    {
        /* .xz = */ 561,
        /* .block = */ 49,
    },
    {
        /* .xz = */ 560,
        /* .block = */ 50,
    },
    {
        /* .xz = */ 559,
        /* .block = */ 51,
    },
    {
        /* .xz = */ 558,
        /* .block = */ 52,
    },
    {
        /* .xz = */ 557,
        /* .block = */ 53,
    },
    {
        /* .xz = */ 529,
        /* .block = */ 2,
    },
    {
        /* .xz = */ 528,
        /* .block = */ 3,
    },
    {
        /* .xz = */ 527,
        /* .block = */ 4,
    },
    {
        /* .xz = */ 526,
        /* .block = */ 5,
    },
    {
        /* .xz = */ 525,
        /* .block = */ 7,
    },
    {
        /* .xz = */ 497,
        /* .block = */ 10,
    },
    {
        /* .xz = */ 496,
        /* .block = */ 11,
    },
    {
        /* .xz = */ 495,
        /* .block = */ 12,
    },
    {
        /* .xz = */ 494,
        /* .block = */ 13,
    },
    {
        /* .xz = */ 493,
        /* .block = */ 14,
    },
    {
        /* .xz = */ 465,
        /* .block = */ 18,
    },
    {
        /* .xz = */ 464,
        /* .block = */ 19,
    },
    {
        /* .xz = */ 463,
        /* .block = */ 20,
    },
    {
        /* .xz = */ 462,
        /* .block = */ 21,
    },
    {
        /* .xz = */ 461,
        /* .block = */ 22,
    },
    {
        /* .xz = */ 434,
        /* .block = */ 25,
    },
    {
        /* .xz = */ 433,
        /* .block = */ 26,
    },
    {
        /* .xz = */ 432,
        /* .block = */ 27,
    },
    {
        /* .xz = */ 431,
        /* .block = */ 28,
    },
    {
        /* .xz = */ 430,
        /* .block = */ 29,
    },
    {
        /* .xz = */ 429,
        /* .block = */ 30,
    },
    {
        /* .xz = */ 428,
        /* .block = */ 31,
    },
    {
        /* .xz = */ 402,
        /* .block = */ 33,
    },
    {
        /* .xz = */ 401,
        /* .block = */ 34,
    },
    {
        /* .xz = */ 400,
        /* .block = */ 35,
    },
    {
        /* .xz = */ 399,
        /* .block = */ 36,
    },
    {
        /* .xz = */ 398,
        /* .block = */ 37,
    },
    {
        /* .xz = */ 397,
        /* .block = */ 38,
    },
    {
        /* .xz = */ 396,
        /* .block = */ 39,
    },
    {
        /* .xz = */ 368,
        /* .block = */ 41,
    },
    {
        /* .xz = */ 367,
        /* .block = */ 42,
    },
    {
        /* .xz = */ 365,
        /* .block = */ 44,
    },
    {
        /* .xz = */ 364,
        /* .block = */ 47,
    },
    {
        /* .xz = */ 336,
        /* .block = */ 46,
    },
    {
        /* .xz = */ 335,
        /* .block = */ 45,
    }
};

static Block block_c[76] = {
    {
        /* .xz = */ 621,
        /* .block = */ 77,
    },
    {
        /* .xz = */ 620,
        /* .block = */ 76,
    },
    {
        /* .xz = */ 589,
        /* .block = */ 75,
    },
    {
        /* .xz = */ 588,
        /* .block = */ 74,
    },
    {
        /* .xz = */ 565,
        /* .block = */ 1,
    },
    {
        /* .xz = */ 564,
        /* .block = */ 2,
    },
    {
        /* .xz = */ 563,
        /* .block = */ 3,
    },
    {
        /* .xz = */ 562,
        /* .block = */ 4,
    },
    {
        /* .xz = */ 561,
        /* .block = */ 5,
    },
    {
        /* .xz = */ 557,
        /* .block = */ 6,
    },
    {
        /* .xz = */ 556,
        /* .block = */ 68,
    },
    {
        /* .xz = */ 533,
        /* .block = */ 7,
    },
    {
        /* .xz = */ 532,
        /* .block = */ 8,
    },
    {
        /* .xz = */ 531,
        /* .block = */ 9,
    },
    {
        /* .xz = */ 530,
        /* .block = */ 10,
    },
    {
        /* .xz = */ 529,
        /* .block = */ 11,
    },
    {
        /* .xz = */ 528,
        /* .block = */ 12,
    },
    {
        /* .xz = */ 527,
        /* .block = */ 24,
    },
    {
        /* .xz = */ 526,
        /* .block = */ 14,
    },
    {
        /* .xz = */ 525,
        /* .block = */ 15,
    },
    {
        /* .xz = */ 524,
        /* .block = */ 16,
    },
    {
        /* .xz = */ 501,
        /* .block = */ 17,
    },
    {
        /* .xz = */ 500,
        /* .block = */ 18,
    },
    {
        /* .xz = */ 499,
        /* .block = */ 19,
    },
    {
        /* .xz = */ 498,
        /* .block = */ 20,
    },
    {
        /* .xz = */ 497,
        /* .block = */ 21,
    },
    {
        /* .xz = */ 496,
        /* .block = */ 22,
    },
    {
        /* .xz = */ 495,
        /* .block = */ 23,
    },
    {
        /* .xz = */ 494,
        /* .block = */ 13,
    },
    {
        /* .xz = */ 493,
        /* .block = */ 25,
    },
    {
        /* .xz = */ 492,
        /* .block = */ 26,
    },
    {
        /* .xz = */ 469,
        /* .block = */ 27,
    },
    {
        /* .xz = */ 468,
        /* .block = */ 28,
    },
    {
        /* .xz = */ 467,
        /* .block = */ 29,
    },
    {
        /* .xz = */ 466,
        /* .block = */ 30,
    },
    {
        /* .xz = */ 464,
        /* .block = */ 31,
    },
    {
        /* .xz = */ 463,
        /* .block = */ 32,
    },
    {
        /* .xz = */ 462,
        /* .block = */ 33,
    },
    {
        /* .xz = */ 461,
        /* .block = */ 34,
    },
    {
        /* .xz = */ 435,
        /* .block = */ 35,
    },
    {
        /* .xz = */ 434,
        /* .block = */ 36,
    },
    {
        /* .xz = */ 432,
        /* .block = */ 37,
    },
    {
        /* .xz = */ 431,
        /* .block = */ 38,
    },
    {
        /* .xz = */ 430,
        /* .block = */ 39,
    },
    {
        /* .xz = */ 429,
        /* .block = */ 40,
    },
    {
        /* .xz = */ 403,
        /* .block = */ 41,
    },
    {
        /* .xz = */ 402,
        /* .block = */ 42,
    },
    {
        /* .xz = */ 401,
        /* .block = */ 43,
    },
    {
        /* .xz = */ 400,
        /* .block = */ 44,
    },
    {
        /* .xz = */ 399,
        /* .block = */ 45,
    },
    {
        /* .xz = */ 398,
        /* .block = */ 46,
    },
    {
        /* .xz = */ 397,
        /* .block = */ 47,
    },
    {
        /* .xz = */ 372,
        /* .block = */ 48,
    },
    {
        /* .xz = */ 371,
        /* .block = */ 49,
    },
    {
        /* .xz = */ 370,
        /* .block = */ 50,
    },
    {
        /* .xz = */ 369,
        /* .block = */ 51,
    },
    {
        /* .xz = */ 368,
        /* .block = */ 52,
    },
    {
        /* .xz = */ 367,
        /* .block = */ 53,
    },
    {
        /* .xz = */ 366,
        /* .block = */ 54,
    },
    {
        /* .xz = */ 365,
        /* .block = */ 55,
    },
    {
        /* .xz = */ 340,
        /* .block = */ 56,
    },
    {
        /* .xz = */ 339,
        /* .block = */ 57,
    },
    {
        /* .xz = */ 309,
        /* .block = */ 73,
    },
    {
        /* .xz = */ 308,
        /* .block = */ 60,
    },
    {
        /* .xz = */ 307,
        /* .block = */ 61,
    },
    {
        /* .xz = */ 277,
        /* .block = */ 62,
    },
    {
        /* .xz = */ 276,
        /* .block = */ 63,
    },
    {
        /* .xz = */ 245,
        /* .block = */ 64,
    },
    {
        /* .xz = */ 244,
        /* .block = */ 65,
    },
    {
        /* .xz = */ 238,
        /* .block = */ 99,
    },
    {
        /* .xz = */ 214,
        /* .block = */ 66,
    },
    {
        /* .xz = */ 213,
        /* .block = */ 67,
    },
    {
        /* .xz = */ 182,
        /* .block = */ 69,
    },
    {
        /* .xz = */ 181,
        /* .block = */ 70,
    },
    {
        /* .xz = */ 150,
        /* .block = */ 71,
    },
    {
        /* .xz = */ 149,
        /* .block = */ 72,
    }
};

static Block block_d[6] = {
    {
        /* .xz = */ 527,
        /* .block = */ 4,
    },
    {
        /* .xz = */ 496,
        /* .block = */ 2,
    },
    {
        /* .xz = */ 495,
        /* .block = */ 5,
    },
    {
        /* .xz = */ 490,
        /* .block = */ 1,
    },
    {
        /* .xz = */ 463,
        /* .block = */ 6,
    },
    {
        /* .xz = */ 428,
        /* .block = */ 11,
    }
};

const static float block_size = 20000.0f;

int RoomNameJms(void) {
    if (sh2jms.player != NULL)
        return RoomName(0, sh2jms.player->pos.x, sh2jms.player->pos.z);
    else
        return 0;
}

int RoomName(int glb_crd, float pos_x, float pos_z) {
    int tpwoin;
    int x;
    int z;

    x      = shFloatToInt(16.0f + pos_x / block_size);
    z      = shFloatToInt(16.0f + pos_z / block_size);
    tpwoin = z + (x << 5);

    if (glb_crd == Glb_crd_null)
        glb_crd = stage->glb_crd;

    switch (glb_crd) {
        case Glb_crd_forest:
            return 3;
        case Glb_crd_town_east:
            return RoomNameTownEast(tpwoin);
        case Glb_crd_town_west:
            return 8;
        case Glb_crd_lake:
            return 14;
        case Glb_crd_ovservation:
            return 2;
        case Glb_crd_extra:
            return RoomNameExtra(tpwoin);
        case Glb_crd_bowling:
            return RoomNameBowling(tpwoin);
        case Glb_crd_heaven:
            return RoomNameHeaven(tpwoin);
        case Glb_crd_apart:
            return RoomNameApart(tpwoin);
        case Glb_crd_hospital:
            return RoomNameHospital(tpwoin);
        case Glb_crd_delusion:
            return RoomNameDelusion(tpwoin);
        case Glb_crd_hotel_face:
            return RoomNameHotelFace(tpwoin);
        case Glb_crd_hotel_back:
            return RoomNameHotelBack(tpwoin);
        case Glb_crd_last_stage:
            return RoomNameLastStage(tpwoin);
        case Glb_crd_unknown_15:
            return 191;
        case Glb_crd_mansion:
            return RoomNameMansion(tpwoin);
    }

    return 0;
}

static int RoomNameExtra(int tpwoin) {
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(0, 0):
            return 5;
        case MAP_INDEX(-2, 0):
            return 1;
        case MAP_INDEX(0, -2):
            return 6;
        case MAP_INDEX(-2, -2):
            return 190;
    }
    return 0;
}

static int RoomNameTownEast(int tpwoin) {
    switch (tpwoin) {
        case MAP_INDEX(3, -4):
        case MAP_INDEX(4, -4):
        case MAP_INDEX(5, -4):
        case MAP_INDEX(3, -5):
        case MAP_INDEX(4, -5):
        case MAP_INDEX(5, -5):
            return 7;
    }
    return 4;
}

static int RoomNameBowling(int tpwoin) {
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(0, 0):
            return 11;
        case MAP_INDEX(0, -2):
            return 9;
        case MAP_INDEX(-2, 0):
            return 10;
    }
    return 0;
}

static int RoomNameHeaven(int tpwoin) {
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(0, 0):
            return 0xC;
        case MAP_INDEX(-2, 0):
            return 0xD;
    }
    return 0;
}

static int RoomNameApart(int tpwoin) {
    switch (tpwoin) {
        case MAP_INDEX(-3, -3):
        case MAP_INDEX(-3, -4):
        case MAP_INDEX(-3, -5):
        case MAP_INDEX(-3, -6):
            return 0x12;
        case MAP_INDEX(-4, -3):
        case MAP_INDEX(-4, -4):
        case MAP_INDEX(-5, -3):
        case MAP_INDEX(-5, -4):
            return 0x11;
    }
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(-4, -2):
            return 0xF;
        case MAP_INDEX(-6, -2):
            return 0x10;
        case MAP_INDEX(-2, -6):
            return 0x13;
        case MAP_INDEX(-2, -4):
            return 0x14;
        case MAP_INDEX(-6, 0):
            return 0x15;
        case MAP_INDEX(-2, 2):
            return 0x16;
        case MAP_INDEX(-2, 0):
            return 0x17;
        case MAP_INDEX(-4, 0):
            return 0x18;
        case MAP_INDEX(-4, 2):
            return 0x19;
        case MAP_INDEX(-2, -2):
            return 0x1A;
        case MAP_INDEX(0, 0):
            return 0x1B;
        case MAP_INDEX(0, 2):
            return 0x1C;
        case MAP_INDEX(-2, 4):
            return 0x1D;
        case MAP_INDEX(0, 4):
            return 0x1E;
        case MAP_INDEX(2, 0):
            return 0x1F;
        case MAP_INDEX(6, -2):
            return 0x20;
        case MAP_INDEX(2, -2):
            return 0x22;
        case MAP_INDEX(2, -4):
            return 0x23;
        case MAP_INDEX(2, -6):
            return 0x24;
        case MAP_INDEX(4, -4):
            return 0x25;
        case MAP_INDEX(4, -2):
            return 0x26;
        case MAP_INDEX(0, -2):
            return 0x27;
        case MAP_INDEX(0, -6):
            return 0x28;
        case MAP_INDEX(4, -6):
            return 0x21;
    }

    return 0;
}

static int RoomNameHospital(int tpwoin) {
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(-4, -6):
            return 0x29;
        case MAP_INDEX(-6, -2):
            return 0x2A;
        case MAP_INDEX(0, -2):
            return 0x2B;
        case MAP_INDEX(-2, -4):
            return 0x2C;
        case MAP_INDEX(-4, -2):
            return 0x2D;
        case MAP_INDEX(-4, -4):
            return 0x2E;
        case MAP_INDEX(-2, -6):
            return 0x2F;
        case MAP_INDEX(-8, -2):
            return 0x30;
        case MAP_INDEX(-8, -6):
            return 0x31;
        case MAP_INDEX(-6, -4):
            return 0x32;
        case MAP_INDEX(-2, -2):
            return 0x33;
        case MAP_INDEX(-8, -4):
            return 0x34;
        case MAP_INDEX(-2, 2):
            return 0x35;
        case MAP_INDEX(-2, 0):
            return 0x36;
        case MAP_INDEX(-4, 2):
            return 0x37;
        case MAP_INDEX(-8, 2):
            return 0x38;
        case MAP_INDEX(-4, 0):
            return 0x39;
        case MAP_INDEX(-8, 0):
            return 0x3A;
        case MAP_INDEX(-6, 0):
            return 0x3B;
        case MAP_INDEX(-4, 4):
            return 0x3C;
        case MAP_INDEX(2, 4):
            return 0x3D;
        case MAP_INDEX(0, 4):
            return 0x3E;
        case MAP_INDEX(0, 2):
            return 0x3F;
        case MAP_INDEX(6, 2):
            return 0x40;
        case MAP_INDEX(4, 2):
            return 0x41;
        case MAP_INDEX(4, 0):
            return 0x42;
        case MAP_INDEX(6, 4):
            return 0x43;
        case MAP_INDEX(2, 0):
            return 0x44;
        case MAP_INDEX(2, 2):
            return 0x45;
        case MAP_INDEX(-2, -16):
            return 0x46;
        case MAP_INDEX(-4, -12):
            return 0x47;
        case MAP_INDEX(-6, -12):
            return 0x48;
        case MAP_INDEX(-4, -16):
            return 0x49;
        case MAP_INDEX(-2, -14):
            return 0x4A;
        case MAP_INDEX(-8, -14):
            return 0x4B;
        case MAP_INDEX(-8, -12):
            return 0x4C;
        case MAP_INDEX(-2, -12):
            return 0x4D;
        case MAP_INDEX(-6, -14):
            return 0x4E;
        case MAP_INDEX(-6, -16):
            return 0x4F;
        case MAP_INDEX(-4, -8):
            return 0x50;
        case MAP_INDEX(-4, -10):
            return 0x51;
        case MAP_INDEX(-2, -8):
            return 0x52;
        case MAP_INDEX(-2, -10):
            return 0x53;
        case MAP_INDEX(0, -8):
            return 0x54;
        case MAP_INDEX(2, -8):
            return 0x55;
        case MAP_INDEX(4, -10):
            return 0x56;
        case MAP_INDEX(2, -10):
            return 0x57;
        case MAP_INDEX(0, -10):
            return 0x58;
        case MAP_INDEX(0, -12):
            return 0x59;
        case MAP_INDEX(0, -16):
            return 0x5A;
        case MAP_INDEX(0, -14):
            return 0x5B;
    }
    return 0;
}

static int RoomNameDelusion(int tpwoin) {
    switch (tpwoin) {
        case MAP_INDEX(-1, 2):
        case MAP_INDEX(-1, 3):
        case MAP_INDEX(-1, 4):
        case MAP_INDEX(-1, 5):
            return 0x5D;
        case MAP_INDEX(-2, 2):
        case MAP_INDEX(-2, 3):
            return 0x5E;
        case MAP_INDEX(-3, -4):
        case MAP_INDEX(-4, -4):
            return 0x60;
        case MAP_INDEX(-2, 4):
        case MAP_INDEX(-2, 5):
            return 0x61;
        case MAP_INDEX(-3, -2):
            return 0x62;
        case MAP_INDEX(-7, 2):
        case MAP_INDEX(-8, 2):
            return 0x63;
        case MAP_INDEX(-3, -1):
        case MAP_INDEX(-4, -1):
            return 0x64;
        case MAP_INDEX(-7, 3):
            return 0x65;
        case MAP_INDEX(-5, 4):
        case MAP_INDEX(-6, 4):
            return 0x66;
        case MAP_INDEX(-3, 5):
        case MAP_INDEX(-4, 5):
            return 0x67;
        case MAP_INDEX(-5, -1):
        case MAP_INDEX(-5, -2):
        case MAP_INDEX(-6, -1):
            return 0x6A;
        case MAP_INDEX(-3, 4):
        case MAP_INDEX(-4, 4):
            return 0x6B;
        case MAP_INDEX(-7, 4):
        case MAP_INDEX(-8, 3):
        case MAP_INDEX(-8, 4):
            return 0x6D;
        case MAP_INDEX(-7, 5):
        case MAP_INDEX(-8, 5):
            return 0x6E;
        case MAP_INDEX(-1, -4):
        case MAP_INDEX(-2, -4):
            return 0x6F;
        case MAP_INDEX(-3, -3):
        case MAP_INDEX(-4, -3):
            return 0x70;
        case MAP_INDEX(-4, -2):
            return 0x71;
        case MAP_INDEX(-5, 5):
        case MAP_INDEX(-6, 5):
            return 0x74;
        case MAP_INDEX(-1, -1):
        case MAP_INDEX(-2, -1):
            return 0x75;
        case MAP_INDEX(-1, -2):
        case MAP_INDEX(-2, -2):
            return 0x76;
        case MAP_INDEX(-1, -3):
        case MAP_INDEX(-2, -3):
            return 0x77;
    }
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(-2, 0):
            return 0x5C;
        case MAP_INDEX(-4, 0):
            return 0x5F;
        case MAP_INDEX(-6, 2):
            return 0x68;
        case MAP_INDEX(-6, 0):
            return 0x69;
        case MAP_INDEX(-4, 2):
            return 0x6C;
        case MAP_INDEX(-8, 0):
            return 0x72;
        case MAP_INDEX(-8, -2):
            return 0x73;
        case MAP_INDEX(-2, -6):
            return 0x78;
        case MAP_INDEX(0, 4):
            return 0x79;
        case MAP_INDEX(6, 2):
            return 0x7A;
        case MAP_INDEX(4, 2):
            return 0x7B;
        case MAP_INDEX(6, 0):
            return 0x7C;
        case MAP_INDEX(2, 2):
            return 0x7D;
        case MAP_INDEX(2, -2):
            return 0x7E;
        case MAP_INDEX(6, 4):
            return 0x7F;
        case MAP_INDEX(2, 0):
            return 0x80;
        case MAP_INDEX(4, 4):
            return 0x81;
        case MAP_INDEX(0, -4):
            return 0x82;
        case MAP_INDEX(2, -6):
            return 0x83;
        case MAP_INDEX(2, 4):
            return 0x84;
        case MAP_INDEX(4, 0):
            return 0x85;
        case MAP_INDEX(2, -4):
            return 0x86;
        case MAP_INDEX(0, -2):
            return 0x87;
        case MAP_INDEX(0, -6):
            return 0x88;
        case MAP_INDEX(0, 0):
            return 0x89;
        case MAP_INDEX(0, 2):
            return 0x8A;
        case MAP_INDEX(6, -2):
            return 0x8B;
        case MAP_INDEX(6, -4):
            return 0x8C;
        case MAP_INDEX(4, -2):
            return 0x8D;
        case MAP_INDEX(4, -4):
            return 0x8E;
        case MAP_INDEX(4, -6):
            return 0x8F;
        case MAP_INDEX(6, -6):
            return 0x90;
    }
    return 0;
}

static int RoomNameHotelFace(int tpwoin) {
    switch (tpwoin) {
        case MAP_INDEX(-7, 2):
        case MAP_INDEX(-7, 3):
            return 0x96;
    }
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(-6, -2):
            return 0x91;
        case MAP_INDEX(-2, 0):
            return 0x92;
        case MAP_INDEX(-2, 2):
            return 0x93;
        case MAP_INDEX(-4, 4):
            return 0x94;
        case MAP_INDEX(-2, 4):
            return 0x95;
        case MAP_INDEX(-6, 2):
            return 0x97;
        case MAP_INDEX(-4, 2):
            return 0x98;
        case MAP_INDEX(-4, 0):
            return 0x99;
        case MAP_INDEX(-6, 0):
            return 0x9A;
        case MAP_INDEX(0, -4):
            return 0x9B;
        case MAP_INDEX(4, -4):
            return 0x9C;
        case MAP_INDEX(2, -4):
            return 0x9D;
        case MAP_INDEX(0, -6):
            return 0x9E;
        case MAP_INDEX(0, -2):
            return 0x9F;
        case MAP_INDEX(2, -2):
            return 0xA0;
        case MAP_INDEX(4, -2):
            return 0xA1;
        case MAP_INDEX(2, 0):
            return 0xA2;
        case MAP_INDEX(0, 0):
            return 0xA3;
        case MAP_INDEX(4, 0):
            return 0xA4;
        case MAP_INDEX(-2, -2):
            return 0xA5;
        case MAP_INDEX(-4, -2):
            return 0xA6;
        case MAP_INDEX(-6, -4):
            return 0xA7;
        case MAP_INDEX(-2, -4):
            return 0xA8;
        case MAP_INDEX(-4, -4):
            return 0xA9;
    }
    return 0;
}

static int RoomNameHotelBack(int tpwoin) {
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(-6, -4):
            return 0xAA;
        case MAP_INDEX(-6, -2):
            return 0xAB;
        case MAP_INDEX(-2, 0):
            return 0xAC;
        case MAP_INDEX(-4, 0):
            return 0xAD;
        case MAP_INDEX(-6, 0):
            return 0xAE;
        case MAP_INDEX(-2, 2):
            return 0xAF;
        case MAP_INDEX(0, -4):
            return 0xB0;
        case MAP_INDEX(0, -2):
            return 0xB1;
        case MAP_INDEX(2, -2):
            return 0xB2;
        case MAP_INDEX(4, -2):
            return 0xB3;
        case MAP_INDEX(2, -4):
            return 0xB4;
        case MAP_INDEX(0, 0):
            return 0xB5;
        case MAP_INDEX(-2, -2):
            return 0xB6;
        case MAP_INDEX(-4, -2):
            return 0xB7;
        case MAP_INDEX(-2, -4):
            return 0xB8;
        case MAP_INDEX(-4, -4):
            return 0xB9;
        case MAP_INDEX(2, 0):
            return 0xBA;
        case MAP_INDEX(2, 2):
            return 0xBB;
    }
    return 0;
}

static int RoomNameLastStage(int tpwoin) {
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(-2, 0):
            return 0xBC;
        case MAP_INDEX(0, 0):
            return 0xBD;
    }
    return 0;
}

static int RoomNameMansion(int tpwoin) {
    switch (SQUARE_GRID(tpwoin)) {
        case MAP_INDEX(0, 0):
            return 0xC0;
        case MAP_INDEX(2, 0):
            return 0xC1;
        case MAP_INDEX(-2, -2):
            return 0xC2;
        case MAP_INDEX(0, -2):
            return 0xC3;
        case MAP_INDEX(4, 0):
            return 0xC4;
        case MAP_INDEX(-2, 4):
            return 0xC5;
        case MAP_INDEX(-2, 0):
            return 0xC6;
        case MAP_INDEX(2, -2):
            return 0xC7;
        case MAP_INDEX(-4, 4):
            return 0xC8;
        case MAP_INDEX(0, -4):
            return 0xC9;
        case MAP_INDEX(2, 4):
            return 0xCA;
        case MAP_INDEX(0, 4):
            return 0xCB;
        case MAP_INDEX(2, -4):
            return 0xCC;
        case MAP_INDEX(0, 2):
            return 0xCD;
        case MAP_INDEX(-2, -4):
            return 0xCE;
        case MAP_INDEX(2, 2):
            return 0xCF;
        case MAP_INDEX(-4, 2):
            return 0xD0;
        case MAP_INDEX(2, -6):
            return 0xD1;
        case MAP_INDEX(0, -6):
            return 0xD2;
    }
    return 0;
}


int BlockNumber(int* ret, int glb_crd, float pos_x, float pos_z) {
    Block* block;
    int no;
    int result;
    int room;
    int x;
    int z;
    int xz;
    int i;
    if (glb_crd == Glb_crd_null)
        glb_crd = stage->glb_crd;

    for (i = 0; i < 4; i++) ret[i] = 0;
    room = RoomName(glb_crd, pos_x, pos_z);

    if (!BgIsOut(glb_crd)) {
        for (i = 0; i < 4; i++)
            ret[i] = (glb_crd << 16) | room_to_block[room][i];
        return 0;
    }

    x  = (pos_x >= 0.0f ? 1 : -1) + shFloatToInt(pos_x / block_size);
    z  = (pos_z >= 0.0f ? 1 : -1) + shFloatToInt(pos_z / block_size);
    xz = ((z > 0 ? z - 1 : z) + 16) + (((x > 0 ? x - 1 : x) + 16) << 5);

    switch (glb_crd) {
        case Glb_crd_forest:
        default:
            block = block_a;
            no    = sizeof(block_a) / sizeof(Block);
            break;
        case Glb_crd_town_east:
            block = block_b;
            no    = sizeof(block_b) / sizeof(Block);
            break;
        case Glb_crd_town_west:
            block = block_c;
            no    = sizeof(block_c) / sizeof(Block);
            break;
        case Glb_crd_lake:
            block = block_d;
            no    = sizeof(block_d) / sizeof(Block) + 1; // @weird why +1?
            break;
    }

    result = 0;
    while (TRUE) {
        if (no == 0)
            break;
        no = (no < 2) ? 0 : ((no + 1) >> 1);
        if (block->xz < xz)
            block -= no;
        else if (xz < block->xz)
            block += no;
        else if (block->xz == xz) {
            result = block->block;
            break;
        }
    }
    *ret = (glb_crd << 16) | result;

    return 1;
}

int BgIsOut(int glb_crd) {
    if (glb_crd == Glb_crd_null)
        glb_crd = stage->glb_crd;

    ASSERT_ON_LINE(glb_crd > Glb_crd_null && glb_crd < Glb_crd_num, 963);

    return glb_crd >= Glb_crd_forest && glb_crd < Glb_crd_ovservation;
}
