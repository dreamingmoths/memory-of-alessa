#include "Multi_thr/util/cmd_serv.h"
#include "sce/eekernel.h"


static int CmdServFuncNull(u_long128 a0, u_long128 a1, u_long128 a2, u_long128 a3, u_long128 a4, u_long128 a5) {
    union {
        u_long128 q;
        u_long w[4];
    } t;
    int n; // how is this used?

    printf("CmdServ error: tid(%d) func==0\n", GetThreadId());
    t.q = a0;
    printf("                       a%d==0x%08x_%08x_%08x_%08x\n",
           0, t.w[3], t.w[2], t.w[1], t.w[0]);
    t.q = a1;
    printf("                       a%d==0x%08x_%08x_%08x_%08x\n",
           1, t.w[3], t.w[2], t.w[1], t.w[0]);
    t.q = a2;
    printf("                       a%d==0x%08x_%08x_%08x_%08x\n",
           2, t.w[3], t.w[2], t.w[1], t.w[0]);
    t.q = a3;
    printf("                       a%d==0x%08x_%08x_%08x_%08x\n",
           3, t.w[3], t.w[2], t.w[1], t.w[0]);
    t.q = a4;
    printf("                       a%d==0x%08x_%08x_%08x_%08x\n",
           4, t.w[3], t.w[2], t.w[1], t.w[0]);
    t.q = a5;
    printf("                       a%d==0x%08x_%08x_%08x_%08x\n",
           5, t.w[3], t.w[2], t.w[1], t.w[0]);
    return 0;
}

static void CmdServThread(void* arg){
    CmdServWork* serv;
    int qsize;
    int kick_sid;
    u_long128* queue;
    u_long128 a0, a1, a2, a3, a4, a5;
    serv = arg;
    qsize = serv->qsize;
    queue = serv->queue;

    kick_sid = serv->kick_sid;
    serv->debug[1] = 1;
    SignalSema(serv->exclusive_sid);
    serv->debug[1] = 2;
    SignalSemaLimit(serv->sync_sid);

    while (true) {
        int qlen;
        int qhead;
        int (*func)();
        int argc;
        int idx, ret;
        int id;
        while (true) {
            serv->debug[1] = 3;
            WaitSema(serv->exclusive_sid);
            serv->debug[1] = 4;
            qlen = serv->qlen;
            if (qlen > 0)
                break;
            serv->kick_req = 1;
            serv->debug[1] = 5;
            SignalSema(serv->exclusive_sid);
            serv->debug[1] = 6;
            WaitSema(kick_sid);
            serv->debug[1] = 7;
        }


        idx = serv->qhead;

        func = ( int (*)() ) ( (int*)queue )[idx++ * 4];
        while (idx >= qsize) idx -= qsize;
        argc = ( (int*)queue )[idx++ * 4];
        while (idx >= qsize) idx -= qsize;
        serv->debug[1] = 8;
        SignalSema(serv->exclusive_sid);
        serv->debug[1] = 9;


        WaitSema(serv->sync_sid);
        if (func == NULL) {
            func = CmdServFuncNull;

            DEBUG_LOG_ON_LINE(208, "CmdServ illegal func = %x\n", func);
        }
        if (argc < 0 || argc > 6) {
            DEBUG_LOG_ON_LINE(211, "CmdServ illegal argc = %d\n", argc);
        }



        if (argc < 1) ret = func();
        else { a0 = queue[idx++]; while (idx >= qsize) idx -= qsize;
            if (argc < 2) ret = func(a0);
            else { a1 = queue[idx++]; while (idx >= qsize) idx -= qsize;
                if (argc < 3) ret = func(a0, a1);
                else { a2 = queue[idx++]; while (idx >= qsize) idx -= qsize;
                    if (argc < 4) ret = func(a0, a1, a2);
                    else { a3 = queue[idx++]; while (idx >= qsize) idx -= qsize;
                        if (argc < 5) ret = func(a0, a1, a2, a3);
                        else { a4 = queue[idx++]; while (idx >= qsize) idx -= qsize;
                            if (argc < 6) ret = func(a0, a1, a2, a3, a4);
                            else { a5 = queue[idx++]; while (idx >= qsize) idx -= qsize;
                                ret = func(a0, a1, a2, a3, a4, a5);
                            }}}}}}
                            serv->debug[1] = 10;
                            WaitSema(serv->exclusive_sid);
                            serv->debug[1] = 11;

                            serv->last_ret = ret;
                            serv->last_cmd = func;
                            qlen = serv->qlen;
                            idx = qhead = serv->qhead; //@hack: required to fix regswap
                            qlen -= (argc + 2);
                            if (qlen < 0) {
                                DEBUG_LOG_ON_LINE(240, "CmdServ qlen(%d) error\n", qlen);
                            }
                            qhead += (argc + 2);
                            while (qhead >= qsize) qhead -= qsize;
                            serv->qlen = qlen;
        serv->qhead = qhead;
        if (qlen == 0) {
            id = serv->next_id;
        } else {




            id = serv->oldest_id;
        }
        serv->debug[7] = serv->oldest_id;
        id = (id + 1) & 0x7FFFFFFF;
        serv->oldest_id = id;
        serv->next_id = id;


        SignalSemaLimit(serv->sync_sid);

        serv->debug[1] = 12;
        SignalSema(serv->exclusive_sid);
        serv->debug[1] = 13;

    }
}

int CmdServInit(u_long128* work, int workSize, void* stack, int stackSize, int prio) {
    CmdServWork* serv = work;
    int queue_size;
    int header_size; // r2 how is this used?
    int excl_sid;
    int kick_sid;
    int sync_sid;
    int exec_tid;






    queue_size = workSize/16 - 8;
    if (queue_size <= 0) return 0;
    serv->qsize = queue_size;
    serv->queue = serv+1;

    kick_sid = -1;
    sync_sid = -1;

    excl_sid = CreateSema2(0, 1, NULL);
    if (excl_sid != -1) {
        kick_sid = CreateSema2(0, 1, NULL);
        if (kick_sid != -1) {
            sync_sid = CreateSema2(0, 256, NULL);
            if (sync_sid != -1) {
                serv->exclusive_sid = excl_sid;
                serv->kick_sid = kick_sid;
                serv->sync_sid = sync_sid;
                exec_tid = CreateThread2(CmdServThread, stack, stackSize, prio, NULL);

                if (exec_tid != -1) {
                    serv->cmdexec_tid = exec_tid;

                    serv->kick_req = 0;
                    serv->oldest_id = 0;
                    serv->newest_id = -1;
                    serv->next_id = 0;
                    serv->qlen = 0;
                    serv->qhead = 0;
                    serv->qnext = 0;
                    serv->last_ret = 0;
                    serv->last_cmd = NULL;
                    if (StartThread(exec_tid, work) != -1)
                        return 1;
                }}}}
                if (excl_sid != -1) DeleteSema(excl_sid);
                if (kick_sid != -1) DeleteSema(kick_sid);
                if (sync_sid != -1) DeleteSema(sync_sid);
                return 0;
}

int CmdQueuePut0(u_long128* work, int (*func)()) {
    CmdServWork* serv;
    int qsize;
    u_long128* queue;
    int id;
    int kick_req;
    int qlen;
    int qnext;
    
    serv  = work;
    qsize = serv->qsize;
    queue = serv->queue;
    
    WaitSema(serv->exclusive_sid);
    qlen = serv->qlen;
    
    kick_req = 0;
    id = -1;

    
    if ((2 + qlen) <= qsize) {
        
        if (func != NULL) {
            qnext = serv->qnext;
            *(int*)&queue[qnext++] = (int)func;
            while (qnext >= qsize) qnext -= qsize;
            *(int*)&queue[qnext++] = 0;
            while (qnext >= qsize) qnext -= qsize;    
            id = serv->newest_id;
            id = (id + 1) & 0x7FFFFFFF;
            serv->newest_id = id;
            serv->qlen = qlen + 2;
            serv->qnext = qnext;
            kick_req = serv->kick_req;
            serv->kick_req = 0;
        }
    }
    SignalSema(serv->exclusive_sid);
    if (kick_req != 0) SignalSema(serv->kick_sid);
    return id;
}

int CmdQueuePut1(u_long128* work, int (*func)(), u_long128 a0) {
    CmdServWork* serv;
    int qsize;
    u_long128* queue;
    int id;
    int kick_req;
    int qlen;
    int qnext;

    serv  = work;
    qsize = serv->qsize;
    queue = serv->queue;
    
    WaitSema(serv->exclusive_sid);
    qlen = serv->qlen;
    
    kick_req = 0;
    id = -1;

    
    if ((3 + qlen) <= qsize) {
        
        if (func != NULL) {
            qnext = serv->qnext;
            *(int*)&queue[qnext++] = (int)func;
            while (qnext >= qsize) qnext -= qsize;
            *(int*)&queue[qnext++] = 1;
            while (qnext >= qsize) qnext -= qsize;   
            queue[qnext++] = a0;
            while (qnext >= qsize) qnext -= qsize;    
            id = serv->newest_id;
            id = (id + 1) & 0x7FFFFFFF;
            serv->newest_id = id;
            serv->qlen = qlen + 3;
            serv->qnext = qnext;
            kick_req = serv->kick_req;
            serv->kick_req = 0;
        }
    }
    SignalSema(serv->exclusive_sid);
    if (kick_req != 0) SignalSema(serv->kick_sid);
    return id;
}

int CmdQueuePut2(u_long128* work, int (*func)(), u_long128 a0, u_long128 a1) {
    CmdServWork* serv;
    int qsize;
    u_long128* queue;
    int id;
    int kick_req;
    int qlen;  
    int qnext;
    
    serv  = work;
    qsize = serv->qsize;
    queue = serv->queue;
    
    WaitSema(serv->exclusive_sid);
    qlen = serv->qlen;
    
    kick_req = 0;
    id = -1;

    
    if ((4 + qlen) <= qsize) {
        
        if (func != NULL) {
            qnext = serv->qnext;
            *(int*)&queue[qnext++] = (int)func;
            while (qnext >= qsize) qnext -= qsize;
            *(int*)&queue[qnext++] = 2;
            while (qnext >= qsize) qnext -= qsize;   
            queue[qnext++] = a0;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a1;
            while (qnext >= qsize) qnext -= qsize;  
            id = serv->newest_id;
            id = (id + 1) & 0x7FFFFFFF;
            serv->newest_id = id;
            serv->qlen = qlen + 4;
            serv->qnext = qnext;
            kick_req = serv->kick_req;
            serv->kick_req = 0;
        }
    }
    SignalSema(serv->exclusive_sid);
    if (kick_req != 0) SignalSema(serv->kick_sid);
    return id;
}

#ifdef NON_MATCHING // https://decomp.me/scratch/en4Ru
int CmdQueuePut3(u_long128* work, int (*func)(), u_long128 a0, u_long128 a1, u_long128 a2) {
    CmdServWork* serv;
    int qsize;
    u_long128* queue;
    int id;
    int kick_req;
    int qlen;
    int qnext;

    serv  = work;
    qsize = serv->qsize;
    queue = serv->queue;

    WaitSema(serv->exclusive_sid);
    qlen = serv->qlen;

    kick_req = 0;
    id = -1;


    if ((5 + qlen) <= qsize) {

        if (func != NULL) {
            qnext = serv->qnext;
            *(int*)&queue[qnext++] = (int)func;
            while (qnext >= qsize) qnext -= qsize;
            *(int*)&queue[qnext++] = 3;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a0;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a1;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a2;
            while (qnext >= qsize) qnext -= qsize;
            id = serv->newest_id;
            id = (id + 1) & 0x7FFFFFFF;
            serv->newest_id = id;
            serv->qlen = qlen + 5;
            serv->qnext = qnext;
            kick_req = serv->kick_req;
            serv->kick_req = 0;
        }
    }
    SignalSema(serv->exclusive_sid);
    if (kick_req != 0) SignalSema(serv->kick_sid);
    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/Multi_thr/util/cmd_serv", CmdQueuePut3);
#endif

#ifdef NON_MATCHING // https://decomp.me/scratch/en4Ru
int CmdQueuePut4(u_long128* work, int (*func)(), u_long128 a0, u_long128 a1, u_long128 a2, u_long128 a3) {
    CmdServWork* serv;
    int qsize;
    u_long128* queue;
    int id;
    int kick_req;
    int qlen;
    int qnext;

    serv  = work;
    qsize = serv->qsize;
    queue = serv->queue;

    WaitSema(serv->exclusive_sid);
    qlen = serv->qlen;

    kick_req = 0;
    id = -1;


    if ((6 + qlen) <= qsize) {

        if (func != NULL) {
            qnext = serv->qnext;
            *(int*)&queue[qnext++] = (int)func;
            while (qnext >= qsize) qnext -= qsize;
            *(int*)&queue[qnext++] = 4;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a0;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a1;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a2;
            while (qnext >= qsize) qnext -= qsize;
            queue[qnext++] = a3;
            while (qnext >= qsize) qnext -= qsize;
            id = serv->newest_id;
            id = (id + 1) & 0x7FFFFFFF;
            serv->newest_id = id;
            serv->qlen = qlen + 6;
            serv->qnext = qnext;
            kick_req = serv->kick_req;
            serv->kick_req = 0;
        }
    }
    SignalSema(serv->exclusive_sid);
    if (kick_req != 0) SignalSema(serv->kick_sid);
    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/Multi_thr/util/cmd_serv", CmdQueuePut4);
#endif

int CmdQueueSync(u_long128* work, int mode, int id) {
    CmdServWork* serv;
    int ret;
    int excl_sid;
    int sync_sid;
    int curr_tid;
    int check_id;
    int newest_id;
    int oldest_id;
    int newer_than_oldest;
    int older_than_newest;


    serv = work;



    curr_tid = GetThreadId();
    if (curr_tid == serv->cmdexec_tid) return 0;







    sync_sid = serv->sync_sid;
    serv->debug[3] = serv->debug[1];
    while(true) {


        serv->debug[0] = 1;
        WaitSema(serv->exclusive_sid);
        serv->debug[0] = 2;
        oldest_id = serv->oldest_id;
        newest_id = serv->newest_id;

        check_id = id;
        if (id == -1) {

            check_id = newest_id;
        }
        serv->debug[2] = check_id;
        serv->debug[8] = newest_id;
        serv->debug[9] = oldest_id;
        if (oldest_id == check_id) {

            ret = -1;
        } else {



            newer_than_oldest = (oldest_id - check_id) * 2;
            newer_than_oldest = (0 > newer_than_oldest);

            older_than_newest = (check_id - newest_id) * 2;
            older_than_newest = (0 >= older_than_newest);
            if (newer_than_oldest && older_than_newest) {


                ret = -2;
            } else {

                if (older_than_newest == 0) {


                    ret = 0;
                } else {


                    ret = 1;
                }
            }
        }
        serv->debug[4] = serv->oldest_id;
        serv->debug[5] = serv->debug[1];
        serv->debug[6] = ret;
        if (ret >= 0 || mode != 0) {


            serv->debug[0] = 3;
            SignalSema(serv->exclusive_sid);
            serv->debug[0] = 4;
            break;
        } else {
            serv->debug[0] = 5;
            SignalSema(serv->exclusive_sid);
            serv->debug[0] = 6;


            serv->debug[0] = 7;
            WaitSema(sync_sid);
            SignalSemaLimit(sync_sid);
            serv->debug[0] = 8;
        }}
        return ret;
}

int CmdQueueGetCurrentCommandId(u_long128* work) {
    CmdServWork* serv;
    serv = work; 
    if (serv->cmdexec_tid == GetThreadId()) return serv->oldest_id;
    return -1;
}

int CmdQueueCmpCmdId(int cid0, int cid1) {
    int cmp;// r2
    cmp = cid0 - cid1;
    
    return (cmp << 1) >> 1;
}

int CmdServGetStat(u_long128* work, CmdServStat* stat) {
    int ret;
    if (stat != NULL) {
        CmdServWork* serv;
        int qsize;
        int qlen;
        int id;
        int last_id;
        int clen;
        serv = work;
        WaitSema(serv->exclusive_sid);
        qsize = serv->qsize;
        qlen = serv->qlen;
        id = serv->oldest_id;
        last_id = serv->newest_id;
        SignalSema(serv->exclusive_sid);
        clen = CmdQueueCmpCmdId(last_id, id) + 1;
        if (clen < 0) clen = 0;
        stat->qsize = qsize;
        stat->qlen = qlen;
        stat->id = id;
        stat->last_id = last_id + 1;
        stat->clen = clen;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
