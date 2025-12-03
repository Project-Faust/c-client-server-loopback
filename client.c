#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000
#define BUF_SIZE 1024

int main(void) {
  int sockfd;
  struct sockaddr_in server_addr;
  char buffer[BUF_SIZE];

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Configure server address (127.0.0.1:PORT)
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    close(sockfd);
    exit(EXIT_FAILURE);
  }

  // Connect
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    close(sockfd);
    exit(EXIT_FAILURE);
  }

  printf("Connected to server.\n");
  printf("Type a message and the server will echo it back to you.\n");
  printf("Type 'quit' to close the connection.\n");

  // Send/receive loop
  while (1) {
    printf("> ");
    if (!fgets(buffer, BUF_SIZE, stdin)) {
      break; // EOF or error
    }

    // Send to server
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
      perror("send");
      break;
    }

    if (strcmp(buffer, "quit") == 0) {
      break;
    }

    // Receive response
    ssize_t bytes = recv(sockfd, buffer, BUF_SIZE - 1, 0);
    if (bytes <= 0) {
      if (bytes < 0) perror("recv");
      break;
    }
    buffer[bytes] = '\0';

    printf("Server: %s\n", buffer);
  }

  close(sockfd);
  return 0;
}

