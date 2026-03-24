#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Sử dụng: %s <IP> <Cổng>\n", argv[0]);
        return 1;
    }

    int sk = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    addr.sin_port = htons(atoi(argv[2]));

    if (connect(sk, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("Lỗi kết nối");
        return 1;
    }

    // Mảnh dữ liệu mô phỏng việc bị phân mảnh theo đúng đề bài
    char *chunks[] = {
        "SOICTSOICT012345678901234567890123456789012345",
        "6789SOICTSOICTSOICT012345678901234567890123456",
        "7890123456789012345678901234567890123456789012",
        "3456789SOICTSOICT01234567890123456789012345678"
        
    };

    printf("Bắt đầu gửi luồng dữ liệu (streaming)...\n");
    for (int i = 0; i < 4; i++) {
        send(sk, chunks[i], strlen(chunks[i]), 0);
        printf("[Đã gửi lần %d]: %s\n", i + 1, chunks[i]);
        sleep(1); // Tạm dừng 1 giây để Server in log từ từ
    }

    close(sk);
    return 0;
}