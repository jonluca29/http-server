#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/socket.h>
#include <netdb.h>
#include <sys/types.h>
#include "getMethod.h"

#define HEADERSIZE 256

void sendHeader(int sockfd, char *path){
	if (strcmp(path, "/") == 0){
		path = "index.html";
	} else if (path[0] == '/'){
		path = path + 1;
	}

	FILE *fptr = fopen(path, "r");
	if (fptr == NULL){
		perror("fopen failed.");
		const char *notFound =
			"HTTP/1.1 404 Not Found\r\n"
			"Content-Type: text/html\r\n"
			"Content-Length: 0\r\n"
			"\r\n";
		send(sockfd, notFound, strlen(notFound), 0);
		return;
	}
	
	// get the local time
	time_t unixTime = time(NULL);
	struct tm *local = localtime(&unixTime);
	char dateBuf[100];
	strftime(dateBuf, sizeof(dateBuf), "%d %b %Y %H:%M:%S", local);
	
	// get size of file 
	fseek(fptr, 0, SEEK_END);
	long fileSize = ftell(fptr);
	rewind(fptr);

	// create the header
	char *header = malloc(HEADERSIZE);		// malloc is used because the data that gets stored in the header var will get destroyed if it is on the stack.
	snprintf(header, HEADERSIZE,
			"HTTP/1.1 200 OK\r\n"
			"Date: %s\r\n"
			"Content-Type: text/html\r\n"
			"Content-Length: %ld\r\n"
			"\r\n",
			dateBuf, fileSize);

	fclose(fptr);

	send(sockfd, header, strlen(header), 0);
	free(header);
}

void sendBody(int sockfd, char *path){	
	if (strcmp(path, "/") == 0){
		path = "index.html";
	} else if (path[0] == '/'){
		path = path + 1;
	}

	FILE *fptr = fopen(path, "r");
	if (fptr == NULL){
		perror("fopen failed.");
		return;	// sendHeader already sent a 404
	}

	
	// get size of file 
	fseek(fptr, 0, SEEK_END);
	long fileSize = ftell(fptr);
	rewind(fptr);
	
	char *body = malloc(fileSize + 1);
	memset(body, 0, fileSize+1);

	fread(body, 1, fileSize, fptr);

	fclose(fptr);

	
	send(sockfd, body, fileSize, 0);	
	free(body);
}
