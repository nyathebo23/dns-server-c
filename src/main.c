#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include "structs_decl.h"
#include "write.h"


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
       printf("Received %d bytes: %s\n", bytesRead, buffer);
   

	   Header header_sect = {
			.id = 1234,
			.qr = 1,
			.opcode = 0,
			.aa = 0,
			.tc = 0,
			.ra = 0,
			.rd = 0,
			.rcode = 0,
			.z = 0,
			.ancount = 1,
			.qdcount = 1,
			.arcount = 0,
			.nscount = 0,
	   };
	   char *domain = "codecrafters.io";
	   	str domain_str = {
		  .length = strlen(domain),
		  .value = domain
	   	};
	   	str domain_enc_str = encode_domain_name(domain_str);
	   	Question qst = {
		   .qclass = 1,
		   .qtype = 1,
		   .qname = domain_enc_str
	   	};
	   	char ip[] = {'8', '8', '8', '8'};
	   	Record ans = {
			.data = ip,
			.length = 4,
			.rclass = 1,
			.rtype = 1,
			.ttl = 60,
			.rname = domain_enc_str
	   	};
		Question questions_sect[] = {qst};
		Record answers_sect[] = {ans};
		DNSMessage msg = {
			.additionnal_section = NULL,
			.answer_section = answers_sect,
			.question_section = questions_sect,
			.header = header_sect,
			.authority_section = NULL
		};
		DataBuffer response_buff = packet_writer(msg);
		char* response = (char*) malloc(12+qst.qname.length+5+ans.rname.length+15);
		memcpy(response, response_buff.buffer, response_buff.size);
		printf("%d %d", response_buff.size, sizeof(response));
       // Send response
       if (sendto(udpSocket, response_buff.buffer, response_buff.size, 0, (struct sockaddr*)&clientAddress, sizeof(clientAddress)) == -1) {
           perror("Failed to send response");
       }
   }
   
   close(udpSocket);

    return 0;
}

