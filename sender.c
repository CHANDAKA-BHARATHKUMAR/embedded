#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
 
#define QUEUE_NAME "/my_queue"
#define MAX_MSG_SIZE 256
 
 
int main() {
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_curmsgs = 0;
 
    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY, 0644, &attr);
   
    if (mq == (mqd_t)-1) {
        perror("mq_open failed");
        return 1;
    }
   
    char input_data[MAX_MSG_SIZE];
    printf("Enter message to send: ");
    fgets(input_data, MAX_MSG_SIZE, stdin);
    input_data[strcspn(input_data, "\n")] = 0; // Remove  
    // Send message
    if (mq_send(mq, input_data, strlen(input_data) + 1, 0) == -1) {
        perror("mq_send failed");
        mq_close(mq);
        return 1;
    }
    printf("Message sent successfully\n");
    // Clean up
    mq_close(mq);
   
    return 0;
}