#include <stdio.h> 
#include <stdlib.h> 
#include <pthread.h> 
#include <unistd.h> 
#include <string.h> 
#include <semaphore.h>
 
static int g_count = 0; 
sem_t unnamed_sem;
static void *new_thread_start(void *arg) 
{ 
    	int loops = *((int *)arg); 
    	int l_count, j; 
 
    	for (j = 0; j < loops; j++) { 
		// 检查信号量，若大于0则执行操作,且信号量减1
		sem_wait(&unnamed_sem);
        	l_count = g_count; 
        	l_count++; 
        	g_count = l_count; 
		// 执行完操作，信号量加1
		sem_post(&unnamed_sem);
    	} 
 
    	return (void *)0; 
} 
 
static int loops; 
int main(int argc, char *argv[]) 
{ 
    	pthread_t tid1, tid2; 
    	int ret; 
 
	// 初始化信号量
	ret = sem_init(&unnamed_sem, 0, 1);
	if (ret == -1)
	{
		perror("sem_init");
		return -1;
	}
    	/* 获取用户传递的参数 */ 
    	if (2 > argc) 
        	loops = 10000000;   //没有传递参数默认为1000万次 
    	else 
        	loops = atoi(argv[1]); 
 
    	/* 创建2个新线程 */ 
    	ret = pthread_create(&tid1, NULL, new_thread_start, &loops); 
    	if (ret) { 
        	fprintf(stderr, "pthread_create error: %s\n", strerror(ret)); 
        	exit(-1); 
    	} 
 
    	ret = pthread_create(&tid2, NULL, new_thread_start, &loops); 
	if (ret) {
        	fprintf(stderr, "pthread_create error: %s\n", strerror(ret));
        	exit(-1);
    }

    	/* 等待线程结束 */
    	ret = pthread_join(tid1, NULL);
    	if (ret) {
        	fprintf(stderr, "pthread_join error: %s\n", strerror(ret));
        	exit(-1);
    	}

    	ret = pthread_join(tid2, NULL);
    	if (ret) {
        	fprintf(stderr, "pthread_join error: %s\n", strerror(ret));
        	exit(-1);
    	}

    	/* 打印结果 */
    	printf("g_count = %d\n", g_count);
	// 销毁信号量
	ret = sem_destroy(&unnamed_sem);
	if (ret == -1)
	{
		perror("sem_destroy");
		return -1;
	}
    	exit(0);
}
