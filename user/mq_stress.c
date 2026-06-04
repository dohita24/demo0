#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define NPROD 4
#define MSG_PER_PROD 50

int
main(void)
{
    int qid = msgget(1);

    printf("Stress Test Start qid=%d\n", qid);

    for(int i=0;i<NPROD;i++)
    {
        if(fork()==0)
        {
            char buf[64];

            for(int j=0;j<MSG_PER_PROD;j++)
            {
                buf[0]='A'+(j%26);
                buf[1]='\0';

                msgsnd(qid,1,buf);

                printf("[PID=%d] send %s\n",
                    getpid(),
                    buf);
            }

            exit(0);
        }
    }

    if(fork()==0)
    {
        char buf[64];

        while(1)
        {
            msgrcv(qid,1,buf);

            printf("[PID=%d] recv %s\n",
                getpid(),
                buf);
        }
    }

    while(wait(0) > 0)
        ;

    exit(0);
}