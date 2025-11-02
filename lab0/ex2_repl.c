#include <stdio.h>
#include <string.h>

#define BIT(n) (1 << (n))

int main(int argc, char *argv[]) {
  for (;;) {
    fprintf(stdout, "$ ");
    char buf[100];
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
      break;
    }

    char command[10];
    unsigned int num1 = 0, num2 = 0;

    int count = sscanf(buf, "%s %u %u", command, &num1, &num2);

    if (count == 1 && strcmp(command, "exit") == 0) {
      printf("Exiting...\n");
      break;
    }

    if (count < 3) {
      fprintf(stdout, "usage: <command> <arg1> <arg2>\n");
      continue;
    }

    if (strcmp(command, "and") == 0) {
      printf("%u\n", num1 & num2);
    }
    else if (strcmp(command, "or") == 0) {
      printf("%u\n", num1 | num2);
    }
    else if (strcmp(command, "set") == 0) {
      printf("%u\n", num1 | BIT(num2));
    }
    else if (strcmp(command, "unset") == 0) {
      printf("%u\n", num1 & ~(BIT(num2)));
    }
    else if (strcmp(command, "byte") == 0) {
      printf("%u\n", (num1 >> (num2 * 8)) & 0xFF);
    }
    else {
      fprintf(stdout, "[error] unknown command\n");
    }
  }
  return 0;
}