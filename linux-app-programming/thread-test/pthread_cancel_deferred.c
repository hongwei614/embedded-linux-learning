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
	printf("new thread running\n");
	for(;;)
	{
		sleep(1);
	}
	pthread_exit(NULL);
}
int main(void)
{
	void *tret;
	int ret;

	// 创建新线程
	pthread_t tid;
	pthread_create(&tid, NULL, new_thread, NULL);

	// 睡眠1秒,确保新线程分离完成
	sleep(1);
    	/* 向新线程发送取消请求 */ 
    	ret = pthread_cancel(tid); 
    	if (ret) 
	{ 
        	fprintf(stderr, "pthread_cancel error: %s\n", strerror(ret)); 
        	exit(-1); 
    	} 
 
    	/* 等待新线程终止 */ 
    	ret = pthread_join(tid, &tret); 
    	if (ret) 
	{ 
        	fprintf(stderr, "pthread_join error: %s\n", strerror(ret)); 
        	exit(-1); 
    	} 
    	printf("新线程终止, code=%ld\n", (long)tret); 	

	return 0;
}
