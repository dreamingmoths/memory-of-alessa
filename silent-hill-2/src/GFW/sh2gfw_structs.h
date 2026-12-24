#ifndef SH2GFW_STRUCTS_H
#define SH2GFW_STRUCTS_H

#include "sce/eetypes.h"

#define SHADOW_LIGHT_MAX 32
#define FAKE_LIGHT_MAX   2

typedef struct sh2gfw_Vif1Pkbuf {
    void* pkTop; // offset 0x0, size 0x4
    Q_WORDDATA* pTail; // offset 0x4, size 0x4
    int initflg; // offset 0x8, size 0x4
    int count; // offset 0xC, size 0x4
} sh2gfw_Vif1Pkbuf;

typedef struct SH2_SemiTrans_Triangle {
    Q_WORDDATA giftag; // offset 0x0, size 0x10
    Q_WORDDATA tex0; // offset 0x10, size 0x10
    Q_WORDDATA alpha; // offset 0x20, size 0x10
    Q_WORDDATA color_0; // offset 0x30, size 0x10
    Q_WORDDATA st_0; // offset 0x40, size 0x10
    Q_WORDDATA xyzf2_0; // offset 0x50, size 0x10
    Q_WORDDATA color_1; // offset 0x60, size 0x10
    Q_WORDDATA st_1; // offset 0x70, size 0x10
    Q_WORDDATA xyzf2_1; // offset 0x80, size 0x10
    Q_WORDDATA color_2; // offset 0x90, size 0x10
    Q_WORDDATA st_2; // offset 0xA0, size 0x10
    Q_WORDDATA xyzf2_2; // offset 0xB0, size 0x10
} SH2_SemiTrans_Triangle;

typedef struct SH2_NoSort_Header {
    Q_WORDDATA dmacnt_all; // offset 0x0, size 0x10
    Q_WORDDATA giftag_reg; // offset 0x10, size 0x10
    Q_WORDDATA tex0; // offset 0x20, size 0x10
    Q_WORDDATA alpha; // offset 0x30, size 0x10
    Q_WORDDATA test; // offset 0x40, size 0x10
    Q_WORDDATA zbuf; // offset 0x50, size 0x10
    Q_WORDDATA giftag_prim; // offset 0x60, size 0x10
} SH2_NoSort_Header;

typedef struct SemiTrans_SprWork {
    Q_WORDDATA info; // offset 0x0, size 0x10
    int vNum; // offset 0x10, size 0x4
    int pad0; // offset 0x14, size 0x4
    int pad1; // offset 0x18, size 0x4
    int pad2; // offset 0x1C, size 0x4
    SH2_SemiTrans_Triangle sstg[2]; // offset 0x20, size 0x180
    SH2_NoSort_Header nsh[2]; // offset 0x1A0, size 0xE0
} SemiTrans_SprWork;

typedef struct sh2gfw_Vu0_TransMan {
    int Qkick; // offset 0x0, size 0x4
    int Qtail; // offset 0x4, size 0x4
    void* Qaddr; // offset 0x8, size 0x4
    void* Qbase; // offset 0xC, size 0x4
    void* Qinfo; // offset 0x10, size 0x4
    int tsleng[2]; // offset 0x14, size 0x8
} sh2gfw_Vu0_TransMan;

typedef struct sh2gfw_AREA_HEAD {
    // total size: 0x10
    u_int area_id;           // offset 0x0, size 0x4
    u_int toGlobalTexHead;   // offset 0x4, size 0x4
    u_int toGlobalClutsHead; // offset 0x8, size 0x4
    u_int date;              // offset 0xC, size 0x4
} sh2gfw_AREA_HEAD;

typedef struct sh2gfw_BLOCK_HEAD {
    // total size: 0x30
    u_int block_id;            // offset 0x0, size 0x4
    u_int toGlobaldef;         // offset 0x4, size 0x4
    u_int toLocaldef;          // offset 0x8, size 0x4
    u_int toRawblockdataParms; // offset 0xC, size 0x4
    u_int toLocalTex[3];       // offset 0x10, size 0xC
    u_int toLocalcluts[3];     // offset 0x1C, size 0xC
    u_int texnum;              // offset 0x28, size 0x4
    u_char globaltexnum;       // offset 0x2C, size 0x1
    u_char transtexnum;        // offset 0x2D, size 0x1
    u_char divflg;             // offset 0x2E, size 0x1
    u_char padc;               // offset 0x2F, size 0x1
} sh2gfw_BLOCK_HEAD;

typedef struct sh2gfw_BLOCKGLOBAL_HEAD {
    // total size: 0x10
    u_int gsregsamount; // offset 0x0, size 0x4
    u_int transamount;  // offset 0x4, size 0x4
    u_char gtexnum;     // offset 0x8, size 0x1
    u_char gtransnum;   // offset 0x9, size 0x1
    u_short pads;       // offset 0xA, size 0x2
    u_int pad2;         // offset 0xC, size 0x4
} sh2gfw_BLOCKGLOBAL_HEAD;

typedef struct sh2gfw_BLOCKLOCAL_HEAD {
    // total size: 0x10
    u_short gsregsamount[3]; // offset 0x0, size 0x6
    u_short transamount[3];  // offset 0x6, size 0x6
    u_short ltexnum;         // offset 0xC, size 0x2
    u_short pads;            // offset 0xE, size 0x2
} sh2gfw_BLOCKLOCAL_HEAD;

typedef struct sh2gfw_GSREGS_HEAD {
    // total size: 0x30
    u_int clutssize;         // offset 0x0, size 0x4
    u_int toNextDATA;        // offset 0x4, size 0x4
    u_int toTexHead;         // offset 0x8, size 0x4
    u_char clutamount;       // offset 0xC, size 0x1
    u_char transamount;      // offset 0xD, size 0x1
    u_char eop_flg;          // offset 0xE, size 0x1
    u_char tr_flg;           // offset 0xF, size 0x1
    u_char fmt[16];          // offset 0x10, size 0x10
    u_char transparency[16]; // offset 0x20, size 0x10
} sh2gfw_GSREGS_HEAD;

typedef struct sh2gfw_TEX_HEAD {
    // total size: 0x30
    u_int texture_no;        // offset 0x0, size 0x4
    u_short x;               // offset 0x4, size 0x2
    u_short y;               // offset 0x6, size 0x2
    u_short w;               // offset 0x8, size 0x2
    u_short h;               // offset 0xA, size 0x2
    u_char color;            // offset 0xC, size 0x1
    u_char padbyte;          // offset 0xD, size 0x1
    u_short importance;      // offset 0xE, size 0x2
    u_int datasize;          // offset 0x10, size 0x4
    u_int allsize;           // offset 0x14, size 0x4
    u_char sendpsm;          // offset 0x18, size 0x1
    u_char drawpsm;          // offset 0x19, size 0x1
    u_char bitshift;         // offset 0x1A, size 0x1
    u_char tagpoint;         // offset 0x1B, size 0x1
    u_char bitw;             // offset 0x1C, size 0x1
    u_char bith;             // offset 0x1D, size 0x1
    u_short check;           // offset 0x1E, size 0x2
    union Q_WORDDATA giftag; // offset 0x20, size 0x10
} sh2gfw_TEX_HEAD;

typedef struct sh2gfw_CLUTS_HEAD {
    // total size: 0x30
    u_int clutssize;         // offset 0x0, size 0x4
    u_int toGSREGS;          // offset 0x4, size 0x4
    u_int toRawClut;         // offset 0x8, size 0x4
    u_char clutamount;       // offset 0xC, size 0x1
    u_char transcluts;       // offset 0xD, size 0x1
    u_char clw;              // offset 0xE, size 0x1
    u_char clh;              // offset 0xF, size 0x1
    u_char fmt[16];          // offset 0x10, size 0x10
    u_char transparency[16]; // offset 0x20, size 0x10
} sh2gfw_CLUTS_HEAD;

typedef struct sh2gfw_Effect_Man {
    // total size: 0x40
    u_short effectid; // offset 0x0, size 0x2
    u_short vifmark; // offset 0x2, size 0x2
    u_short valid_id; // offset 0x4, size 0x2
    u_short pads; // offset 0x6, size 0x2
    int thr_cid; // offset 0x8, size 0x4
    int thr_sid; // offset 0xC, size 0x4
    u_long128 Tex0Data; // offset 0x10, size 0x10
    u_long128 Alpha; // offset 0x20, size 0x10
    void* pTexMAN; // offset 0x30, size 0x4
    void* pTexHead; // offset 0x34, size 0x4
    void* pTop; // offset 0x38, size 0x4
    void* pPad; // offset 0x3C, size 0x4
} sh2gfw_Effect_Man;


// total size: 0x60
typedef struct sh2gfw_Area_Data_Man {
    // Members
    u_int areaid; // offset 0x0, size 0x4
    u_char use_Globalflg[7]; // offset 0x4, size 0x7
    u_char use_Transflg[7]; // offset 0xB, size 0x7
    u_short block_id[7]; // offset 0x12, size 0xE
    u_char* block_man[7]; // offset 0x20, size 0x1C
    struct sh2gfw_AREA_HEAD* pA_H; // offset 0x3C, size 0x4
    struct sh2gfw_TEX_HEAD* global_tex; // offset 0x40, size 0x4
    struct sh2gfw_CLUTS_HEAD* global_clut; // offset 0x44, size 0x4
    struct sh2gfw_TEX_HEAD* global_transtex; // offset 0x48, size 0x4
    struct sh2gfw_CLUTS_HEAD* global_transclut; // offset 0x4C, size 0x4
    struct sh2gfw_TexMAN* gTexMAN; // offset 0x50, size 0x4
    struct sh2gfw_TexMAN* gTranstexMAN; // offset 0x54, size 0x4
    u_short gtex_mode; // offset 0x58, size 0x2
    u_short gtrans_mode; // offset 0x5A, size 0x2
    u_int pad1; // offset 0x5C, size 0x4
} sh2gfw_Area_Data_Man; // size: 0x60, address: 0xE3C1F0

// total size: 0x250
typedef struct sh2gfw_TRANS_MAN {
    // Members
    u_int blockid; // offset 0x0, size 0x4
    // total size: 0x60
    sh2gfw_Area_Data_Man* pA_M; // offset 0x4, size 0x4
    u_short objnum[4]; // offset 0x8, size 0x8
    u_int trans_clutnum; // offset 0x10, size 0x4
    u_int pad2; // offset 0x14, size 0x4
    u_int pad3; // offset 0x18, size 0x4
    u_int pad4; // offset 0x1C, size 0x4
    u_char* trgehead[4]; // offset 0x20, size 0x10
    struct sh2gfw_GIFTAG_HEAD* pTR_global_GIF_H[4][16]; // offset 0x30, size 0x100
    struct sh2gfw_TEX_HEAD* p_GTexHead; // offset 0x130, size 0x4
    struct sh2gfw_CLUTS_HEAD* p_GClutHead; // offset 0x134, size 0x4
    struct sh2gfw_TexMAN* p_GTexMan; // offset 0x138, size 0x4
    u_char used_Ggifnum[4]; // offset 0x13C, size 0x4
    struct sh2gfw_GIFTAG_HEAD* pTR_trans_GIF_H[4][16]; // offset 0x140, size 0x100
    struct sh2gfw_TEX_HEAD* p_TRTexHead; // offset 0x240, size 0x4
    struct sh2gfw_CLUTS_HEAD* p_TRClutHead; // offset 0x244, size 0x4
    struct sh2gfw_TexMAN* p_TRTexMan; // offset 0x248, size 0x4
    u_char used_TRgifnum[4]; // offset 0x24C, size 0x4
} sh2gfw_TRANS_MAN;

typedef struct sh2gfw_Model_Header {
    // total size: 0x40
    u_char NoTextureID; // offset 0x0, size 0x1
    u_char padc[3]; // offset 0x1, size 0x3
    u_int chara_id; // offset 0x4, size 0x4
    u_int texnum; // offset 0x8, size 0x4
    u_int toTexHead_offset; // offset 0xC, size 0x4
    u_int toClutsHead_offset; // offset 0x10, size 0x4
    u_int toModel_offset; // offset 0x14, size 0x4
    int toKg1_offset; // offset 0x18, size 0x4
    int padi; // offset 0x1C, size 0x4
    void* pTexMAN[8]; // offset 0x20, size 0x20
} sh2gfw_Model_Header;


typedef struct sh2gfw_AllModelData_Man {
    // total size: 0x308
    int n_active_character; // offset 0x0, size 0x4
    int n_load_character; // offset 0x4, size 0x4
    struct sh2gfw_ModelDraw_MAN* pMDM[32]; // offset 0x8, size 0x80
    void* file_struct[32]; // offset 0x88, size 0x80
    int fid_model[32]; // offset 0x108, size 0x80
    int fid_anim[32]; // offset 0x188, size 0x80
    int fid_clus[32]; // offset 0x208, size 0x80
    int fid_kg1[32]; // offset 0x288, size 0x80
} sh2gfw_AllModelData_Man;

typedef struct sh2gfw_LoadModel_MEMMAN {
    // total size: 0x18
    u_int index_model; // offset 0x0, size 0x4
    u_int index_anime; // offset 0x4, size 0x4
    u_int index_clus; // offset 0x8, size 0x4
    u_long128* pLM_head; // offset 0xC, size 0x4
    u_long128* pLA_head; // offset 0x10, size 0x4
    u_long128* pCL_head; // offset 0x14, size 0x4
} sh2gfw_LoadModel_MEMMAN;

typedef struct shShadingParams {
    // total size: 0x60
    sceVu0FVECTOR m3_rgbamax_vu0; // offset 0x0, size 0x10
    sceVu0FVECTOR m3_rgbamax_vu1; // offset 0x10, size 0x10
    sceVu0FVECTOR m3_global_ambient_vu0; // offset 0x20, size 0x10
    sceVu0FVECTOR m3_global_ambient_vu1; // offset 0x30, size 0x10
    sceVu0FVECTOR m3_camdir; // offset 0x40, size 0x10
    sceVu0FVECTOR m3_mono_vector; // offset 0x50, size 0x10
} shShadingParams;

typedef struct PointLightData {
    // total size: 0x30
    sceVu0FVECTOR Col; // offset 0x0, size 0x10
    sceVu0FVECTOR DecayParm; // offset 0x10, size 0x10
    sceVu0FVECTOR Pos; // offset 0x20, size 0x10
} PointLightData;

typedef struct SpotLightData {
    // total size: 0x40
    sceVu0FVECTOR Col; // offset 0x0, size 0x10
    sceVu0FVECTOR DecayParm; // offset 0x10, size 0x10
    sceVu0FVECTOR Pos; // offset 0x20, size 0x10
    sceVu0FVECTOR Dir; // offset 0x30, size 0x10
} SpotLightData;

typedef struct ShadowLight_Data {
    // total size: 0x10
    void* SubChara; // offset 0x0, size 0x4
    void* pDed; // offset 0x4, size 0x4
    short lightKind; // offset 0x8, size 0x2
    s_char visible_flg; // offset 0xA, size 0x1
    s_char force_flg; // offset 0xB, size 0x1
    float influence_factor; // offset 0xC, size 0x4
} ShadowLight_Data;

typedef struct ParallelLightData {
    // total size: 0x20
    sceVu0FVECTOR Dir; // offset 0x0, size 0x10
    sceVu0FVECTOR Col; // offset 0x10, size 0x10
} ParallelLightData;

typedef struct ShadowLight_Work {
    // total size: 0x204
    int Store_Num; // offset 0x0, size 0x4
    ShadowLight_Data ShadowLd[SHADOW_LIGHT_MAX]; // offset 0x4, size 0x200
} ShadowLight_Work;

typedef struct FakeLight_Work {
    // total size: 0x10
    int UniFakeLightNo[FAKE_LIGHT_MAX]; // offset 0x0, size 0x8
    int FakeLightNum; // offset 0x8, size 0x4
    int pad; // offset 0xC, size 0x4
} FakeLight_Work;

typedef struct PLD {
    // total size: 0x20
    sceVu0FVECTOR Dir; // offset 0x0, size 0x10
    sceVu0FVECTOR Col; // offset 0x10, size 0x10
} PLD;

// total size: 0x40
typedef struct DynamicLight {
    // Members
    sceVu0FVECTOR NowCamDir; // offset 0x0, size 0x10
    sceVu0FVECTOR BeforeCamDir; // offset 0x10, size 0x10
    sceVu0FVECTOR NowDir; // offset 0x20, size 0x10
    sceVu0FVECTOR BeforeDir; // offset 0x30, size 0x10
} DynamicLight;

typedef struct MicroFrame_data {
    // total size: 0x10
    u_int mscaladdr;     // offset 0x0, size 0x4
    u_short tslengmax;   // offset 0x4, size 0x2
    u_short kickoffset;  // offset 0x6, size 0x2
    u_short kickoffset2; // offset 0x8, size 0x2
    u_short base;        // offset 0xA, size 0x2
    u_short offset;      // offset 0xC, size 0x2
    u_char key;          // offset 0xE, size 0x1
    u_char key2;         // offset 0xF, size 0x1
} MicroFrame_data;

typedef struct sh2gfw_VU1_AllMicroMAN {
    // total size: 0x210
    void* NowMicroCode;          // offset 0x0, size 0x4
    int BeforeVu;                // offset 0x4, size 0x4
    int NowMode;                 // offset 0x8, size 0x4
    int NowVu;                   // offset 0xC, size 0x4
    MicroFrame_data MF_data[32]; // offset 0x10, size 0x200
} sh2gfw_VU1_AllMicroMAN;

typedef struct CheckDrawChara_Work {
    // total size: 0x30
    sceVu0FVECTOR camera_pos; // offset 0x0, size 0x10
    sceVu0FVECTOR camera_dir; // offset 0x10, size 0x10
    float farz; // offset 0x20, size 0x4
    float scz; // offset 0x24, size 0x4
    float hsx; // offset 0x28, size 0x4
    float clip_cs; // offset 0x2C, size 0x4
} CheckDrawChara_Work;

typedef struct sh2gfw_Chara_SyncCid {
    // total size: 0x10
    int page_id; // offset 0x0, size 0x4
    int counter; // offset 0x4, size 0x4
    int SyncCid[2]; // offset 0x8, size 0x8
} sh2gfw_Chara_SyncCid;

typedef struct {
    // total size: 0x130
    sceVu0FMATRIX light_vect;   // offset 0x0, size 0x40
    sceVu0FMATRIX light_col;    // offset 0x40, size 0x40
    sceVu0FVECTOR light_amb;    // offset 0x80, size 0x10
    sceVu0FVECTOR light_pam[2]; // offset 0x90, size 0x20
    Q_WORDDATA LightPos1;       // offset 0xB0, size 0x10
    Q_WORDDATA VertexAmbient;   // offset 0xC0, size 0x10
    Q_WORDDATA BaseVertexColor; // offset 0xD0, size 0x10
    Q_WORDDATA BaseAmbient;     // offset 0xE0, size 0x10
    Q_WORDDATA ALPHA_clear;     // offset 0xF0, size 0x10
    sceVu0FVECTOR LightRealPos; // offset 0x100, size 0x10
    sceVu0FVECTOR LightRealDir; // offset 0x110, size 0x10
    u_int light_type_buf;       // offset 0x120, size 0x4
    u_int light_type_now;       // offset 0x124, size 0x4
    u_int pad1;                 // offset 0x128, size 0x4
    u_int pad2;                 // offset 0x12C, size 0x4
} LightEnv;

typedef struct sh2gfw_VU_PARMS {
    // total size: 0x310
    sceVu0FMATRIX world_screen;  // offset 0x0, size 0x40
    sceVu0FMATRIX world_clip;    // offset 0x40, size 0x40
    sceVu0FMATRIX clip_screen;   // offset 0x80, size 0x40
    Q_WORDDATA fog_d;            // offset 0xC0, size 0x10
    Q_WORDDATA rgbamax;          // offset 0xD0, size 0x10
    Q_WORDDATA phong_rgbamax;    // offset 0xE0, size 0x10
    Q_WORDDATA rgbamin;          // offset 0xF0, size 0x10
    sceVu0FMATRIX local_screen;  // offset 0x100, size 0x40
    sceVu0FMATRIX local_clip;    // offset 0x140, size 0x40
    sceVu0FMATRIX light_vector0; // offset 0x180, size 0x40
    sceVu0FMATRIX light_color0;  // offset 0x1C0, size 0x40
    sceVu0FVECTOR ambient_col;   // offset 0x200, size 0x10
    Q_WORDDATA light_pam[2];     // offset 0x210, size 0x20
    sceVu0FMATRIX light_pos;     // offset 0x230, size 0x40
    Q_WORDDATA GifTag_mskRGB;    // offset 0x270, size 0x10
    Q_WORDDATA Frame_mskRGB;     // offset 0x280, size 0x10
    Q_WORDDATA GifTag_mskNORMAL; // offset 0x290, size 0x10
    Q_WORDDATA Frame_mskNORMAL;  // offset 0x2A0, size 0x10
    Q_WORDDATA GifTag_mskALPHA;  // offset 0x2B0, size 0x10
    Q_WORDDATA Frame_mskALPHA;   // offset 0x2C0, size 0x10
    Q_WORDDATA GifTag_mskZ;      // offset 0x2D0, size 0x10
    Q_WORDDATA mskZ;             // offset 0x2E0, size 0x10
    Q_WORDDATA GifTag_unmskZ;    // offset 0x2F0, size 0x10
    Q_WORDDATA unmskZ;           // offset 0x300, size 0x10
} sh2gfw_VU_PARMS;

typedef struct sh2gfw_GIFTAG_HEAD {
    // total size: 0x10
    u_short gsregs_amount; // offset 0x0, size 0x2
    u_char trans_flg;      // offset 0x2, size 0x1
    u_char eop_flg;        // offset 0x3, size 0x1
    u_int toNextGIFHEAD;   // offset 0x4, size 0x4
    u_short id;            // offset 0x8, size 0x2
    u_char tcc;            // offset 0xA, size 0x1
    u_char tfx;            // offset 0xB, size 0x1
    u_char abe;            // offset 0xC, size 0x1
    u_char pad1;           // offset 0xD, size 0x1
    u_char pad2;           // offset 0xE, size 0x1
    u_char pad3;           // offset 0xF, size 0x1
} sh2gfw_GIFTAG_HEAD;

typedef struct sh2gfw_VU_HEAD {
    // total size: 0x20
    u_short vuparm[10]; // offset 0x0, size 0x14
    u_char vukind;      // offset 0x14, size 0x1
    u_char vuamount;    // offset 0x15, size 0x1
    u_char eop_flg;     // offset 0x16, size 0x1
    u_char padc;        // offset 0x17, size 0x1
    u_int vupartsize;   // offset 0x18, size 0x4
    u_int toNextVUPART; // offset 0x1C, size 0x4
} sh2gfw_VU_HEAD;

// @note: may belong elsewhere
extern sh2gfw_Area_Data_Man Area_Data_Man;
extern sh2gfw_TRANS_MAN sh2_TR_MAN;

#endif // SH2GFW_STRUCTS_H
