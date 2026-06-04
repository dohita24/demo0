#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"

#include "spinlock.h"
#include "proc.h"

#include "defs.h"
#include "msgqueue.h"

struct msg_queue mq_table[MAX_MQ];

void
mqinit(void)
{
    for(int i=0;i<MAX_MQ;i++)
    {
        initlock(&mq_table[i].lock,"mq");

        mq_table[i].active = 0;
        mq_table[i].head = 0;
        mq_table[i].tail = 0;
        mq_table[i].count = 0;
        mq_table[i].key = -1;
    }
}
int
mq_get(int key)
{
    for(int i=0;i<MAX_MQ;i++)
    {
        if(mq_table[i].active &&
           mq_table[i].key == key)
            return i;
    }

    for(int i=0;i<MAX_MQ;i++)
    {
        if(!mq_table[i].active)
        {
            mq_table[i].active = 1;

            mq_table[i].key = key;

            mq_table[i].head = 0;
            mq_table[i].tail = 0;
            mq_table[i].count = 0;

            return i;
        }
    }

    return -1;
}

int
mq_send(int qid, struct message *msg)
{
    struct msg_queue *mq;

    if(qid < 0 || qid >= MAX_MQ)
        return -1;

    mq = &mq_table[qid];

    acquire(&mq->lock);

    // Queue đầy -> Producer ngủ
    while(mq->count == MAX_MSG){
        sleep(mq, &mq->lock);
    }

    // Ghi message vào vị trí tail
    mq->msgs[mq->tail] = *msg;

    // Circular Array
    mq->tail = (mq->tail + 1) % MAX_MSG;

    mq->count++;

    printf("SEND(type=%d): %s\n",
       msg->type,
       msg->data);

    // Đánh thức Consumer đang chờ
    wakeup(mq);

    release(&mq->lock);

    return 0;
}


int
mq_recv(int qid, int wanted_type, struct message *msg)
{
    struct msg_queue *mq;

    if(qid < 0 || qid >= MAX_MQ)
        return -1;

    mq = &mq_table[qid];

    acquire(&mq->lock);

    while(1){

        while(mq->count == 0){

            if(!mq->active){
                release(&mq->lock);
                return -1;
            }

            sleep(mq, &mq->lock);
        }

        int found = -1;

        for(int i = 0; i < mq->count; i++){

            int idx =
                (mq->head + i) % MAX_MSG;

            if(mq->msgs[idx].type ==
               wanted_type){

                found = idx;
                break;
            }
        }

        if(found >= 0){

            *msg = mq->msgs[found];
            //dich bang
            int cur = found;

            while(cur != mq->tail){

                int next =
                    (cur + 1) % MAX_MSG;

                if(next == mq->tail)
                    break;

                mq->msgs[cur] =
                    mq->msgs[next];

                cur = next;
            }

            mq->tail =
                (mq->tail - 1 + MAX_MSG)
                % MAX_MSG;

            mq->count--;

            printf(
                "RECV(type=%d): %s\n",
                msg->type,
                msg->data);

            wakeup(mq);

            release(&mq->lock);

            return 0;
        }

        sleep(mq, &mq->lock);
    }
}

int
mq_ctl(int qid, int cmd)
{
    struct msg_queue *mq;

    if(qid < 0 || qid >= MAX_MQ)
        return -1;

    mq = &mq_table[qid];

    acquire(&mq->lock);

    if(cmd == IPC_RMID){
        mq->active = 0;
        mq->head = 0;
        mq->tail = 0;
        mq->count = 0;
        mq->key = -1;

        wakeup(mq);

        release(&mq->lock);
        return 0;
    }

    release(&mq->lock);

    return -1;
}

