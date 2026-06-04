#ifndef _MSGQUEUE_H_
#define _MSGQUEUE_H_

#include "spinlock.h"
#include "msg.h"

#define MAX_MQ 8
#define MAX_MSG 10

#define IPC_RMID 0

struct msg_queue {
    struct spinlock lock;

    struct message msgs[MAX_MSG];

    int head;
    int tail;
    int count;

    int key;
    int active;
};

extern struct msg_queue mq_table[MAX_MQ];

void mqinit(void);

int mq_get(int key);
int mq_send(int qid, struct message *msg);
int mq_recv(int qid, int type, struct message *msg);
int mq_ctl(int qid, int cmd);

#endif