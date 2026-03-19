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

// Biến toàn cục để lưu PID của tiến trình con, dùng để gửi SIGINT khi nhấn Ctrl+C
pid_t child_pid = -1;

// Hàm xử lý tín hiệu SIGINT (Ctrl+C)
void handle_sigint(int sig) {
    if (child_pid > 0) {
        // Gửi tín hiệu SIGINT đến tiến trình con để kết thúc nó
        kill(child_pid, SIGINT);
    }
    fflush(stdout);
}

int main(void) {
    char *args[MAXLINE/2 + 1];  /* Mảng lưu các đối số của lệnh */
    char *args2[MAXLINE/2 + 1]; /* Mảng lưu đối số cho lệnh thứ hai khi dùng pipe */
    int run = 1; 
    char *input = NULL;         /* Chuỗi nhập từ người dùng */
    char *input_file = NULL;    /* Tên file đầu vào khi chuyển hướng */
    char *output_file = NULL;   /* Tên file đầu ra khi chuyển hướng */
    int use_pipe = 0;           /* Cờ để xác định có dùng pipe hay không */

    // Xử lý tín hiệu SIGINT (Ctrl+C)
    signal(SIGINT, handle_sigint);

    while (run) {
        // Sử dụng readline để nhập lệnh và hỗ trợ lịch sử lệnh
        input = readline("nhp@zIb> ");

        // Nhấn Ctrl + D hoặc nhập exit để kết thúc
        if (strcmp(input, "exit") == 0) {
            free(input);
            break;
        }

        // Thêm lệnh vào lịch sử
        if (strlen(input) > 0) 
            add_history(input); 

        // Tách chuỗi thành các token để phân tích lệnh
        int i = 0, j = 0;
        char *token = strtok(input, " ");
        input_file = NULL;
        output_file = NULL;
        use_pipe = 0;

        while (token != NULL && i < MAXLINE / 2) {
            // Xử lý chuyển hướng đầu vào và đầu ra (<, >)
            if (strcmp(token, "<") == 0) {
                token = strtok(NULL, " ");
                input_file = token;
            }
            else if (strcmp(token, ">") == 0) {
                token = strtok(NULL, " ");
                output_file = token;
            }
            // Xử lý pipe (|)
            else if (strcmp(token, "|") == 0) {
                use_pipe = 1;
                args[i] = NULL; // Kết thúc danh sách đối số cho lệnh đầu tiên
                token = strtok(NULL, " ");
                j = 0;
                while (token != NULL && j < MAXLINE / 2) {
                    args2[j++] = token; // Lưu đối số cho lệnh thứ hai
                    token = strtok(NULL, " ");
                }
                args2[j] = NULL;
                break;
            }
            else {
                args[i++] = token; // Lưu đối số cho lệnh
            }
            token = strtok(NULL, " ");
        }
        args[i] = NULL;

        // Kiểm tra nếu không có lệnh thì tiếp tục vòng lặp
        if (args[0] == NULL) {
            free(input);
            continue;
        }

        // Xử lý pipe nếu có
        if (use_pipe) {
            int pipefd[2]; // Mảng để lưu đầu đọc và ghi của pipe
            if (pipe(pipefd) < 0) {
                perror("pipe failed");
                free(input);
                continue;
            }

            pid_t pid1 = fork(); // Tiến trình con thứ nhất
            if (pid1 < 0) {
                perror("fork failed");
                free(input);
                continue;
            }

            if (pid1 == 0) { // Tiến trình con thứ nhất
                // Chuyển hướng đầu ra của lệnh thứ nhất vào đầu ghi của pipe
                close(pipefd[0]); // Đóng đầu đọc
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);

                // Xử lý chuyển hướng đầu vào nếu có
                if (input_file != NULL) {
                    int fd_in = open(input_file, O_RDONLY);
                    if (fd_in < 0) {
                        perror("Input file open failed");
                        exit(1);
                    }
                    dup2(fd_in, STDIN_FILENO);
                    close(fd_in);
                }

                execvp(args[0], args);
                perror("Command 1 failed");
                exit(1);
            }

            pid_t pid2 = fork(); // Tiến trình con thứ hai
            if (pid2 < 0) {
                perror("fork failed");
                free(input);
                continue;
            }

            if (pid2 == 0) { // Tiến trình con thứ hai
                // Chuyển hướng đầu vào của lệnh thứ hai từ đầu đọc của pipe
                close(pipefd[1]); // Đóng đầu ghi
                dup2(pipefd[0], STDIN_FILENO);
                close(pipefd[0]);

                // Xử lý chuyển hướng đầu ra nếu có
                if (output_file != NULL) {
                    int fd_out = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (fd_out < 0) {
                        perror("Output file open failed");
                        exit(1);
                    }
                    dup2(fd_out, STDOUT_FILENO);
                    close(fd_out);
                }

                execvp(args2[0], args2);
                perror("Command 2 failed");
                exit(1);
            }

            // Tiến trình cha
            close(pipefd[0]);
            close(pipefd[1]);
            child_pid = pid2; // Lưu PID của tiến trình con thứ hai để xử lý Ctrl+C
            waitpid(pid1, NULL, 0); // Chờ tiến trình con thứ nhất
            waitpid(pid2, NULL, 0); // Chờ tiến trình con thứ hai
            child_pid = -1; // Đặt lại PID sau khi tiến trình con kết thúc
        }
        else {
            // Thực thi lệnh trong tiến trình con (không dùng pipe)
            pid_t pid = fork();
            if (pid < 0) {
                perror("fork failed");
                free(input);
                continue;
            }

            if (pid == 0) { // Tiến trình con
                // Yêu cầu 3: Xử lý chuyển hướng đầu vào nếu có
                if (input_file != NULL) {
                    int fd_in = open(input_file, O_RDONLY);
                    if (fd_in < 0) {
                        perror("Input file open failed");
                        exit(1);
                    }
                    dup2(fd_in, STDIN_FILENO);
                    close(fd_in);
                }

                // Yêu cầu 3: Xử lý chuyển hướng đầu ra nếu có
                if (output_file != NULL) {
                    int fd_out = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (fd_out < 0) {
                        perror("Output file open failed");
                        exit(1);
                    }
                    dup2(fd_out, STDOUT_FILENO);
                    close(fd_out);
                }

                execvp(args[0], args);
                perror("Command failed");
                exit(1);
            }
            else {
                child_pid = pid; // Lưu PID để xử lý Ctrl+C
                wait(NULL); // Tiến trình cha chờ tiến trình con kết thúc
                child_pid = -1; // Đặt lại PID sau khi tiến trình con kết thúc
            }
        }

        free(input); // Giải phóng bộ nhớ
    }

    return 0;
}