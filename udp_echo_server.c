#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Sử dụng: %s <Cổng>\n", argv[0]);
        return 1;
    }

    // Tạo socket UDP (Dùng SOCK_DGRAM )
    int server_sk = socket(AF_INET, SOCK_DGRAM, 0);
    if (server_sk < 0) {
        perror("Lỗi tạo socket");
        return 1;
    }
    
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(atoi(argv[1]));

    // Gắn địa chỉ cho socket (Bind) - KHÔNG CẦN listen() và accept()
    if (bind(server_sk, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Lỗi Bind (Cổng có thể đang được sử dụng)");
        return 1;
    }

    printf("[UDP Server] Đang túc trực tại cổng %s. Sẵn sàng Echo...\n", argv[1]);

    char buffer[1024];
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        // Nhận dữ liệu 
        int n = recvfrom(server_sk, buffer, sizeof(buffer) - 1, 0, 
                         (struct sockaddr *)&client_addr, &client_len);
        
        if (n > 0) {
            buffer[n] = '\0'; // Ngắt chuỗi an toàn
            
            // Lấy IP và Port của Client để in ra log
            char *client_ip = inet_ntoa(client_addr.sin_addr);
            int client_port = ntohs(client_addr.sin_port);
            
            printf("[Nhận từ %s:%d]: %s", client_ip, client_port, buffer);

            // Gửi trả lại đúng gói tin đó về lại địa chỉ vừa nhận
            sendto(server_sk, buffer, n, 0, (struct sockaddr *)&client_addr, client_len);
        }
    }
    
    close(server_sk);
    return 0;
}