#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "getMethod.h"

#define PORT "3490"
#define BACKLOG 10
#define MAXLEN 1000

typedef enum{ GET, PUT, POST, DELETE, UNKNOWN } httpMethod;

void initServer(struct addrinfo *hints){
	hints->ai_family = AF_UNSPEC;
	hints->ai_socktype = SOCK_STREAM;
	hints->ai_flags = AI_PASSIVE;
}

void bindPort(int sockfd, struct addrinfo *addr){
	if (bind(sockfd, addr->ai_addr, addr->ai_addrlen) < 0){
		printf("bind failed.\n");
		perror("Bind failed");
		exit(-1);
	}	
}

void parseHeader(char *msg, httpMethod *method, char **path){
	char *requestType = strtok(msg, " ");
	*path = strtok(NULL, " ");

	if (requestType == NULL || *path == NULL){
		*method = UNKNOWN;
		return;
	}

	if (strncmp(requestType, "GET", 3) == 0){
		*method = GET;
	} else if (strncmp(requestType, "POST", 4) == 0){
		*method = POST;
	} else if (strncmp(requestType, "PUT", 3) == 0){
		*method = PUT;
	} else if (strncmp(requestType, "DELETE", 6) == 0){
		*method = DELETE;
	} else {
		*method = UNKNOWN;
	}
}

int main(){
	struct sockaddr_storage clientAddr; // sockaddr_storage is used because it is big enough to old ipv4 and ipv6
	socklen_t clientAddrSize;
	struct addrinfo hints, *res;
	int sockfd;

	memset(&hints, 0, sizeof(hints));
	initServer(&hints);
	
	getaddrinfo(NULL, "3490", &hints, &res);

	// create the socket
	sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
	if (sockfd < 0){
		printf("error 1\n");	
		perror("Socket creation failed.");
		exit(-1);
	}

	// allow the port to be reused without having to kill the process every time after exiting
	int yes = 1;
	if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) == -1){
		perror("setsockopt");
		exit(-1);
	}


	// bind to the port
	bindPort(sockfd, res);

	freeaddrinfo(res);

	// start listening
	if (listen(sockfd, BACKLOG) < 0){
		printf("error 2\n");
		perror("listen error.");
		exit(-1);
	}



	while (1){	
		clientAddrSize = sizeof(clientAddr);	
		int clientFd = accept(sockfd, (struct sockaddr* )&clientAddr, &clientAddrSize);	
		if (clientFd < 0){
			perror("Accept failed.");
			continue;
		}

		char msgRecv[MAXLEN];
		memset(msgRecv, 0, MAXLEN);
		int numBytes = recv(clientFd, msgRecv, MAXLEN, 0);
		if (numBytes < 0){
			perror("Message receive failed.");
			close(clientFd);
			continue;
		} else if (numBytes == 0){
			close(clientFd);
			continue;
		}

		printf("%.*s", numBytes, msgRecv);

		// parse the header
		httpMethod method;
		char *path = NULL;
		parseHeader(msgRecv, &method, &path);
	
		// respond to request
		switch (method){
			case GET:
				sendHeader(clientFd, path);
				sendBody(clientFd, path);
				break;
			case PUT:
				printf("PUT request received.\n");
				break;
			case POST:
				printf("POST request received.\n");
				break;
			case DELETE:
				printf("DELETE request received.\n");
				break;
			default:
				printf("Unsupported http method.\n");
				break;
		}

		close(clientFd);
	}
	return 0;
}
