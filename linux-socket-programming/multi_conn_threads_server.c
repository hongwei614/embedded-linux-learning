#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>

#define handle_error(cmd, result) \
    if (result < 0)               \
    {                             \
        perror(cmd);              \
       	exit(1);                \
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

	//4. 接受clien连接
	while(1){
		int clientfd = accept(sockfd,(struct sockaddr *)&client_addr,&cliaddr_len);
		handle_error("accept",clientfd);
		printf("与客户端 from %s at PORT %d 文件描述符 %d 建立连接\n",inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), clientfd);

		//创建线程 将客户端传过来的消息打印到终端，并回复收到
		pthread_t tid_rd;
		pthread_create(&tid_rd,NULL,read_from_client_then_write,&clientfd);
		//等待线程结束，但不再挂起
		pthread_detach(tid_rd);
	}

	close(sockfd);

	return 0;
}
