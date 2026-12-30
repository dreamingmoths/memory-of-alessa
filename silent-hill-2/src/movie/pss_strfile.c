#include "sh2_common.h"
#include "data/fs_structs.h"
#include "Multi_thr/filesys/fcread.h"

static struct {
    // total size: 0xC
    fsFileIndex* id; // offset 0x0, size 0x4
    int size; // offset 0x4, size 0x4
    int ofs; // offset 0x8, size 0x4
} d = {0};

#line 56
int strFileOpen(fsFileIndex* id) {
    
    ASSERT(id!=0);
    
    d.id = id;
    d.ofs = 0;
    d.size = FcGetFileSize(id);
    return TRUE;
}

#line 120
int strFileSize(void) {
    
    return FcGetFileSize(d.id);
    #line 128
}

#line 131
int strFileRead(void* buf, int size) {
    int count;
    int fid;

    if (d.id != NULL) {
        count = d.size - d.ofs;
        if (count <= 0) 
            return -1;
        
        count = size;
        do {
            fid = FcReadPart((fsFile*) d.id, buf, d.ofs, size);
        } while (fid == -1);
        fsSync(0, fid);
        d.ofs += size;
    }

    #line 170
    return count;
}

#line 175
int strFileClose(void) {
    d.id = NULL;
    #line 185
    return TRUE;
}
