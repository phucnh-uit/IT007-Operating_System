#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/wait.h>
#include <signal.h>
#define MAXLINE 80 /* The maximum length of command */

// Biến toàn cục để lưu PID của tiến trình con (xử lý Ctrl+C)
pid_t child_pid = -1;

// Hàm xử lý tín hiệu SIGINT (Ctrl+C)
void handle_sigint(int sig) {
    if (child_pid > 0) {
        // Gửi tín hiệu SIGINT đến tiến trình con để kết thúc nó
        kill(child_pid, SIGINT);
    }
    fflush(stdout);
}

int main() 
{
    char *args[MAXLINE/2 + 1]; 
    int run = 1; 
    char *input = NULL; 
    char *input_file = NULL;    // Tên file đầu vào
    char *output_file = NULL;   // Tên file đầu ra 

    char *args_pipe[MAXLINE/2 + 1]; // Mảng lưu đối số cho lệnh thứ hai khi dùng pipe
    int use_pipe = 0;           // Cờ để xác định có dùng pipe hay không

    // Thiết lập xử lý tín hiệu SIGINT (Ctrl+C)
    signal(SIGINT, handle_sigint);

    while (run) {
        // Nhập lệnh từ bàn phím
        input = readline("nhp@zIb> ");

        // Nhấn Ctrl + D hoặc nhập exit để kết thúc
        if (input == NULL ||strcmp(input, "exit") == 0) {
            free(input);
            break;
        }

        // Thêm lệnh vào lịch sử
        if (strlen(input) > 0) 
            add_history(input); 
        else continue;

        // Lấy các token (lệnh, đối số của lệnh và các toán tử <, >, |) từ chuỗi lệnh
        int i = 0;
        char *token = strtok(input, " ");
        while (token != NULL && i < MAXLINE / 2) {
            // Xử lý chuyển hướng đầu vào (<)
            if (strcmp(token, "<") == 0) {
                token = strtok(NULL, " ");
                input_file = token;
            }
            // Xử lý chuyển hướng đầu ra (>)
            else if (strcmp(token, ">") == 0) {
                token = strtok(NULL, " ");
                output_file = token;
            }
            // Xử lý pipe (|)
            else if (strcmp(token, "|") == 0) {
                use_pipe = 1;
                args[i] = NULL; // Kết thúc mảng đối số của lệnh thứ nhất
                token = strtok(NULL, " ");
                
                // Lưu đối số cho lệnh thứ hai (sau toán tử |)
                j = 0;
                while (token != NULL && j < MAXLINE / 2) {
                    args_pipe[j++] = token; 
                    token = strtok(NULL, " ");
                }
                args_pipe[j] = NULL;
                break;
            }
            else { // Lưu các token vào mảng args
                args[i++] = token; 
            }
            token = strtok(NULL, " ");
        }
        // Kết thúc mảng args
        args[i] = NULL;

        // Kiểm tra nếu không có lệnh thì tiếp tục chương trình (vòng lặp tiếp theo)
        if (args[0] == NULL) {
            free(input);
            continue;
        }

        // Tạo tiến trình con thực thi lệnh vừa nhập 
        pid_t pid = fork();
        if (pid < 0) {
            perror("Tạo tiến trình con thất bại");
            free(input);
            continue;
        }

        if(use_pipe) {
            // Mảng để lưu đầu đọc và ghi của pipe
            int pipefd[2]; 
            if (pipe(pipefd) < 0) {
                perror("pipe thất bại");
                free(input);
                continue;
            }

            // Tiến trình con thứ nhất
            pid_t pid1 = fork(); 
            if (pid1 < 0) {
                perror("Tạo tiến trình con thứ nhất thất bại");
                free(input);
                continue;
            }
            if (pid1 == 0) { 
                close(pipefd[0]); // Đóng đầu đọc
                // Chuyển hướng đầu ra của lệnh thứ nhất vào đầu ghi của pipe
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);

                execvp(args[0], args);
                perror("Lệnh 1 bị lỗi");
                exit(1);
            }
            
            // Tiến trình con thứ hai
            pid_t pid2 = fork(); 
            if (pid2 < 0) {
                perror("fork failed");
                free(input);
                continue;
            }
            if (pid2 == 0) { 
                // Chuyển hướng đầu vào của lệnh thứ hai từ đầu đọc của pipe
                close(pipefd[1]); // Đóng đầu ghi
                dup2(pipefd[0], STDIN_FILENO);
                close(pipefd[0]);

                execvp(args_pipe[0], args_pipe);
                perror("Lệnh 2 bị lỗi");
                exit(1);
            }

            // Tiến trình cha
            // Đóng pipe
            close(pipefd[0]);
            close(pipefd[1]);
            // Lưu PID của tiến trình con thứ hai để xử lý Ctrl+C
            child_pid = pid2;
            // Chờ tiến 2 trình con 
            waitpid(pid1, NULL, 0); 
            waitpid(pid2, NULL, 0); 
            // Đặt lại PID sau khi tiến trình con kết thúc
            child_pid = -1; 
        }
        else {
            // Tiến trình con
            if (pid == 0) { 
                // Xử lý chuyển hướng đầu vào nếu có
                if (input_file != NULL) {
                    int fd_in = open(input_file, O_RDONLY);
                    if (fd_in < 0) {
                        perror("Lỗi khi mở Input file");
                        exit(1);
                    }
                    dup2(fd_in, STDIN_FILENO); // Chuyển hướng stdin đến file
                    close(fd_in); // Đóng file descriptor sau khi chuyển hướng
                }

                // Xử lý chuyển hướng đầu ra nếu có
                if (output_file != NULL) {
                    int fd_out = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (fd_out < 0) {
                        perror("Lỗi khi mở Output file");
                        exit(1);
                    }
                    dup2(fd_out, STDOUT_FILENO); // Chuyển hướng stdout đến file
                    close(fd_out); // Đóng file descriptor sau khi chuyển hướng
                }

                execvp(args[0], args);
                perror("Lệnh nhập vào bị lỗi");
                exit(1);
            }
            // Tiến trình cha
            else {
                wait(NULL); 
                // Lưu PID để xử lý Ctrl+C
                child_pid = pid;
                wait(NULL);     // Chờ tiến trình con kết thúc
                // Đặt lại PID sau khi tiến trình con kết thúc
                child_pid = -1; 
            }
        }

        free(input); // Giải phóng bộ nhớ
    }

    return 0;
}


