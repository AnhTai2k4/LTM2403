#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Sử dụng: %s <IP Server> <Cổng>\n", argv[0]);
        return 1;
    }
2
    // Tạo socket UDP
    int client_sk = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_sk < 0) {
        perror("Lỗi tạo socket");
        return 1;
    }

    // Thiết lập sẵn địa chỉ của Server đích để lát nữa ném gói tin đến
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(atoi(argv[2]));

    char buffer[1024];
    printf("Đã khởi tạo UDP Client. Nhập tin nhắn để gửi (Ctrl+C để thoát):\n");

    while (1) {
        printf("Bạn: ");
        fgets(buffer, sizeof(buffer), stdin);

        // Ném gói tin thẳng đến Server (KHÔNG CẦN connect() trước)
        sendto(client_sk, buffer, strlen(buffer), 0, 
               (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Đứng chờ Server gửi trả lại (Echo)
        struct sockaddr_in from_addr;
        socklen_t from_len = sizeof(from_addr);
        int n = recvfrom(client_sk, buffer, sizeof(buffer) - 1, 0, 
                         (struct sockaddr *)&from_addr, &from_len);
        
        if (n > 0) {
            buffer[n] = '\0';
            printf("Server Echo: %s", buffer);
        }
    }

    close(client_sk);
    return 0;
}