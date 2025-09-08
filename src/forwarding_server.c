#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "write.h"
#include "parse.h"
#include "forwarding_server.h"

DataBuffer forward_server(char* ip, unsigned short port, char* buffer, int size) {
    int sock_udp = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_udp < 0) {
        perror("ERROR opening socket");
        exit(1);
    } 
    // int p = buffer[12];

    // printf("%d %d %d %d %s\n", p, buffer[12 + p + 1], buffer[4], buffer[5], buffer + 13);

    struct sockaddr_in resolv_addr;
    memset(&resolv_addr, 0, sizeof(resolv_addr));
    resolv_addr.sin_family = AF_INET;
    resolv_addr.sin_port = htons(port); 

    if (inet_pton(AF_INET, ip, &resolv_addr.sin_addr) <= 0) {
        perror("Invalid address or Address not supported");
        exit(1);
    }
    unsigned short qst_count = to_unsigned_short(buffer[4], buffer[5]);

    Question* question_sect = (Question*) malloc(qst_count * sizeof(Question));
    parse_question_section(12, question_sect, buffer, size);

    DataBuffer* answer_buffs = (DataBuffer*)malloc(qst_count * sizeof(DataBuffer));
    size_t size_answers = 0;

    char header_buff[12];
    memcpy(header_buff, buffer, 12);
    header_buff[4] = 0;
    header_buff[5] = 1;
    DataBuffer answer_buff0 = get_answer_section(resolv_addr, sock_udp, header_buff, question_sect[0]);
    if (qst_count == 1) {
        return answer_buff0;
    }
    for (int i = 1; i < qst_count; i++) {
        DataBuffer answer_buff = get_answer_section(resolv_addr, sock_udp, header_buff, question_sect[i]);
        size_answers += answer_buff.size - (question_sect[i].qname.length + 17);
        answer_buffs[i] = answer_buff;
    }

    DataBuffer qst_buff = questions_buffer(question_sect, qst_count);
    size_t packet_size = 12 + qst_buff.size + size_answers;

    char* response = (char*) malloc(packet_size);
    // char* head_sect_buffer = header_buffer(header_sect);
    // memcpy(response, head_sect_buffer, 12);
    // memcpy(response + 12, qst_buff.buffer, qst_buff.size);
    // free(head_sect_buffer);
    // free(qst_buff.buffer);

    size_t offset = 12 + qst_buff.size;
    for (int i = 0; i < qst_count; i++) {
        memcpy(response + offset, answer_buffs[i].buffer, answer_buffs[i].size);
        offset += answer_buffs[i].size;
        free(answer_buffs[i].buffer);
    }

    DataBuffer buff = {
        .buffer = response,
        .size = packet_size     
    };
    return buff;
};


DataBuffer get_answer_section(struct sockaddr_in resolver_addr, int sock, char* header_buff, Question question) {
    size_t query_size = question.qname.length + 17;
    char* query_buffer = (char*) malloc(query_size);
    memcpy(query_buffer, header_buff, 12);
    size_t offset = 12;
    memcpy(query_buffer + offset, question.qname.value, question.qname.length);
    offset += question.qname.length;
    query_buffer[offset] = 0;
    offset += 1;
    set_ushort_on_buffer(&offset, query_buffer, question.qtype);
    set_ushort_on_buffer(&offset, query_buffer, question.qclass);
    if (sendto(sock, query_buffer, query_size, 0, (struct sockaddr*)&resolver_addr, sizeof(resolver_addr)) == -1) {
		perror("Failed to send response");
	}
    socklen_t resolv_addr_len = sizeof(resolver_addr);
    int bytes_read;

    char buffer[512];
    bytes_read = recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr*)&resolver_addr, &resolv_addr_len);
    if (bytes_read == -1) {
        perror("Error receiving data");
    }
    printf("Received from resolver %d bytes: %s\n", bytes_read, buffer);
    if (bytes_read < offset) {
        perror("bytes received less than bytes expected");
    }
    printf("id %d %d\n", buffer[0], buffer[1]);

    size_t size_answer = (size_t)bytes_read - offset;
    // printf("size ans11 %d %s %d\n", size_answer, question.qname.value, question.qname.length);
    // int p = buffer[12];
    // printf("%d %d %d %d %s\n", p, buffer[12 + p + 1], buffer[4], buffer[5], buffer + 13);
    char* answer_buffer = (char*) malloc(bytes_read);
    memcpy(answer_buffer, buffer, bytes_read);
    DataBuffer buff = {
        .buffer = answer_buffer,
        .size = size_answer
    };
    return buff;
}

