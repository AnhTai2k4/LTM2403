#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Sử dụng: %s <IP Server> <Cổng>\n", argv[0]);
        return 1;
    }

    // Set IP và Port sau đó kết nối tới Server
    int sk = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    addr.sin_port = htons(atoi(argv[2]));

    if (connect(sk, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("Lỗi kết nối");
        return 1;
    }

    // Bộ đệm lớn để chứa toàn bộ gói tin
    char buffer[8192]; 
    int offset = 0;

    // 1. Đóng gói tên thư mục hiện tại
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    strcpy(buffer + offset, cwd);
    offset += strlen(cwd) + 1; // Cộng 1 để giữ lại ký tự '\0' ngăn cách

    // 2. Chừa ra 4 byte để lát nữa ghi số lượng file vào đây
    int num_files = 0;
    int count_offset = offset;
    offset += sizeof(uint32_t);

    // 3. Quét thư mục
    DIR *d;
    struct dirent *dir;
    struct stat st;
    
    d = opendir(".");
    if (d) {
        while ((dir = readdir(d)) != NULL) {
            // Chỉ lấy file thường (không lấy thư mục con hay . và ..)
            if (dir->d_type == DT_REG) {
                stat(dir->d_name, &st);
                
                // Đóng gói tên file
                strcpy(buffer + offset, dir->d_name);
                offset += strlen(dir->d_name) + 1;
                
                // Đóng gói kích thước (Dùng uint32_t và htonl để đổi sang chuẩn mạng Big-Endian)
                uint32_t file_size = htonl((uint32_t)st.st_size);
                memcpy(buffer + offset, &file_size, sizeof(uint32_t));
                offset += sizeof(uint32_t);
                
                num_files++;
            }
        }
        closedir(d);
    }

    // 4. Quay lại ghi số lượng file vào khoảng trống đã chừa sẵn
    uint32_t net_num_files = htonl(num_files);
    memcpy(buffer + count_offset, &net_num_files, sizeof(uint32_t));

    // 5. Gửi đi với đúng kích thước thực tế (offset byte)
    send(sk, buffer, offset, 0);
    printf("[Client] Đã đóng gói và gửi %d bytes (chứa thông tin %d file).\n", offset, num_files);

    close(sk);
    return 0;
}