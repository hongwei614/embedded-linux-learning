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

void *write_to_client(void *arg)
{
	int clientfd = *(int *)arg;
	char *write_buf = malloc(1024);
	if(!write_buf){
		perror("malloc");
		exit(1);
	}

	memset(write_buf,0,1024);

	while(fgets(write_buf,1024,stdin) != 0){
		send(clientfd,write_buf,strlen(write_buf),0);
	}

	shutdown(clientfd, SHUT_WR);
	free(write_buf);
	printf("server disconnected.\n");
}

void *read_from_client(void *arg)
{
	int clientfd = *(int *)arg;
	int temp_ret;
	char *read_buf = malloc(1024);
	if(!read_buf){
		perror("read_malloc");
		exit(1);
	}

	memset(read_buf,0,1024);

	while((temp_ret = recv(clientfd,read_buf,1024,0))){
		fputs(read_buf,stdout);
	}
	handle_error("rev",temp_ret);
	free(read_buf);
	return NULL;
}
int main(void)
{
	int sockfd,clientfd;
	int temp_ret;
	pthread_t tid_wr,tid_rd;
	
	// 地址初始化
	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(6666);
	temp_ret = inet_pton(AF_INET,"0.0.0.0",&server_addr.sin_addr);

	// 1. 创建socket
	sockfd = socket(AF_INET,SOCK_STREAM,0);
	handle_error("socket",sockfd);

	//2. 绑定ip地址
	temp_ret = bind(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr));
	handle_error("bind",temp_ret);

	//3. 进入监听状态
	temp_ret = listen(sockfd,128);
	handle_error("listen",temp_ret);

	//4. 接受第一个clien连接
	clientfd = accept(sockfd,NULL,NULL);
	handle_error("accept",clientfd);

	printf("server connect client success!\n");
	
	//创建线程
	pthread_create(&tid_wr,NULL,write_to_client,&clientfd);
	pthread_create(&tid_rd,NULL,read_from_client,&clientfd);
	
	//阻塞线程
	pthread_join(tid_wr,NULL);
	pthread_join(tid_rd,NULL);

	close(sockfd);
	close(clientfd);

	return 0;
}
