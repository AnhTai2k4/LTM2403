#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define TARGET "0123456789"
#define TARGET_LEN 10

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Sử dụng: %s <Cổng>\n", argv[0]);
        return 1;
    }

    int server_sk = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_sk, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)); // Chống kẹt cổng

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(atoi(argv[1]));

    bind(server_sk, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_sk, 5);

    printf("[Server] Đang lắng nghe luồng dữ liệu ở cổng %s...\n", argv[1]);

    while (1) {
        int client_sk = accept(server_sk, NULL, NULL);
        printf("\n[Server] Có client kết nối!\n");

        char buffer[1024];
        char tail[TARGET_LEN] = ""; // Mảng lưu tối đa 9 ký tự dư thừa từ lần nhận trước
        int total_count = 0;
        int bytes_received;

        // Vòng lặp nhận dữ liệu streaming liên tục
        while ((bytes_received = recv(client_sk, buffer, sizeof(buffer) - 1, 0)) > 0) {
            buffer[bytes_received] = '\0'; // Ngắt chuỗi an toàn
            
            // Tạo chuỗi tạm = Đuôi cũ + Dữ liệu mới
            char temp[2048];
            strcpy(temp, tail);
            strcat(temp, buffer);

            // Tìm kiếm chuỗi "0123456789"
            char *ptr = temp;
            int current_chunk_count = 0;
            
            // Hàm strstr trả về con trỏ tới vị trí tìm thấy chuỗi
            while ((ptr = strstr(ptr, TARGET)) != NULL) {
                total_count++;
                current_chunk_count++;
                ptr += TARGET_LEN; // Nhảy qua chuỗi vừa tìm thấy để tìm tiếp
            }

            printf("-> Nhận %d bytes. Tìm thấy %d chuỗi. Tổng cộng: %d\n", bytes_received, current_chunk_count, total_count);

            // Cập nhật lại cái đuôi (tail) cho vòng lặp sau
            int temp_len = strlen(temp);
            if (temp_len >= TARGET_LEN - 1) {
                // Copy 9 ký tự cuối cùng của temp đem cất vào tail
                strcpy(tail, temp + temp_len - (TARGET_LEN - 1));
            } else {
                // Nếu cả khối dữ liệu còn ngắn hơn 9 ký tự, cất hết vào tail
                strcpy(tail, temp);
            }
        }
        close(client_sk);
        printf("[Server] Client đã ngắt kết nối. Kết thúc luồng.\n");
    }
    return 0;
}