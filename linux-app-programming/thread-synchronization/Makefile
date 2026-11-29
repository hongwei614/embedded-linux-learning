CC := gcc

race_condition:race_condition.c
	-$(CC) -o $@ $^
	-./$@  
	-rm ./$@

mutex_test:mutex_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

rwlock_test:rwlock_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

rwlock_hungry_solved:rwlock_hungry_solved.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@


