#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // used for close()
#include <sys/types.h> // used for socklen_t and ssize_t
#include <sys/socket.h> // socket api
#include <netinet/in.h> // used for struct sockaddr_in and INADDR_LOOPBACK
#include <arpa/inet.h> // used for htons() and ptons()

#define PORT 5000 // port to liston en
#define BACKLOG 5 // max queued ocnnections
#define BUF_SIZE 1024 // buffer size for incoming message

int main(void) {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr; // IP address structures for server socket and connected client
  socklen_t client_len = sizeof(client_addr); // stores memory size of client_addr
  char buffer[BUF_SIZE]; // storage for incoming message

  // Create socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  // handle failure
  if (server_fd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Bind to 127.0.0.1:5000
  memset(&server_addr, 0, sizeof(server_addr)); // clear the struct
  server_addr.sin_family = AF_INET; // use IPv4
  server_addr.sin_port = htons(PORT); // listen on port 5000 (preprocessor macro)
  server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1

  // handle failure
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // Listen
  if (listen(server_fd, BACKLOG) < 0) {
    perror("listen");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  printf("Server listening on 127.0.0.1:%d\n", PORT);

  // Accept a client
  client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
  // handle failure
  if (client_fd < 0) {
    perror("accept");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  printf("Client connected.\n");

  // Main loop: receive, process, send
  while (1) {
    ssize_t bytes = recv(client_fd, buffer, BUF_SIZE - 1, 0);
    if (bytes <= 0) {
      if (bytes < 0) perror("recv");
      break;
    }

    buffer[bytes] = '\0'; // assign null terminator to final index in char array
    printf("Received: %s\n", buffer);

    // If received "quit" close connection
    if (strcasecmp(buffer, "quit") == 0) {
      printf("Client closed connection.\n");
      break;
    }

    // Declare and assign response from received buffer
    char response[BUF_SIZE];
    snprintf(response, BUF_SIZE, "You said: %s", buffer);

    // Then send response
    send(client_fd, response, strlen(response), 0);
  }

  close(client_fd);
  close(server_fd);
  return 0;
}

