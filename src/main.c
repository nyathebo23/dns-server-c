#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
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
 	int udb_socket, client_addr_len;
	struct sockaddr_in client_address;
	
	udb_socket = socket(AF_INET, SOCK_DGRAM, 0);
	if (udb_socket == -1) {
		printf("Socket creation failed: %s...\n", strerror(errno));
		return 1;
	}
	
	// Since the tester restarts your program quite often, setting REUSE_PORT
	// ensures that we don't run into 'Address already in use' errors
	int reuse = 1;
	if (setsockopt(udb_socket, SOL_SOCKET, SO_REUSEPORT, &reuse, sizeof(reuse)) < 0) {
		printf("SO_REUSEPORT failed: %s \n", strerror(errno));
		return 1;
	}
	
	struct sockaddr_in serv_addr = { .sin_family = AF_INET ,
									 .sin_port = htons(2053),
									 .sin_addr = { htonl(INADDR_ANY) },
									};
	
	if (bind(udb_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) != 0) {
		printf("Bind failed: %s \n", strerror(errno));
		return 1;
	}

	char* ip_port = argv[2];
	char* colon = strchr(ip_port, ':');
	unsigned short port = (unsigned short)strtoul(colon+1, NULL, 10); 
	*colon = 0;
	int sock_resolver_udp = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock_resolver_udp < 0) {
		perror("ERROR opening socket");
		exit(1);
	} 
	struct sockaddr_in resolv_addr;
	memset(&resolv_addr, 0, sizeof(resolv_addr));
	resolv_addr.sin_family = AF_INET;
	resolv_addr.sin_port = htons(port); 

	if (inet_pton(AF_INET, ip_port, &resolv_addr.sin_addr) <= 0) {
		perror("Invalid address or Address not supported");
		exit(1);
	}

	int bytesRead;
	byte buffer[512];
	socklen_t clientAddrLen = sizeof(client_address);
	
	while (1) {
		// Receive data
		bytesRead = recvfrom(udb_socket, buffer, sizeof(buffer), 0, (struct sockaddr*)&client_address, &clientAddrLen);
		if (bytesRead == -1) {
			perror("Error receiving data");
			break;
		}
	
		buffer[bytesRead] = '\0';

		printf("Received %d bytes: %s\n", bytesRead, buffer);
		
		// DNSMessage enc_msg = packet_parser(buffer, bytesRead);
		// data_buffer_t response_buff = packet_writer(enc_msg);

		data_buffer_t response_buff = forward_server(resolv_addr, sock_resolver_udp, buffer, bytesRead);
		// if ((response_buff.buffer[0] != buffer[0]) || (response_buff.buffer[1] != buffer[1])) {
		// 	printf("azzzzza");
		// }
		if (bytesRead == 33) {
			printf("aze %d %d %d %d\n", buffer[0], buffer[1], response_buff.buffer[0], response_buff.buffer[1]);
		}
		if (sendto(udb_socket, response_buff.buffer, response_buff.size, 0, (struct sockaddr*)&client_address, sizeof(client_address)) == -1) {
			perror("Failed to send response");
		}
		free(response_buff.buffer);
	}
   
   close(udb_socket);

    return 0;
}

