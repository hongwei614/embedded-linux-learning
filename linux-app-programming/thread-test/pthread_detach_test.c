#include <stdio.h> 
#include <stdlib.h> 
#include <pthread.h> 
#include <string.h> 
#include <unistd.h> 
#include <sys/types.h> 
#include <unistd.h> 

// 新线程 与主线程分离 
void *new_thread(void *argv)
{
	if (pthread_detach(pthread_self()) > 0)
	{
		perror("pthread_detach");
		return NULL;
	}
	
	printf("new thread start\n");
	sleep(2);
	printf("new thread end\n");
	pthread_exit(NULL);
}
int main(void)
{
	// 创建新线程
	pthread_t tid;
	pthread_create(&tid, NULL, new_thread, NULL);

	// 睡眠1秒,确保新线程分离完成
	sleep(1);
	
	int ret = pthread_join(tid, NULL);
	if (ret)
	{
		 fprintf(stderr, "pthread_join error: %s\n", strerror(ret));
	}
	// return 0; // 使用return 0整个进程结束，所有线程都会被结束
	pthread_exit(NULL); // 进程不会立刻退出；只要还有其他线程在运行，进程会继续运行，直到最后一个线程结束
}
