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


int main() {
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
		unsigned short id = to_unsigned_short(buffer[0], buffer[1]);
		unsigned short count = to_unsigned_short(buffer[10], buffer[11]);
		unsigned short count2 = to_unsigned_short(buffer[8], buffer[9]);
		unsigned short count3 = to_unsigned_short(buffer[6], buffer[7]);
		unsigned short count4 = to_unsigned_short(buffer[4], buffer[5]);

		size_t qname_len = strlen(buffer + 12);
		char* qname1 = (char*) malloc(qname_len);
		memcpy(qname1, buffer + 12, qname_len);
		printf("%s id %d count %d %d %d %d", qname1, id, count, count2, count3, count4);
		printf("Received %d bytes: %s\n", bytesRead, buffer);
	
		DNSMessage enc_msg = packet_parser(buffer, bytesRead);
		DataBuffer response_buff = packet_writer(enc_msg);
		
		if (sendto(udpSocket, response_buff.buffer, response_buff.size, 0, (struct sockaddr*)&clientAddress, sizeof(clientAddress)) == -1) {
			perror("Failed to send response");
		}
	}
   
   close(udpSocket);

    return 0;
}

