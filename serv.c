#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
#include "list/list.h"

#define PORT 9001
#define ACK "ACK"
  
int main(int argc, char const* argv[]) 
{ 
  
	  int n, val, idx;
    // create server socket similar to what was done in 
    // client program 
    int servSockD = socket(AF_INET, SOCK_STREAM, 0); 
  
    // string store data to recv/send to/from client 
    char buf[1024];
		char sbuf[1024];
    char* token;

    // define server address 
    struct sockaddr_in servAddr; 
  
	  // list
		list_t *mylist;


    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
  
    // bind socket to the specified IP and port 
    bind(servSockD, (struct sockaddr*)&servAddr, 
         sizeof(servAddr)); 
  
    // listen for connections 
    listen(servSockD, 1); 
  
    // integer to hold client socket. 
    int clientSocket = accept(servSockD, NULL, NULL); 

    mylist = list_alloc();  // create the list

    while (1) {
    // recvs messages from client socket 
    n = recv(clientSocket, buf, sizeof(buf), 0);

    if (n > 0) {
        buf[n] = '\0';   // null-terminate what we received
        token = strtok(buf, " ");

        if (strcmp(token, "exit") == 0) {
            list_free(mylist);
            exit(1);
        }
        else if (strcmp(token, "get_length") == 0) {
            // Make a Call
            val = list_length(mylist);
            sprintf(sbuf, "%s%d", "Length = ", val);
        }
        else if (strcmp(token, "add_front") == 0) {
            token = strtok(NULL, " ");  // get next token (value)
            val = atoi(token);
            // Make a Call
            list_add_to_front(mylist, val);
            sprintf(sbuf, "%s%d", ACK, val);
        }
        else if (strcmp(token, "remove_position") == 0) {
            token = strtok(NULL, " ");
            idx = atoi(token);
            // Make a Call
            val = list_remove_at_index(mylist, idx);
            sprintf(sbuf, "%s%d", ACK, val);
        }
        else if (strcmp(token, "print") == 0) {
            char *s = listToString(mylist);
            if (s) {
                snprintf(sbuf, sizeof(sbuf), "%s", s);
                free(s);    // avoid memory leak
            } else {
                snprintf(sbuf, sizeof(sbuf), "ERROR: listToString failed");
            }
        }
        else if (strcmp(token, "add_back") == 0) {
            // add_back <value>
            token = strtok(NULL, " ");   // get value
            val = atoi(token);

            list_add_to_back(mylist, val);
            sprintf(sbuf, "%s%d", ACK, val);
        }
        else if (strcmp(token, "add_position") == 0) {
            // add_position <index> <value>
            token = strtok(NULL, " ");   // index
            idx = atoi(token);

            token = strtok(NULL, " ");   // value
            val = atoi(token);

            // NOTE: your list_add_at_index is (l, value, index)
            list_add_at_index(mylist, val, idx);
            sprintf(sbuf, "%s%d", ACK, val);
        }
        else if (strcmp(token, "remove_back") == 0) {
            // remove_back
            val = list_remove_from_back(mylist);
            sprintf(sbuf, "%s%d", ACK, val);
        }
        else if (strcmp(token, "remove_front") == 0) {
            // remove_front
            val = list_remove_from_front(mylist);
            sprintf(sbuf, "%s%d", ACK, val);
        }
        else if (strcmp(token, "get") == 0) {
            // get <index>
            token = strtok(NULL, " ");   // index
            idx = atoi(token);

            val = list_get_elem_at(mylist, idx);
            sprintf(sbuf, "%s%d", ACK, val);
        }
        else {
            snprintf(sbuf, sizeof(sbuf), "Unknown command");
        }

        // send messages to client socket 
        send(clientSocket, sbuf, sizeof(sbuf), 0);
    }

    memset(buf, '\0', 1024);
    }
    return 0;

}