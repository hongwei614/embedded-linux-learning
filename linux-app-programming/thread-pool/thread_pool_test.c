#include <glib.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_THREADS 5
void task_func(gpointer data, gpointer user_data)
{
	int task_num = *((int *)data);
	free(data);
	// 刚开始同时执行五次任务，后面执行完一次添加一次任务
	printf("第%d次任务开始执行\n",task_num);
	sleep(task_num);
	printf("第%d次任务完成\n",task_num);

}
int main(void)
{
	int ret;
	// 创建线程池
	GThreadPool *pool = g_thread_pool_new(task_func, NULL, MAX_THREADS, TRUE, NULL);
	for (int i = 0;i < 10;i++)
	{
		int *tmp = malloc(sizeof(int)); 
		*tmp = i+1;
		// 向线程池中添加新的任务
		ret = g_thread_pool_push(pool, tmp, NULL);
		if (ret == FALSE)
		{
			perror("g_thread_poll_push");
			exit(1);
		}
	}
	// 释放线程池资源
	g_thread_pool_free(pool, FALSE, TRUE);
	printf("所有任务已完成\n");
	return 0;
}
