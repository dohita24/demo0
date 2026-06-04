#ifndef _MSG_H_
#define _MSG_H_

#define MSG_SIZE 128

struct message {
    int type;
    char data[MSG_SIZE];
};

#endif