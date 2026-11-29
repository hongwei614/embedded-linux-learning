CC := gcc

creat_test:creat_test.c
	-$(CC) -o $@ $^
	-./$@ "test"
	-rm ./$@

terminate_test:terminate_test.c
	-$(CC) -o $@ $^
	-./$@ "test"
	-rm ./$@

pthread_detach_test:pthread_detach_test.c
	-$(CC) -o $@ $^
	-./$@ "test"
	-rm ./$@

pthread_cancel_deferred:pthread_cancel_deferred.c
	-$(CC) -o $@ $^
	-./$@ "test"
	-rm ./$@





