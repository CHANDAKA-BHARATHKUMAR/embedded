
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <mqueue.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#define QUEUE_NAME  "/test_queue"
#define MAX_SIZE    102
#define MSG_STOP    "exit"
void sender() {
    mqd_t mq;
    char buffer[MAX_SIZE] = "hello world";
    mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY, 0644, NULL);
    if (mq == (mqd_t)-1) {
        perror("Sender: mq_open");
        exit(1);
    }
 
    while (1) {
        snprintf(buffer, MAX_SIZE, "Message sent at %ld", time(NULL));
        if (mq_send(mq, buffer, strlen(buffer) + 1, 0) == -1) {
            perror("Sender: mq_send");
            break;
        }
        printf("Sender: Sent: %s\n", buffer);
        sleep(3); 
    }
 
    mq_close(mq);
}
void receiver() {
    mqd_t mq;
    char buffer[MAX_SIZE + 1];
    ssize_t bytes_read;
    mq = mq_open(QUEUE_NAME, O_RDONLY);
    if (mq == (mqd_t)-1) {
        perror("Receiver: mq_open");
        exit(1);
    }
    while (1) {
        bytes_read = mq_receive(mq, buffer, MAX_SIZE, NULL);
        if (bytes_read >= 0) {
            buffer[bytes_read] = '\0';
            printf("Receiver: Received: %s\n", buffer);
        } else {
            if (errno != EAGAIN) {
                perror("Receiver: mq_receive");
                break;
            }
            usleep(100000); 
        }
    }
 
    mq_close(mq);
}
int main() {
    pid_t pid = fork();
 
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        receiver();
    } else {
        sender();
    }
 
    return 0;
}
 