#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include "write.h"
#include "parse.h"
#include "forwarding_server.h"

int main(int argc, char *argv[]) {
	// Disable output buffering
	setbuf(stdout, NULL);
 	setbuf(stderr, NULL);

	// You can use print statements as follows for debugging, they'll be visible when running tests.
    printf("Logs from your program will appear here!\n");

    // Uncomment this block to pass the first stage
 	int udpSocket, client_addr_len;
	struct sockaddr_in clientAddress;
	
	udpSocket = socket(AF_INET, SOCK_DGRAM, 0);
	if (udpSocket == -1) {
		printf("Socket creation failed: %s...\n", strerror(errno));
		return 1;
	}
	
	// Since the tester restarts your program quite often, setting REUSE_PORT
	// ensures that we don't run into 'Address already in use' errors
	int reuse = 1;
	if (setsockopt(udpSocket, SOL_SOCKET, SO_REUSEPORT, &reuse, sizeof(reuse)) < 0) {
		printf("SO_REUSEPORT failed: %s \n", strerror(errno));
		return 1;
	}
	
	struct sockaddr_in serv_addr = { .sin_family = AF_INET ,
									 .sin_port = htons(2053),
									 .sin_addr = { htonl(INADDR_ANY) },
									};
	
	if (bind(udpSocket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) != 0) {
		printf("Bind failed: %s \n", strerror(errno));
		return 1;
	}

	int bytesRead;
	char buffer[512];
	socklen_t clientAddrLen = sizeof(clientAddress);
	
	while (1) {
		// Receive data
		bytesRead = recvfrom(udpSocket, buffer, sizeof(buffer), 0, (struct sockaddr*)&clientAddress, &clientAddrLen);
		if (bytesRead == -1) {
			perror("Error receiving data");
			break;
		}
	
		buffer[bytesRead] = '\0';

		printf("Received %d bytes: %s\n", bytesRead, buffer);
		
		DataBuffer response_buff;
		if (argc == 1) {
			DNSMessage enc_msg = packet_parser(buffer, bytesRead);
			response_buff = packet_writer(enc_msg);
		} 
		else {
			char* ip_port = argv[2];
			char* colon = strchr(ip_port, ':');
			unsigned short port = (unsigned short)strtoul(colon+1, NULL, 10); 
			*colon = 0;
			response_buff = forward_server(ip_port, port, buffer, bytesRead);
		}
		printf("%d %d %d %d %d\n", buffer[0], buffer[1], response_buff.buffer[0], response_buff.buffer[1], response_buff.size);
		
		if (sendto(udpSocket, response_buff.buffer, response_buff.size, 0, (struct sockaddr*)&clientAddress, sizeof(clientAddress)) == -1) {
			perror("Failed to send response");
		}
		free(response_buff.buffer);
	}
   
   close(udpSocket);

    return 0;
}

