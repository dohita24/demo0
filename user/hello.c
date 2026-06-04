#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"

int main(void) {
  hello(); // Gọi syscall
  printf("user: hello() đã phản hồi, trở lại chế độ người dùng\n");
  exit(0);
}