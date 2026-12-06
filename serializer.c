#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USER_SIZE 20
#define MAX_SIZE 1024

typedef struct message_t{
    char username[MAX_USER_SIZE];
    char message[MAX_SIZE];
    uint32_t flags;
} message_t;

void serialize(char* stream, size_t stream_size, struct message_t message/*, size_t message_size*/){
    stream = memset(stream, 36, stream_size); // 36 - $ dolla sign for the bytestream, cuz moneeeeeey
    int offset = 0;
    if (snprintf(stream, sizeof(message.username), "%s", message.username) == -1){
        printf("snprintf() failed!\n");
        return;
    }
    offset += (int)sizeof(message.username);
    if (snprintf(stream+offset, sizeof(message.message), "%s", message.message) == -1){
        printf("snprintf() failed!\n");
        return;
    }
    offset += (int)sizeof(message.message);
    if (snprintf(stream+offset, (size_t)20, "%u", message.flags) == -1){ //magic for now
        printf("snprintf() failed!\n");
        return;
    }
    return;
}

void deserialize(char* stream, struct message_t* message){
    int offset = 0;
    if (snprintf(message->username, sizeof(message->username), "%s", stream) == -1){
        printf("snprintf() failed!\n");
        return;
    }
    offset += (int)sizeof(message->username);
    if (snprintf(message->message, sizeof(message->message), "%s", stream+offset) == -1){
        printf("snprintf() failed!\n");
        return;
    }
    offset += (int)sizeof(message->message);
    message->flags = atoi(stream+offset); //not checking the retval for now
    return;
}

void aquaprint(int n, char* buffer){
    for (int i = 0; i < n; ++i){
        putchar(*(buffer+i));
    }
    return;
}


int main(void){
    struct message_t test;
    fgets((char* restrict)&test.username, sizeof(test.username), stdin);
    fgets((char* restrict)&test.message, sizeof(test.message), stdin);
    scanf("%u", &test.flags);
    char serialized_bytes[1055]; // I have no idea what I'm doing
    serialize(serialized_bytes, sizeof(test), test);
    aquaprint((int)sizeof(serialized_bytes), serialized_bytes);
    deserialize(serialized_bytes, &test);
    printf("\n\ndeserialized:\n\nusername: %s\nmessage: %s\nflags: %u\n", test.username, test.message, test.flags);
    return 0;
}
