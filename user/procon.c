#include "kernel/types.h"
#include "user/user.h"

#define IPC_RMID 0

int
main(void)
{
    int qid;
    int pid;

    char buf[128];

    qid = msgget(100);

    if(qid < 0){
        printf("Khong tao duoc Message Queue\n");
        exit(1);
    }

    pid = fork();

    if(pid == 0){

        msgrcv(qid,
               2,
               buf);

        printf("\n");
        printf("Nhan Type 2:\n");
        printf("%s\n", buf);

        msgrcv(qid,
               1,
               buf);

        printf("\n");
        printf("Nhan Type 1:\n");
        printf("%s\n", buf);

        exit(0);
    }

    msgsnd(
        qid,
        1,
        "Data_Payload: Giao tiep du lieu cam bien luong cao");

    msgsnd(
        qid,
        2,
        "System_Command: Yeu cau he thong thuc thi Restart");

    wait(0);

    if(msgctl(qid, IPC_RMID) == 0)
        printf("\nMessage Queue da duoc huy.\n");

    exit(0);
}