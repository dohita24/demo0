#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"

#include "defs.h"
#include "msg.h"
#include "msgqueue.h"
uint64
sys_msgget(void)
{
    int key;

    argint(0, &key);

    return mq_get(key);
}

uint64
sys_msgsnd(void)
{
    int qid;
    int type;
    uint64 addr;

    struct message msg;

    argint(0, &qid);
    argint(1, &type);
    argaddr(2, &addr);

    msg.type = type;

    if(copyinstr(myproc()->pagetable,
                 msg.data,
                 addr,
                 sizeof(msg.data)) < 0)
        return -1;

    return mq_send(qid, &msg);
}

uint64
sys_msgrcv(void)
{
    int qid;
    int type;
    uint64 addr;

    struct message msg;

    argint(0, &qid);
    argint(1, &type);
    argaddr(2, &addr);

    if(mq_recv(qid, type, &msg) < 0)
        return -1;

    if(copyout(myproc()->pagetable,
               addr,
               msg.data,
               strlen(msg.data)+1) < 0)
        return -1;

    return 0;
}

