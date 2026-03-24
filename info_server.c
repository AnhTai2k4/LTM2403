#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Sử dụng: %s <Cổng>\n", argv[0]);
        return 1;
    }

    int server_sk = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_sk, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(atoi(argv[1]));

    bind(server_sk, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_sk, 5);
    
    printf("[Server] Đang đợi dữ liệu ở cổng %s...\n", argv[1]);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t len = sizeof(client_addr);
        int client_sk = accept(server_sk, (struct sockaddr *)&client_addr, &len);

        char buffer[8192];
        int n = recv(client_sk, buffer, sizeof(buffer), 0);
        
        if (n > 0) {
            int offset = 0;
            
            // Tách tên thư mục (đọc chuỗi cho đến khi gặp '\0')
            char *dir_name = buffer + offset;
            printf("%s\n", dir_name);
            offset += strlen(dir_name) + 1;
            
            // Tách số lượng file
            uint32_t num_files;
            memcpy(&num_files, buffer + offset, sizeof(uint32_t));
            num_files = ntohl(num_files); // Dịch ngược từ mạng về máy tính
            offset += sizeof(uint32_t);
            
            // Vòng lặp tách từng file và dung lượng
            for (uint32_t i = 0; i < num_files; i++) {
                // Tách tên file
                char *file_name = buffer + offset;
                offset += strlen(file_name) + 1;
                
                // Tách dung lượng
                uint32_t file_size;
                memcpy(&file_size, buffer + offset, sizeof(uint32_t));
                file_size = ntohl(file_size);
                offset += sizeof(uint32_t);
                
                // In ra màn hình theo đúng format đề bài
                printf("%s - %u bytes\n", file_name, file_size);
            }
            printf("---------------------------\n");
        }
        close(client_sk);
    }
    return 0;
}