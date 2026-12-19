#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>


#define handle_error(cmd, result) \
    if (result < 0)               \
    {                             \
        perror(cmd);              \
       	exit(1);                \
    }

	void zombie_dealer(int sig) {
    pid_t pid;
    int status;
    // 一个SIGCHLD可能对应多个子进程的退出
    // 使用while循环回收所有退出的子进程，避免僵尸进程的出现
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf("子进程: %d 以 %d 状态正常退出，已被回收\n", pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("子进程: %d 被 %d 信号杀死，已被回收\n", pid, WTERMSIG(status));
        } else {
            printf("子进程: %d 因其它原因退出，已被回收\n", pid);
        }
    }
}

void *read_from_client_then_write(void *arg)
{
	int clientfd = *(int *)arg;
	int count;
	char *read_buf = NULL;
	char *write_buf = NULL;
	read_buf = malloc(1024 * sizeof(char));
	write_buf = malloc(1024 * sizeof(char));
	if(!read_buf){
		perror("read_malloc");
		return NULL;
	}
	if(!write_buf){
		perror("write_malloc");
		return NULL;
	}
	memset(read_buf,0,1024);
	strcpy(write_buf, "收到\n");

	while((count = recv(clientfd,read_buf,1024,0))){
		if(count < 0){
			handle_error("recv",count);
		}
		// 在read_buf末尾补0,使用printf(%s),依赖'\0'判断字符串终止
		read_buf[count] = '\0';
		printf("收到来自用户%d的消息:%s",clientfd,read_buf);
		send(clientfd,write_buf,strlen(write_buf),0);
	}

	printf("客户端client_fd: %d请求关闭连接......\n", clientfd);
    strcpy(write_buf, "receive your shutdown signal\n");
    send(clientfd, write_buf, strlen(write_buf), 0);

	free(read_buf);
	free(write_buf);
	close(clientfd);
	return NULL;
}
int main(void)
{
	int sockfd;
	int temp_ret;
	pthread_t tid_rd;
	
	// 地址初始化
	struct sockaddr_in server_addr,client_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(6666);
	temp_ret = inet_pton(AF_INET,"0.0.0.0",&server_addr.sin_addr);

	// 1. 创建socket
	sockfd = socket(AF_INET,SOCK_STREAM,0);
	handle_error("socket",sockfd);

	socklen_t cliaddr_len = sizeof(server_addr);
	//2. 绑定ip地址
	temp_ret = bind(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr));
	handle_error("bind",temp_ret);

	//3. 进入监听状态
	temp_ret = listen(sockfd,128);
	handle_error("listen",temp_ret);

	// 注册信号处理函数，处理SIGCHLD信号，避免僵尸进程出现
    signal(SIGCHLD, zombie_dealer);

	//4. 接受clien连接
	while(1){
		int clientfd = accept(sockfd,(struct sockaddr *)&client_addr,&cliaddr_len);
		handle_error("accept",clientfd);

		pid_t pid = fork();

        if (pid > 0)
        {
            printf("this is father, pid is %d, continue accepting...\n", getpid());

            // 父进程不需要处理client_fd，释放文件描述符，使其引用计数减一，以便子进程释放client_fd后，其引用计数可以减为0,从而释放资源
            close(clientfd);
        }
        else if (pid == 0)
        {
            // 子进程不需要处理sockfd，释放文件描述符，使其引用计数减一
            close(sockfd);
            printf("与客户端 from %s at PORT %d 文件描述符 %d 建立连接\n",
                   inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), clientfd);
            printf("新的服务端pid为: %d\n", getpid());
            // 读取客户端数据，并打印到 stdout
            read_from_client_then_write((void *)&clientfd);

            // 释放资源并终止子进程
            close(clientfd);
            exit(EXIT_SUCCESS);
        }

	}

}
